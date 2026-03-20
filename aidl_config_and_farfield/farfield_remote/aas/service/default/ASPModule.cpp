/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#ifdef LIBASP

#include "ASPModule.h"

#include <android-base/logging.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

#define FD_MAGIC 0xFDFDFDFD

ASPModule::ASPModule() {
    type = aidl::amazon::hardware::aas::AudioAlgoModuleType::ASP;

    int rc = asp_init();
    if (rc != 0) {
        LOG(ERROR) << "Failed to init asp: " << rc;
    }
}

ASPModule::~ASPModule() {
}

ASPPipeline* ASPModule::get_asp_pipeline(int64_t pipelineHandler) {
    if (pipelineHandler == 0) {
        return nullptr;
    }

    for (std::list<std::shared_ptr<ASPPipeline>>::iterator iter = pipelineList.begin();
         iter != pipelineList.end(); ++iter) {
        if (reinterpret_cast<int64_t>(iter->get()) == pipelineHandler) {
            return iter->get();
        }
    }

    return nullptr;
}

int64_t ASPModule::create_pipeline(asp_pipeline_type_t type,
    asp_audio_format_t in_format, unsigned int in_channels, unsigned int in_sample_rate,
    asp_audio_format_t out_format, unsigned int out_channels, unsigned int out_sample_rate) {

    std::lock_guard<std::mutex> l(module_mutex_);

    // remove duplicated pipeline
    if (!pipelineList.empty()) {
        for (std::list<std::shared_ptr<ASPPipeline>>::iterator iter = pipelineList.begin();
             iter != pipelineList.end(); ++iter) {
            if ((*iter)->type == type) {
                iter->reset();
                pipelineList.erase(iter);
                break;
            }
        }
    }

    struct asp_pipeline_t* pipeline = asp_create_pipeline(type,
        in_format, in_channels, in_sample_rate,
        out_format, out_channels, out_sample_rate);

    if (pipeline == nullptr) {
        LOG(ERROR) << "Failed to create pipeline";
        return 0;
    }

    auto sharedPipeline = std::shared_ptr<ASPPipeline>(new ASPPipeline(type, pipeline));

    pipelineList.push_back(sharedPipeline);

    return reinterpret_cast<int64_t>(sharedPipeline.get());
}

int ASPModule::destroy_pipeline(int64_t pipelineHandler) {
    int rc = -EINVAL;

    std::lock_guard<std::mutex> l(module_mutex_);

    for (std::list<std::shared_ptr<ASPPipeline>>::iterator iter = pipelineList.begin();
         iter != pipelineList.end(); ++iter) {
        if (reinterpret_cast<int64_t>(iter->get()) == pipelineHandler) {
            rc = (*iter)->destroyPipeline();
            iter->reset();
            pipelineList.erase(iter);
            break;
        }
    }

    return rc;
}

int ASPModule::destroy_all_pipeline() {

    std::lock_guard<std::mutex> l(module_mutex_);

    int cnt = 0;
    for (std::list<std::shared_ptr<ASPPipeline>>::iterator iter = pipelineList.begin();
         iter != pipelineList.end(); ++iter) {
        int rc = (*iter)->destroyPipeline();
        if (rc != 0) {
            ++cnt;
        }
        iter->reset();
        pipelineList.erase(iter);
    }

    return (cnt > 0) ? -1 : 0;
}

int ASPModule::process(int64_t pipelineHandler,
    const void* in_buf, size_t* in_sample_count,
    void* out_buf, size_t* out_sample_count,
    int delay_ns, struct timespec time_stamp) {

    auto pipeline = get_asp_pipeline(pipelineHandler);

    if (pipeline == nullptr) {
        LOG(ERROR) << "ASPModule::process Failed to get pipeline";
        return -EINVAL;
    }

    return asp_process(pipeline->pipeline, in_buf, in_sample_count, out_buf,
                       out_sample_count, delay_ns, time_stamp);
}

int ASPModule::set_device(int64_t pipelineHandler, asp_devices_t devices) {
    auto pipeline = get_asp_pipeline(pipelineHandler);

    if (pipeline == nullptr) {
        LOG(ERROR) << "ASPModule::process Failed to get pipeline";
        return -EINVAL;
    }

    return asp_set_device(pipeline->pipeline, devices);
}

int ASPModule::set_ext_ref_sync_status(int64_t pipelineHandler, asp_ref_sync_status_t sync_status) {
    auto pipeline = get_asp_pipeline(pipelineHandler);

    if (pipeline == nullptr) {
        LOG(ERROR) << "ASPModule::process Failed to get pipeline";
        return -EINVAL;
    }

    return asp_set_ext_ref_sync_status(pipeline->pipeline, sync_status);
}

