/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "AudioAlgoClient.h"

#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>
#include <cstring>
#include <ctime>
#include <vector>
#include <mutex>
#include <signal.h>
#include <inttypes.h>

#define UNINITIALIZED_VALUE -1
#define FD_MAGIC 0xFDFDFDFD
#define PIPE_BASE_PATH "/data/tmp/aas_pipes"

// Static storage for child process PIDs to clean up later
static std::vector<pid_t> g_child_pids;
static std::mutex g_child_pids_mutex;

AudioAlgoClient::AudioAlgoClient() {}
AudioAlgoClient::~AudioAlgoClient() {}

// Helper function to create named pipes for cross-process file descriptor sharing
static int createNamedPipe(const char* pipe_path) {
    // Remove existing pipe if it exists
    unlink(pipe_path);

    // Create the named pipe (FIFO)
    if (mkfifo(pipe_path, 0666) == -1) {
        LOG(ERROR) << "Failed to create named pipe: " << pipe_path
                   << ", error: " << strerror(errno);
        return -1;
    }

    // Set permissions to allow both client and service to access
    if (chmod(pipe_path, 0666) == -1) {
        LOG(WARNING) << "Failed to set permissions on pipe: " << pipe_path
                     << ", error: " << strerror(errno);
    }

    LOG(DEBUG) << "Created named pipe: " << pipe_path;
    return 0;
}

// Helper function to create pipe directory if it doesn't exist
static int ensurePipeDirectory() {
    struct stat st;
    if (stat(PIPE_BASE_PATH, &st) == -1) {
        // Directory doesn't exist, create it
        // /data/tmp should already exist, so we just create aas_pipes subdirectory
        if (mkdir(PIPE_BASE_PATH, 0755) == -1) {
            LOG(ERROR) << "Failed to create pipe directory: " << PIPE_BASE_PATH
                       << ", error: " << strerror(errno);
            return -1;
        }
        LOG(DEBUG) << "Created pipe directory: " << PIPE_BASE_PATH;
    }
    return 0;
}

// Helper function to duplicate file descriptor to named pipe
static int duplicateFdToPipe(int original_fd, const char* pipe_path) {
    if (original_fd < 0) {
        return -1; // Invalid FD, skip
    }

    // Create the named pipe
    if (createNamedPipe(pipe_path) != 0) {
        return -1;
    }

    // Fork a process to handle the pipe reading
    // (ASP writes to pipe, we read and write to original FD)
    pid_t pid = fork();
    if (pid == 0) {
        // Child process: copy data from pipe to original FD
        int pipe_fd = open(pipe_path, O_RDONLY);
        if (pipe_fd < 0) {
            LOG(ERROR) << "Child: Failed to open pipe for reading: " << pipe_path;
            _exit(1);
        }

        // Copy data from pipe to original FD (ASP writes to pipe, we write to file)
        char buffer[4096];
        ssize_t bytes_read;
        while ((bytes_read = read(pipe_fd, buffer, sizeof(buffer))) > 0) {
            if (write(original_fd, buffer, bytes_read) != bytes_read) {
                LOG(ERROR) << "Child: Failed to write to original FD from pipe: " << pipe_path;
                break;
            }
        }

        close(pipe_fd);
        close(original_fd);
        _exit(0);
    } else if (pid > 0) {
        // Parent process: store child PID for cleanup later
        {
            std::lock_guard<std::mutex> lock(g_child_pids_mutex);
            g_child_pids.push_back(pid);
        }
        LOG(DEBUG) << "Started pipe reader process " << pid << " for " << pipe_path;
        return 0;
    } else {
        LOG(ERROR) << "Failed to fork pipe reader process for " << pipe_path;
        return -1;
    }
}

