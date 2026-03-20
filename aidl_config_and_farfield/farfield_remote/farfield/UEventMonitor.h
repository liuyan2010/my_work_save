/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */
#pragma once
#include <string>
#include <vector>
#include <atomic>
#include <mutex>
#include <unordered_set>
/**
 * UEventMonitor - Monitor Linux kernel uevents via netlink socket
 */
class UEventMonitor {
public:
    UEventMonitor();
    ~UEventMonitor();
    // Disable copy construction and assignment for resource safety
    UEventMonitor(const UEventMonitor&) = delete;
    UEventMonitor& operator=(const UEventMonitor&) = delete;
    /**
     * Initialize the uevent monitor
     * @return true if initialization succeeded, false otherwise
     */
    bool init();
    /**
     * Add a field filter for uevent monitoring
     * Only events containing fields that match the filter will be processed.
     * @param match_string The field string to match exactly
     * @return true if filter was added successfully
     */
    bool addMatch(const std::string& match_string);
    /**
     * Remove a field filter
     * @param match_string The field string to stop matching
     * @return true if filter was removed successfully
     */
    bool removeMatch(const std::string& match_string);
    /**
     * Wait for the next uevent that matches our filters
     * This is a blocking call that should be run in a dedicated thread
     * @param message Output vector that will contain the uevent fields
     * @return true if an event was received, false if monitoring was terminated
     */
    bool waitForNextEvent(std::vector<std::string>* message);
    /**
     * Terminate monitoring and unblock any waiting threads
     * Safe to call from any thread
     */
    void terminate();
    /**
     * Check if the monitor is currently active
     * @return true if monitoring is active
     */
    bool isActive() const;
private:
    // Internal methods
    bool setupNetlinkSocket();
    bool receiveUEvent(std::vector<std::string>* message);
    bool shouldProcessEvent(const std::vector<std::string>& message) const;
    void cleanup();
    // Socket and monitoring state
    int netlink_fd_{-1};
    std::atomic<bool> monitoring_{false};
    std::atomic<bool> terminate_requested_{false};
    // Thread synchronization
    mutable std::mutex filter_mutex_;
    std::unordered_set<std::string> field_filters_;
    // Constants
    static constexpr int kUEventBufferSize = 16384;  // 16KB buffer for uevent messages
    static constexpr int kSocketTimeoutMs = 1000;    // 1 second timeout for socket operations
};

