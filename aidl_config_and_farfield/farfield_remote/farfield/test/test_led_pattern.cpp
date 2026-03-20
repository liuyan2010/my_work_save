/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include <aidl/amazon/hardware/farfield/BnFarfield.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>

using aidl::amazon::hardware::farfield::IFarfield;

constexpr const char* kDefaultPattern = "ready";
constexpr int kDefaultDurationSec = 5;

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [OPTIONS] [PATTERN_NAME]\n"
              << "\n"
              << "Test LED pattern functionality through AIDL interface\n"
              << "\n"
              << "Arguments:\n"
              << "  PATTERN_NAME    LED pattern name to test (default: " << kDefaultPattern << ")\n"
              << "\n"
              << "Options:\n"
              << "  -t DURATION     Duration to run pattern in seconds (default: " << kDefaultDurationSec << ")\n"
              << "  -s              Stop animation explicitly (turn off LEDs) after duration\n"
              << "  -l              List available patterns by scanning led-resources directory\n"
              << "  -h, --help      Show this help message\n"
              << "\n"
              << "Examples:\n"
              << "  " << programName << " ready\n"
              << "  " << programName << " -t 10 active-thinking\n"
              << "  " << programName << " -l\n"
              << std::endl;
}

void scanDirectoryForAnimations(const std::string& dirPath, std::vector<std::string>& patterns) {
    DIR* dir = opendir(dirPath.c_str());
    if (!dir) {
        return;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        if (entry->d_type == DT_REG) {
            // Regular file - check if it's a .animation file
            std::string filename = entry->d_name;
            if (filename.length() > 10 && filename.substr(filename.length() - 10) == ".animation") {
                // Extract filename without extension
                std::string pattern = filename.substr(0, filename.length() - 10);
                patterns.push_back(pattern);
            }
        } else if (entry->d_type == DT_DIR && strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            // Directory - recurse into it
            std::string subdir = dirPath + "/" + entry->d_name;
            scanDirectoryForAnimations(subdir, patterns);
        }
    }

    closedir(dir);
}

void listAvailablePatterns() {
    std::cout << "Scanning /vendor/etc/led-resources for available patterns:\n" << std::endl;

    const std::string resourceDir = "/vendor/etc/led-resources";
    std::vector<std::string> patterns;

    // Check if directory exists
    struct stat statbuf;
    if (stat(resourceDir.c_str(), &statbuf) != 0 || !S_ISDIR(statbuf.st_mode)) {
        std::cerr << "Failed to list patterns. Make sure /vendor/etc/led-resources exists." << std::endl;
        return;
    }

    // Recursively scan for .animation files
    scanDirectoryForAnimations(resourceDir, patterns);

    // Sort patterns alphabetically
    std::sort(patterns.begin(), patterns.end());

    // Display patterns
    for (const auto& pattern : patterns) {
        std::cout << pattern << std::endl;
    }

    if (patterns.empty()) {
        std::cout << "No .animation files found in " << resourceDir << std::endl;
    }
}

int main(int argc, char **argv) {
    std::string patternName = kDefaultPattern;
    int durationSec = kDefaultDurationSec;
    bool listPatterns = false;
    bool stopAfterDuration = false;

    // Parse command line arguments
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printUsage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-l") == 0) {
            listPatterns = true;
        } else if (strcmp(argv[i], "-s") == 0) {
            stopAfterDuration = true;
        } else if (strcmp(argv[i], "-t") == 0) {
            if (i + 1 >= argc) {
                std::cerr << "Error: -t option requires a duration argument" << std::endl;
                return 1;
            }

            char *endptr;
            errno = 0;
            long duration = strtol(argv[i + 1], &endptr, 10);

            // Check for conversion errors
            if (errno != 0 || *endptr != '\0') {
                std::cerr << "Error: Invalid duration format" << std::endl;
                return 1;
            }

            // Check for reasonable duration range
            if (duration <= 0 || duration > 3600) { // Max 1 hour
                std::cerr << "Error: Duration must be between 1 and 3600 seconds" << std::endl;
                return 1;
            }

            durationSec = (int)duration;
            ++i; // Skip the duration argument
        } else if (argv[i][0] != '-') {
            // This is the pattern name
            patternName = argv[i];
        } else {
            std::cerr << "Error: Unknown option " << argv[i] << std::endl;
            printUsage(argv[0]);
            return 1;
        }
    }

    // Handle list patterns option
    if (listPatterns) {
        listAvailablePatterns();
        return 0;
    }

    std::cout << "Testing LED pattern: '" << patternName << "' for " << durationSec << " seconds" << std::endl;

    // Get the Farfield service
    ndk::SpAIBinder binder(AServiceManager_waitForService("amazon.hardware.farfield.IFarfield/default"));
    if (!binder.get()) {
        std::cerr << "Error: Failed to get Farfield service" << std::endl;
        std::cerr << "Make sure the amazon.hardware.farfield service is running" << std::endl;
        return 1;
    }

    std::shared_ptr<IFarfield> service = IFarfield::fromBinder(binder);
    if (!service) {
        std::cerr << "Error: Service cast failed" << std::endl;
        return 1;
    }

    // Set the LED pattern
    std::cout << "Setting LED pattern..." << std::endl;
    auto status = service->setLedPattern(patternName);
    if (!status.isOk()) {
        std::cerr << "Error: Failed to set LED pattern '" << patternName << "'" << std::endl;
        std::cerr << "Status: " << status.getMessage() << std::endl;
        return 1;
    }

    std::cout << "LED pattern '" << patternName << "' started successfully!" << std::endl;
    std::cout << "Pattern will run for " << durationSec << " seconds..." << std::endl;

    // Wait for the specified duration
    for (int i = 0; i < durationSec; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if ((i + 1) % 5 == 0 || i == durationSec - 1) {
            std::cout << "Running... " << (i + 1) << "/" << durationSec << " seconds" << std::endl;
        }
    }

    std::cout << "Test duration completed." << std::endl;

    if (stopAfterDuration) {
        std::cout << "Stopping LED pattern explicitly..." << std::endl;
        status = service->setLedPattern("off");
        if (!status.isOk()) {
            std::cerr << "Warning: Failed to stop LED pattern" << std::endl;
            std::cerr << "Status: " << status.getMessage() << std::endl;
        } else {
            std::cout << "LED pattern stopped successfully (LEDs turned off)!" << std::endl;
        }
    } else {
        std::cout << "Note: One-shot animations will keep their last frame until explicitly stopped." << std::endl;
        std::cout << "      Looping animations will continue until explicitly stopped." << std::endl;
        std::cout << "      Use -s option to turn off LEDs after the test duration." << std::endl;
    }

    std::cout << "LED pattern test completed." << std::endl;
    return 0;
}
