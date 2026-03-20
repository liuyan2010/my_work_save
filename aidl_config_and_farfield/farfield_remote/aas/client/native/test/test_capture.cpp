/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "AudioAlgoClient.h"
#include <iostream>
#include <string>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <getopt.h>
#include <signal.h>
#include <android-base/logging.h>

using namespace std;

static bool g_running = true;
static AudioAlgoClient* g_client = nullptr;

void signalHandler(int signal) {
    LOG(INFO) << "Received signal " << signal << ", stopping capture...";
    g_running = false;
}

void printUsage(const char* program_name) {
    cout << "Usage: " << program_name << " [OPTIONS]" << endl;
    cout << "Options:" << endl;
    cout << "  --ei pipeline <pipeline_id>    Pipeline ID (0=ASP_PIPELINE_TYPE_ASR)" << endl;
    cout << "  --es prefix <path_prefix>      Path prefix for dump files" << endl;
    cout << "                                 (e.g., /data/tmp/capture)" << endl;
    cout << "  --start                        Start capture (default)" << endl;
    cout << "  --stop                         Stop capture" << endl;
    cout << "  --duration <seconds>           Capture duration in seconds (default: 10)" << endl;
    cout << "  --help                         Show this help message" << endl;
    cout << endl;
    cout << "Examples:" << endl;
    cout << "  " << program_name << " --ei pipeline 0 --es prefix /data/tmp/capture" << endl;
    cout << "  " << program_name << " --ei pipeline 0 --es prefix /data/tmp/capture" << endl;
    cout << "                     --duration 30" << endl;
    cout << "  " << program_name << " --stop --ei pipeline 0" << endl;
}

int createDumpFile(const string& prefix, const string& suffix) {
    string filename = prefix + "_" + suffix + ".pcm";

    // Create directory if it doesn't exist
    size_t last_slash = filename.find_last_of('/');
    if (last_slash != string::npos) {
        string dir = filename.substr(0, last_slash);
        mkdir(dir.c_str(), 0755);
    }

    int fd = open(filename.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        LOG(ERROR) << "Failed to create dump file: " << filename << ", error: " << strerror(errno);
        return -1;
    }

    LOG(INFO) << "Created dump file: " << filename << " (fd=" << fd << ")";
    return fd;
}