// Helper function to clean up child processes
static void cleanupChildProcesses() {
    std::lock_guard<std::mutex> lock(g_child_pids_mutex);
    for (pid_t pid : g_child_pids) {
        LOG(DEBUG) << "Terminating child process " << pid;
        kill(pid, SIGTERM);
        // Give process a moment to terminate gracefully
        usleep(100000); // 100ms
        // Force kill if still running
        kill(pid, SIGKILL);
        // Wait for process to avoid zombies
        waitpid(pid, nullptr, WNOHANG);
    }
    g_child_pids.clear();
    LOG(DEBUG) << "Cleaned up all child processes";
}

bool AudioAlgoClient::aas_connect() {
    const std::string instance = std::string() + IAudioAlgoService::descriptor + "/default";
    auto binder = ndk::SpAIBinder(AServiceManager_waitForService(instance.c_str()));

    aasService = IAudioAlgoService::fromBinder(binder);

    if (aasService == nullptr) {
        LOG(ERROR) << "Failed to get aasService: " << instance;
        return false;
    }

    LOG(DEBUG) << "Connected to aasService: " << instance;
    return true;
}

int64_t AudioAlgoClient::aas_create_module(AudioAlgoModuleType type) {
    if (aasService == nullptr) {
        if (!aas_connect()) {
            return 0;
        }
    }

    int64_t _aidl_return = 0;

    ndk::ScopedAStatus status = aasService->createModule(type, &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to create module. status: " << status.getStatus()
                   << ", message: " << status.getMessage();
    }

    return _aidl_return;
}

bool AudioAlgoClient::aas_destroy_module(int64_t moduleHander) {
    if (aasService == nullptr) {
        if (!aas_connect()) {
            return false;
        }
    }

    bool _aidl_return = false;

    ndk::ScopedAStatus status = aasService->destroyModule(moduleHander, &_aidl_return);
    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to destroy module. status: " << status.getStatus()
                   << ", message: " << status.getMessage();
    }

    return _aidl_return;
}

int AudioAlgoClient::aas_register_listener(const std::shared_ptr<IAspEventCallback>& in_cbk) {
    if (aasService == nullptr) {
        if (!aas_connect()) {
            return -1;
        }
    }

    int _aidl_return = -1;

    ndk::ScopedAStatus status = aasService->registerListener(in_cbk, &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to registerListener. status: " << status.getStatus()
            << ", message: " << status.getMessage();
    }

    return _aidl_return;
}

int AudioAlgoClient::aas_unregister_listener(const std::shared_ptr<IAspEventCallback>& in_cbk) {
    if (aasService == nullptr) {
        if (!aas_connect()) {
            return -1;
        }
    }

    int _aidl_return = -1;

    ndk::ScopedAStatus status = aasService->unregisterListener(in_cbk, &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to unregisterListener. status: " << status.getStatus()
                   << ", message: " << status.getMessage();
    }

    return _aidl_return;
}

int AudioAlgoClient::aas_command(
        int64_t pipelineHandler,
        int cmd_code, size_t cmd_size, const void* cmd_data,
        size_t* reply_size, void* reply_data) {

    LOG(INFO) << "aas_command begin";

    if (cmd_data == nullptr) {
        LOG(ERROR) << "cmd_data cannot be nullptr";
        return -1;
    }

    if (aasService == nullptr) {
        if (!aas_connect()) {
            return -1;
        }
    }

    std::vector<uint8_t> in_cmdData((uint8_t*)cmd_data, (uint8_t*)cmd_data + cmd_size);
    std::optional<std::vector<uint8_t>> out_replyData = std::nullopt;
    std::vector<uint8_t> _out_replyData;

    bool hasReplyData = (reply_data != nullptr && reply_size != nullptr);

    if (hasReplyData) {
        _out_replyData.assign((uint8_t*)reply_data, (uint8_t*)reply_data + *reply_size);
        out_replyData.emplace(_out_replyData);
    }

    int32_t rc = -1;

    ndk::ScopedAStatus status = aasService->command(pipelineHandler,
        (int32_t) cmd_code, in_cmdData, &out_replyData, &rc);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to send command. status: " << status.getStatus()
            << ", message: " << status.getMessage();
    } else if (hasReplyData) {
        *reply_size = out_replyData.value().size();
        memcpy(reply_data, out_replyData.value().data(), *reply_size);
    }

    LOG(INFO) << "aas_command end";
    return rc;
}

