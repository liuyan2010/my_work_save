
/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#include "UEventMonitor.h"
#include <android-base/logging.h>
#include <sys/socket.h>
#include <sys/poll.h>
#include <linux/netlink.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <sstream>
#define LOG_TAG "UEventMonitor"
UEventMonitor::UEventMonitor() = default;
UEventMonitor::~UEventMonitor() {
    terminate();
    cleanup();
}
bool UEventMonitor::init() {
    if (monitoring_.load()) {
        LOG(WARNING) << "UEventMonitor already initialized";
        return true;
    }
    if (!setupNetlinkSocket()) {
        LOG(ERROR) << "Failed to setup netlink socket";
        return false;
    }
    monitoring_.store(true);
    terminate_requested_.store(false);
    LOG(INFO) << "UEventMonitor initialized successfully";
    return true;
}
bool UEventMonitor::setupNetlinkSocket() {
    // Create netlink socket for uevent monitoring
    netlink_fd_ = socket(AF_NETLINK, SOCK_DGRAM | SOCK_CLOEXEC, NETLINK_KOBJECT_UEVENT);
    if (netlink_fd_ < 0) {
        LOG(ERROR) << "Failed to create netlink socket: " << strerror(errno);
        return false;
    }
    // Set socket receive buffer size to handle multiple events
    int buffer_size = kUEventBufferSize * 4;  // 64KB receive buffer
    if (setsockopt(netlink_fd_, SOL_SOCKET, SO_RCVBUF, &buffer_size, sizeof(buffer_size)) < 0) {
        LOG(WARNING) << "Failed to set socket buffer size: " << strerror(errno);
        // Not fatal, continue with default buffer size
    }
    // Set socket timeout for non-blocking behavior
    struct timeval timeout;
    timeout.tv_sec = kSocketTimeoutMs / 1000;
    timeout.tv_usec = (kSocketTimeoutMs % 1000) * 1000;
    if (setsockopt(netlink_fd_, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        LOG(WARNING) << "Failed to set socket timeout: " << strerror(errno);
        // Not fatal, continue without timeout
    }
    // Bind socket to netlink uevent multicast group
    struct sockaddr_nl addr;
    memset(&addr, 0, sizeof(addr));
    addr.nl_family = AF_NETLINK;
    addr.nl_pid = 0;  // Let kernel assign PID
    addr.nl_groups = 1;  // UEVENT multicast group
    if (bind(netlink_fd_, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) < 0) {
        LOG(ERROR) << "Failed to bind netlink socket: " << strerror(errno);
        close(netlink_fd_);
        netlink_fd_ = -1;
        return false;
    }
    LOG(INFO) << "Netlink socket setup complete, fd=" << netlink_fd_;
    return true;
}
bool UEventMonitor::addMatch(const std::string& match_string) {
    if (match_string.empty()) {
        LOG(ERROR) << "Cannot add empty field filter";
        return false;
    }
    std::lock_guard<std::mutex> lock(filter_mutex_);
    auto result = field_filters_.insert(match_string);
    if (result.second) {
        LOG(INFO) << "Added field filter: " << match_string;
    } else {
        LOG(WARNING) << "Field filter already exists: " << match_string;
    }
    return true;
}
bool UEventMonitor::removeMatch(const std::string& match_string) {
    std::lock_guard<std::mutex> lock(filter_mutex_);
    size_t removed = field_filters_.erase(match_string);
    if (removed > 0) {
        LOG(INFO) << "Removed field filter: " << match_string;
        return true;
    } else {
        LOG(WARNING) << "Field filter not found: " << match_string;
        return false;
    }
}
bool UEventMonitor::waitForNextEvent(std::vector<std::string>* message) {
    if (!message) {
        LOG(ERROR) << "Invalid message parameter";
        return false;
    }
    if (!monitoring_.load()) {
        LOG(ERROR) << "UEventMonitor not initialized";
        return false;
    }
    message->clear();
    while (!terminate_requested_.load()) {
        // Use poll to check socket readiness with timeout
        struct pollfd pfd;
        pfd.fd = netlink_fd_;
        pfd.events = POLLIN;
        pfd.revents = 0;
        int poll_result = poll(&pfd, 1, kSocketTimeoutMs);
        if (poll_result < 0) {
            if (errno == EINTR) {
                continue;  // Interrupted by signal, retry
            }
            LOG(ERROR) << "Poll failed: " << strerror(errno);
            return false;
        }
        if (poll_result == 0) {
            // Timeout - check terminate condition and continue
            continue;
        }
        if (pfd.revents & POLLIN) {
            if (receiveUEvent(message)) {
                if (shouldProcessEvent(*message)) {
                    return true;  // Got a matching event
                } else {
                    message->clear();  // Clear and wait for next event
                    continue;
                }
            } else {
                // Error receiving event
                return false;
            }
        }
        if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
            LOG(ERROR) << "Socket error detected, revents=" << pfd.revents;
            return false;
        }
    }
    LOG(INFO) << "UEventMonitor termination requested";
    return false;
}
bool UEventMonitor::receiveUEvent(std::vector<std::string>* message) {
    char buffer[kUEventBufferSize];
    ssize_t bytes_received = recv(netlink_fd_, buffer, sizeof(buffer) - 1, MSG_DONTWAIT);
    if (bytes_received < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            // No data available, this is normal with non-blocking socket
            return false;
        }
        LOG(ERROR) << "Failed to receive uevent: " << strerror(errno);
        return false;
    }
    if (bytes_received == 0) {
        LOG(WARNING) << "Received empty uevent message";
        return false;
    }
    // Null-terminate the buffer
    buffer[bytes_received] = '\0';
    // Parse uevent message - format is null-separated strings
    message->clear();
    const char* current = buffer;
    const char* end = buffer + bytes_received;
    while (current < end) {
        size_t len = strlen(current);
        if (len > 0) {
            message->emplace_back(current, len);
        }
        current += len + 1;  // Move past string and null terminator
    }
    LOG(VERBOSE) << "Received uevent with " << message->size() << " fields";
    return !message->empty();
}
bool UEventMonitor::shouldProcessEvent(const std::vector<std::string>& message) const {
    std::lock_guard<std::mutex> lock(filter_mutex_);
    // If no filters are set, process all events
    if (field_filters_.empty()) {
        return true;
    }
    // Check if ANY filter matches some field in the message
    // This implements OR logic: at least one filter must be satisfied
    for (const auto& filter : field_filters_) {
        // Check if this filter matches any field in the message
        for (const auto& field : message) {
            if (field == filter) {
                LOG(VERBOSE) << "Event field matches filter: " << filter;
                return true;  // Found a match, accept the event
            }
        }
    }
    // No filters matched
    LOG(VERBOSE) << "Event does not match any of the " << field_filters_.size() << " filters";
    return false;
}
void UEventMonitor::terminate() {
    terminate_requested_.store(true);
    monitoring_.store(false);
    LOG(INFO) << "UEventMonitor termination requested";
}
bool UEventMonitor::isActive() const {
    return monitoring_.load();
}
void UEventMonitor::cleanup() {
    if (netlink_fd_ >= 0) {
        close(netlink_fd_);
        netlink_fd_ = -1;
        LOG(INFO) << "Netlink socket closed";
    }
    std::lock_guard<std::mutex> lock(filter_mutex_);
    field_filters_.clear();
}