int main(int argc, char* argv[]) {
    // Initialize Android logging
    android::base::InitLogging(argv, android::base::StderrLogger);
    android::base::SetMinimumLogSeverity(android::base::INFO);

    int pipeline_id = 0;
    string prefix = "/data/tmp/capture";
    bool start_capture = true;
    int duration = 10;

    static struct option long_options[] = {
        {"ei", required_argument, 0, 'e'},
        {"es", required_argument, 0, 's'},
        {"start", no_argument, 0, 'a'},
        {"stop", no_argument, 0, 'o'},
        {"duration", required_argument, 0, 'd'},
        {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };

    int option_index = 0;
    int c;
    string next_param;

    while ((c = getopt_long(argc, argv, "e:s:aod:h", long_options, &option_index)) != -1) {
        switch (c) {
            case 'e':
                if (string(optarg) == "pipeline") {
                    if (optind < argc) {
                        char* endptr;
                        long val = strtol(argv[optind++], &endptr, 10);
                        if (endptr != argv[optind-1] && *endptr == '\0' &&
                            val >= INT_MIN && val <= INT_MAX) {
                            pipeline_id = static_cast<int>(val);
                        } else {
                            LOG(ERROR) << "Invalid pipeline ID: " << argv[optind-1];
                            printUsage(argv[0]);
                            return 1;
                        }
                    }
                }
                break;
            case 's':
                if (string(optarg) == "prefix") {
                    if (optind < argc) {
                        prefix = string(argv[optind++]);
                    }
                }
                break;
            case 'a':
                start_capture = true;
                break;
            case 'o':
                start_capture = false;
                break;
            case 'd':
                {
                    char* endptr;
                    long val = strtol(optarg, &endptr, 10);
                    if (endptr != optarg && *endptr == '\0' && val > 0 && val <= INT_MAX) {
                        duration = static_cast<int>(val);
                    } else {
                        LOG(ERROR) << "Invalid duration: " << optarg;
                        printUsage(argv[0]);
                        return 1;
                    }
                }
                break;
            case 'h':
                printUsage(argv[0]);
                return 0;
            default:
                printUsage(argv[0]);
                return 1;
        }
    }

    LOG(INFO) << "Audio Capture Test Tool";
    LOG(INFO) << "Pipeline ID: " << pipeline_id;
    LOG(INFO) << "Prefix: " << prefix;
    LOG(INFO) << "Action: " << (start_capture ? "START" : "STOP");
    if (start_capture) {
        LOG(INFO) << "Duration: " << duration << " seconds";
    }

    // Create AudioAlgoClient
    g_client = new AudioAlgoClient();

    if (!g_client->aas_connect()) {
        LOG(ERROR) << "Failed to connect to AudioAlgoService";
        delete g_client;
        return 1;
    }

    LOG(INFO) << "Connected to AudioAlgoService";

    if (start_capture) {
        // Create dump files
        int fd_in = createDumpFile(prefix, "in");
        int fd_out = createDumpFile(prefix, "out");
        int fd_ref = createDumpFile(prefix, "ref");
        int fd_aec = createDumpFile(prefix, "aec");

        if (fd_in < 0 || fd_out < 0 || fd_ref < 0 || fd_aec < 0) {
            LOG(ERROR) << "Failed to create dump files";
            if (fd_in >= 0) close(fd_in);
            if (fd_out >= 0) close(fd_out);
            if (fd_ref >= 0) close(fd_ref);
            if (fd_aec >= 0) close(fd_aec);
            delete g_client;
            return 1;
        }

        // Set up signal handler for graceful shutdown
        signal(SIGINT, signalHandler);
        signal(SIGTERM, signalHandler);

        // Start capture
        LOG(INFO) << "Starting capture...";
        int result = g_client->startCapture(static_cast<AspPipelineType>(pipeline_id),
                                          fd_in, fd_out, fd_ref, fd_aec);

        if (result != 0) {
            LOG(ERROR) << "Failed to start capture, result: " << result;
            close(fd_in);
            close(fd_out);
            close(fd_ref);
            close(fd_aec);
            delete g_client;
            return 1;
        }

        LOG(INFO) << "Capture started successfully";
        LOG(INFO) << "Capturing for " << duration << " seconds...";

        // Wait for specified duration or until interrupted
        for (int i = 0; i < duration && g_running; i++) {
            sleep(1);
            if ((i + 1) % 5 == 0) {
                LOG(INFO) << "Captured " << (i + 1) << "/" << duration << " seconds";
            }
        }

        // Stop capture
        LOG(INFO) << "Stopping capture...";
        result = g_client->stopCapture(static_cast<AspPipelineType>(pipeline_id));

        if (result != 0) {
            LOG(WARNING) << "Failed to stop capture cleanly, result: " << result;
        } else {
            LOG(INFO) << "Capture stopped successfully";
        }

        // Close dump files
        close(fd_in);
        close(fd_out);
        close(fd_ref);
        close(fd_aec);

        LOG(INFO) << "Dump files closed";
        LOG(INFO) << "Check the following files for captured audio:";
        LOG(INFO) << "  " << prefix << "_in.pcm";
        LOG(INFO) << "  " << prefix << "_out.pcm";
        LOG(INFO) << "  " << prefix << "_ref.pcm";
        LOG(INFO) << "  " << prefix << "_aec.pcm";

    } else {
        // Stop capture only
        LOG(INFO) << "Stopping capture...";
        int result = g_client->stopCapture(static_cast<AspPipelineType>(pipeline_id));

        if (result != 0) {
            LOG(ERROR) << "Failed to stop capture, result: " << result;
            delete g_client;
            return 1;
        }

        LOG(INFO) << "Capture stopped successfully";
    }

    delete g_client;
    LOG(INFO) << "Test completed";
    return 0;
}