int AudioAlgoClient::startCapture(AspPipelineType type,
        int fdIn,
        int fdOut,
        int fdRef,
        int fdAecOut) {

    if (aasService == nullptr) {
        if (!aas_connect()) {
            LOG(ERROR) << "Failed to connect to the service";
            return -EPERM;
        }
    }

    LOG(INFO) << "startCapture: Using named pipes workaround for "
              << "cross-process file descriptor sharing";

    // Ensure pipe directory exists
    if (ensurePipeDirectory() != 0) {
        LOG(ERROR) << "Failed to create pipe directory";
        return -EPERM;
    }

    // Generate unique pipe paths for this capture session
    pid_t client_pid = getpid();
    uint64_t timestamp = time(nullptr);

    char pipe_in[256], pipe_out[256], pipe_ref[256], pipe_aec[256];
    snprintf(pipe_in, sizeof(pipe_in), "%s/capture_%d_%" PRIu64 "_in",
            PIPE_BASE_PATH, client_pid, timestamp);
    snprintf(pipe_out, sizeof(pipe_out), "%s/capture_%d_%" PRIu64 "_out",
            PIPE_BASE_PATH, client_pid, timestamp);
    snprintf(pipe_ref, sizeof(pipe_ref), "%s/capture_%d_%" PRIu64 "_ref",
            PIPE_BASE_PATH, client_pid, timestamp);
    snprintf(pipe_aec, sizeof(pipe_aec), "%s/capture_%d_%" PRIu64 "_aec",
            PIPE_BASE_PATH, client_pid, timestamp);

    // Create named pipes and duplicate file descriptors to them
    if (fdIn >= 0) {
        if (duplicateFdToPipe(fdIn, pipe_in) != 0) {
            LOG(ERROR) << "Failed to create pipe for fdIn";
            return -EPERM;
        }
        LOG(DEBUG) << "Created pipe for fdIn: " << pipe_in;
    }

    if (fdOut >= 0) {
        if (duplicateFdToPipe(fdOut, pipe_out) != 0) {
            LOG(ERROR) << "Failed to create pipe for fdOut";
            return -EPERM;
        }
        LOG(DEBUG) << "Created pipe for fdOut: " << pipe_out;
    }

    if (fdRef >= 0) {
        if (duplicateFdToPipe(fdRef, pipe_ref) != 0) {
            LOG(ERROR) << "Failed to create pipe for fdRef";
            return -EPERM;
        }
        LOG(DEBUG) << "Created pipe for fdRef: " << pipe_ref;
    }

    if (fdAecOut >= 0) {
        if (duplicateFdToPipe(fdAecOut, pipe_aec) != 0) {
            LOG(ERROR) << "Failed to create pipe for fdAecOut";
            return -EPERM;
        }
        LOG(DEBUG) << "Created pipe for fdAecOut: " << pipe_aec;
    }

    // Create command data with pipe paths instead of file descriptors
    // We'll use a special format that the service can recognize
    // +4 for null terminators
    size_t path_len = strlen(pipe_in) + strlen(pipe_out) + strlen(pipe_ref) +
                      strlen(pipe_aec) + 4;
    size_t cmd_size = sizeof(AspPipelineType) + sizeof(uint32_t) + path_len; // +4 for magic number
    auto cmd_data = std::make_unique<uint8_t[]>(cmd_size);
    if (!cmd_data) {
        LOG(ERROR) << "Failed to allocate memory for cmd_data";
        return -EPERM;
    }

    uint8_t* currentPtr = cmd_data.get();

    // Add magic number to indicate this uses named pipes
    uint32_t magic = FD_MAGIC;
    memcpy(currentPtr, &magic, sizeof(uint32_t));
    currentPtr += sizeof(uint32_t);

    memcpy(currentPtr, &type, sizeof(AspPipelineType));
    currentPtr += sizeof(AspPipelineType);

    // Copy pipe paths as null-terminated strings
    size_t pipe_in_len = strlen(pipe_in);
    strncpy((char*)currentPtr, pipe_in, pipe_in_len);
    currentPtr[pipe_in_len] = '\0';
    currentPtr += pipe_in_len + 1;

    size_t pipe_out_len = strlen(pipe_out);
    strncpy((char*)currentPtr, pipe_out, pipe_out_len);
    currentPtr[pipe_out_len] = '\0';
    currentPtr += pipe_out_len + 1;

    size_t pipe_ref_len = strlen(pipe_ref);
    strncpy((char*)currentPtr, pipe_ref, pipe_ref_len);
    currentPtr[pipe_ref_len] = '\0';
    currentPtr += pipe_ref_len + 1;

    size_t pipe_aec_len = strlen(pipe_aec);
    strncpy((char*)currentPtr, pipe_aec, pipe_aec_len);
    currentPtr[pipe_aec_len] = '\0';

    int32_t cmd_code = aas_cmd_type_t::ASP_CMD_SET_START_CAPTURE;

    std::vector<uint8_t> in_cmdData(cmd_data.get(), cmd_data.get() + cmd_size);
    std::optional<std::vector<uint8_t>> out_replyData = std::nullopt;

    int32_t rc = UNINITIALIZED_VALUE;

    ndk::ScopedAStatus status = aasService->command(0, (int32_t) cmd_code,
    in_cmdData, &out_replyData, &rc);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to startCapture command. status: " << status.getStatus()
            << ", message: " << status.getMessage();
    } else {
        LOG(INFO) << "startCapture: Successfully sent named pipe paths to service";
        LOG(DEBUG) << "Pipe paths - In: " << pipe_in << ", Out: " << pipe_out
                   << ", Ref: " << pipe_ref << ", AEC: " << pipe_aec;
    }

    return rc;
}