int ASPModule::command(int64_t pipelineHandler, int cmd_code, size_t cmd_size, const void* cmd_data,
    size_t* reply_size, void* reply_data) {

    // Special handling for ASP_CMD_SET_STOP_CAPTURE to clean up pipes
    if (cmd_code == 59) { // ASP_CMD_SET_STOP_CAPTURE = 59
        LOG(INFO) << "ASPModule::command - Cleaning up named pipes for stopCapture";

        pid_t cleanup_pid = fork();
        if (cleanup_pid == 0) {
            // Child process: execute rm command safely
            // Use execl with explicit path and arguments to avoid shell injection
            execl("/bin/rm", "rm", "-f", "/data/tmp/aas_pipes/capture_*", (char*)nullptr);

            // If execl fails, exit with error
            LOG(ERROR) << "Failed to execute rm command for pipe cleanup";
            _exit(1);
        } else if (cleanup_pid > 0) {
            // Parent process: wait for cleanup to complete
            int status;
            waitpid(cleanup_pid, &status, 0);
            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                LOG(DEBUG) << "ASPModule::command - Named pipes cleanup completed successfully";
            } else {
                LOG(WARNING) << "ASPModule::command - Named pipes cleanup failed";
            }
        } else {
            LOG(ERROR) << "ASPModule::command - Failed to fork cleanup process";
        }
    }

    // Special handling for ASP_CMD_SET_START_CAPTURE with named pipes
    if (cmd_code == 58 && cmd_size > sizeof(uint32_t)) { // ASP_CMD_SET_START_CAPTURE = 58
        const uint8_t* data_ptr = static_cast<const uint8_t*>(cmd_data);
        uint32_t magic;
        memcpy(&magic, data_ptr, sizeof(uint32_t));

        if (magic == FD_MAGIC) {
            LOG(INFO) << "ASPModule::command - Processing named pipes for startCapture";

            // Extract pipeline type
            data_ptr += sizeof(uint32_t);
            int pipeline_type;
            memcpy(&pipeline_type, data_ptr, sizeof(int));
            data_ptr += sizeof(int);

            // Extract pipe paths
            const char* pipe_in = reinterpret_cast<const char*>(data_ptr);
            data_ptr += strlen(pipe_in) + 1;
            const char* pipe_out = reinterpret_cast<const char*>(data_ptr);
            data_ptr += strlen(pipe_out) + 1;
            const char* pipe_ref = reinterpret_cast<const char*>(data_ptr);
            data_ptr += strlen(pipe_ref) + 1;
            const char* pipe_aec = reinterpret_cast<const char*>(data_ptr);

            LOG(DEBUG) << "Named pipes - In: " << pipe_in << ", Out: " << pipe_out
                       << ", Ref: " << pipe_ref << ", AEC: " << pipe_aec;

            // Open named pipes as file descriptors
            int fd_in = -1, fd_out = -1, fd_ref = -1, fd_aec = -1;

            if (strlen(pipe_in) > 0) {
                fd_in = open(pipe_in, O_RDWR | O_NONBLOCK);
                if (fd_in < 0) {
                    LOG(WARNING) << "Failed to open pipe_in: " << pipe_in
                                 << ", error: " << strerror(errno);
                }
            }

            if (strlen(pipe_out) > 0) {
                fd_out = open(pipe_out, O_RDWR | O_NONBLOCK);
                if (fd_out < 0) {
                    LOG(WARNING) << "Failed to open pipe_out: " << pipe_out
                                 << ", error: " << strerror(errno);
                }
            }

            if (strlen(pipe_ref) > 0) {
                fd_ref = open(pipe_ref, O_RDWR | O_NONBLOCK);
                if (fd_ref < 0) {
                    LOG(WARNING) << "Failed to open pipe_ref: " << pipe_ref
                                 << ", error: " << strerror(errno);
                }
            }

            if (strlen(pipe_aec) > 0) {
                fd_aec = open(pipe_aec, O_RDWR | O_NONBLOCK);
                if (fd_aec < 0) {
                    LOG(WARNING) << "Failed to open pipe_aec: " << pipe_aec
                                 << ", error: " << strerror(errno);
                }
            }

            // Create the original command format that ASP library expects
            size_t original_cmd_size = sizeof(int) + 4 * sizeof(int); // pipeline_type + 4 FDs
            auto original_cmd_data = std::make_unique<uint8_t[]>(original_cmd_size);
            uint8_t* cmd_ptr = original_cmd_data.get();

            memcpy(cmd_ptr, &pipeline_type, sizeof(int));
            cmd_ptr += sizeof(int);
            memcpy(cmd_ptr, &fd_in, sizeof(int));
            cmd_ptr += sizeof(int);
            memcpy(cmd_ptr, &fd_out, sizeof(int));
            cmd_ptr += sizeof(int);
            memcpy(cmd_ptr, &fd_ref, sizeof(int));
            cmd_ptr += sizeof(int);
            memcpy(cmd_ptr, &fd_aec, sizeof(int));

            LOG(DEBUG) << "ASPModule::command - Opened FDs: in=" << fd_in << ", out=" << fd_out
                       << ", ref=" << fd_ref << ", aec=" << fd_aec;

            // Call the original ASP command with the converted data
            int result = asp_command(nullptr, cmd_code, original_cmd_size,
                                   original_cmd_data.get(), reply_size, reply_data);

            // Don't close file descriptors immediately - ASP library may use them asynchronously
            // The FDs will be closed when the capture stops or the process exits
            LOG(INFO) << "ASPModule::command - Named pipes processing completed, "
                      << "result: " << result;
            LOG(INFO) << "ASPModule::command - Keeping FDs open for ASP library async access";
            return result;
        }
    }

    // Original command handling for non-named-pipe commands
    if (pipelineHandler == 0) {
        return asp_command(nullptr, cmd_code, cmd_size, cmd_data, reply_size, reply_data);
    }

    auto pipeline = get_asp_pipeline(pipelineHandler);

    if (pipeline == nullptr) {
        LOG(ERROR) << "ASPModule::process Failed to get pipeline";
        return -EINVAL;
    }

    return asp_command(pipeline->pipeline, cmd_code, cmd_size, cmd_data, reply_size, reply_data);
}

#endif // LIBASP