int AudioAlgoClient::stopCapture(AspPipelineType type) {

    if (aasService == nullptr) {
        if (!aas_connect()) {
            LOG(ERROR) << "Failed to connect to the service";
            return -EPERM;
        }
    }

    int32_t rc = UNINITIALIZED_VALUE;
    size_t cmd_size = sizeof(AspPipelineType);
    const void* cmd_data = &type;

    int32_t cmd_code = aas_cmd_type_t::ASP_CMD_SET_STOP_CAPTURE;

    std::vector<uint8_t> in_cmdData((uint8_t*)cmd_data, (uint8_t*)cmd_data + cmd_size);
    std::optional<std::vector<uint8_t>> out_replyData = std::nullopt;

    ndk::ScopedAStatus status = aasService->command(0, (int32_t) cmd_code,
     in_cmdData, &out_replyData, &rc);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to stopCapture command. status:" << status.getStatus()
            << ", message: " << status.getMessage();
        return -EPERM;
    }

    // Clean up child processes first (this will close the pipes)
    cleanupChildProcesses();

    // Clean up named pipes for this client process
    pid_t client_pid = getpid();

    pid_t cleanup_pid = fork();
    if (cleanup_pid == 0) {
        // Child process: execute rm command safely
        char pattern[256];
        snprintf(pattern, sizeof(pattern), "%s/capture_%d_*", PIPE_BASE_PATH, client_pid);

        // Use execl with explicit path and arguments to avoid shell injection
        execl("/bin/rm", "rm", "-f", pattern, (char*)nullptr);

        // If execl fails, exit with error
        LOG(ERROR) << "Failed to execute rm command for cleanup";
        _exit(1);
    } else if (cleanup_pid > 0) {
        // Parent process: wait for cleanup to complete
        int status;
        waitpid(cleanup_pid, &status, 0);
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            LOG(DEBUG) << "Cleaned up named pipes for PID " << client_pid;
        } else {
            LOG(WARNING) << "Failed to clean up named pipes for PID " << client_pid;
        }
    } else {
        LOG(ERROR) << "Failed to fork cleanup process for named pipes";
    }

    return rc;
}

int AudioAlgoClient::startInjection(AspPipelineType type,
    int32_t bypass,
    int fdIn,
    int fdOut,
    int fdRef,
    int fdAecOut) {

    if (aasService == nullptr) {
        if (!aas_connect()) {
            LOG(ERROR) << "Failed to connect to the service";
            return -EPERM;
        }
    }

    size_t cmd_size = sizeof(AspPipelineType) + sizeof(int32_t) +
                      4 * sizeof(int);
    auto cmd_data = std::make_unique<uint8_t[]>(cmd_size);
    if (!cmd_data) {
        LOG(ERROR) << "Failed to allocate memory for cmd_data";
        return -EPERM;
    }

    uint8_t* currentPtr = cmd_data.get();

    memcpy(currentPtr, &type, sizeof(AspPipelineType));
    currentPtr += sizeof(AspPipelineType);
    memcpy(currentPtr, &bypass, sizeof(int32_t));
    currentPtr += sizeof(int32_t);
    memcpy(currentPtr, &fdIn, sizeof(int));
    currentPtr += sizeof(int);
    memcpy(currentPtr, &fdOut, sizeof(int));
    currentPtr += sizeof(int);
    memcpy(currentPtr, &fdRef, sizeof(int));
    currentPtr += sizeof(int);
    memcpy(currentPtr, &fdAecOut, sizeof(int));

    int32_t cmd_code = aas_cmd_type_t::ASP_CMD_SET_START_INJECTION;

    std::vector<uint8_t> in_cmdData(cmd_data.get(), cmd_data.get() + cmd_size);
    std::optional<std::vector<uint8_t>> out_replyData = std::nullopt;

    int32_t rc = UNINITIALIZED_VALUE;

    ndk::ScopedAStatus status = aasService->command(0,
        (int32_t) cmd_code, in_cmdData, &out_replyData, &rc);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to startInjection command. status: " << status.getStatus()
            << ", message: " << status.getMessage();
    }

    return rc;
}

int AudioAlgoClient::stopInjection(AspPipelineType type) {

    if (aasService == nullptr) {
        if (!aas_connect()) {
            LOG(ERROR) << "Failed to connect to the service";
            return -EPERM;
        }
    }

    int32_t rc = UNINITIALIZED_VALUE;
    size_t cmd_size = sizeof(AspPipelineType);
    const void* cmd_data = &type;
    int32_t cmd_code =  aas_cmd_type_t::ASP_CMD_SET_STOP_INJECTION;

    std::vector<uint8_t> in_cmdData((uint8_t*)cmd_data, (uint8_t*)cmd_data + cmd_size);
    std::optional<std::vector<uint8_t>> out_replyData = std::nullopt;

    ndk::ScopedAStatus status = aasService->command(0,
        (int32_t) cmd_code, in_cmdData, &out_replyData, &rc);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to stopInjection command. status:" << status.getStatus()
            << ", message: " << status.getMessage();
        return -EPERM;
    }

    return rc;
}

int64_t AudioAlgoClient::aas_create_pipeline(AspPipelineType type,
    uint32_t in_format, unsigned int in_channels, unsigned int in_sample_rate,
    uint32_t out_format, unsigned int out_channels, unsigned int out_sample_rate) {
    if (aasService == nullptr) {
        if (!aas_connect()) {
            return 0;
        }
    }

    int64_t _aidl_return = 0;

    ndk::ScopedAStatus status = aasService->createPipeline(type,
        (int64_t) in_format, (int64_t) in_channels, (int64_t) in_sample_rate,
        (int64_t) out_format, (int64_t) out_channels, (int64_t) out_sample_rate,
        &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to createPipeline. status: " << status.getStatus()
                   << ", message: " << status.getMessage();
    }

    return _aidl_return;
}

int AudioAlgoClient::aas_destroy_pipeline(int64_t pipelineHandler) {
    if (aasService == nullptr) {
        if (!aas_connect()) {
            return -1;
        }
    }

    int _aidl_return = -1;

    ndk::ScopedAStatus status = aasService->destroyPipeline(pipelineHandler, &_aidl_return);
    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to destroyPipeline. status: " << status.getStatus()
                   << ", message: " << status.getMessage();
    }

    return _aidl_return;
}

int AudioAlgoClient::aas_process(int64_t pipelineHandler, const void* in_buf,
        uint32_t in_bytes, size_t* in_sample_count, void* out_buf,
        uint32_t* out_bytes, size_t* out_sample_count, int delay_ns,
        struct timespec time_stamp) {
    if (in_buf == nullptr || in_sample_count == nullptr ||
        out_sample_count == nullptr) {
        LOG(ERROR) << "in_buf, in_sample_count, out_sample_count cannot be nullptr";
        return -1;
    }

    if (aasService == nullptr) {
        if (!aas_connect()) {
            return -1;
        }
    }

    uint8_t* _in_buf = (uint8_t*) in_buf;
    std::vector<uint8_t> in_in_buf(_in_buf, _in_buf + in_bytes);
    int64_t in_in_sample_count = (int64_t) *in_sample_count;

    std::optional<std::vector<uint8_t>> out_out_buf = std::nullopt;
    std::vector<uint8_t> _out_out_buf;
    bool hasOutBuf = out_buf != nullptr && out_bytes != nullptr;

    if (hasOutBuf) {
        _out_out_buf.assign((uint8_t*)out_buf, (uint8_t*)out_buf + *out_bytes);
        out_out_buf.emplace(_out_out_buf);
    }

    int64_t out_out_sample_count = (int64_t) *out_sample_count;
    TimeSpec in_time_stamp;
    in_time_stamp.tv_sec = time_stamp.tv_sec;
    in_time_stamp.tv_nsec = time_stamp.tv_nsec;
    int _aidl_return = -1;

    ndk::ScopedAStatus status = aasService->process(pipelineHandler,
        in_in_buf, in_in_sample_count, &out_out_buf, out_out_sample_count,
        (int32_t) delay_ns, in_time_stamp, &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to process. status: " << status.getStatus()
            << ", message: " << status.getMessage();
    } else if (hasOutBuf) {
        memcpy(out_buf, out_out_buf.value().data(), out_out_buf.value().size());
    }

    return _aidl_return;
}

int AudioAlgoClient::aas_set_ext_ref_sync_status(int64_t pipelineHandler,
    AspRefSyncStatus sync_status) {
    if (aasService == nullptr) {
        if (!aas_connect()) {
            return -1;
        }
    }

    int _aidl_return = -1;
    ndk::ScopedAStatus status = aasService->setExtRefSyncStatus(pipelineHandler, sync_status,
        &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to set_ext_ref_sync_status. status: "
            << status.getStatus() << ", message: " << status.getMessage();
    }

    return _aidl_return;
}

int AudioAlgoClient::aas_set_device(int64_t pipelineHandler, uint32_t devices) {
    if (aasService == nullptr) {
        if (!aas_connect()) {
            return -1;
        }
    }

    int _aidl_return = -1;
    ndk::ScopedAStatus status = aasService->setDevice(pipelineHandler, devices, &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to set_device. status: "
            << status.getStatus() << ", message: " << status.getMessage();
    }

    return _aidl_return;

}

std::shared_ptr<DummyClient> AudioAlgoClient::aas_getDummy(int64_t moduleHandler) {

    if (aasService == nullptr) {
        if (!aas_connect()) {
            return nullptr;
        }
    }

    std::shared_ptr<IDummy> _aidl_return = nullptr;
    ndk::ScopedAStatus status = aasService->getDummy(moduleHandler, &_aidl_return);

    if (status.getStatus() != STATUS_OK) {
        LOG(ERROR) << "Failed to aas_getDummy. status: "
            << status.getStatus() << ", message: " << status.getMessage();
        return nullptr;
    }

    if (_aidl_return == nullptr) {
        return nullptr;
    }

    return std::shared_ptr<DummyClient>(new DummyClient(_aidl_return));
}
