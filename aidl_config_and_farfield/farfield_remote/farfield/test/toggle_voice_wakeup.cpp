/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include <aidl/amazon/hardware/farfield/IFarfield.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <iostream>
#include <string>

using aidl::amazon::hardware::farfield::IFarfield;
using namespace std;

void printUsage(const char* programName) {
    cout << "Usage: " << programName << " [on|off|toggle|status]\n"
         << "\n"
         << "Simple voice wakeup toggle tool\n"
         << "\n"
         << "Commands:\n"
         << "  on       Enable voice wakeup\n"
         << "  off      Disable voice wakeup\n"
         << "  toggle   Toggle current state (enable if disabled, disable if enabled)\n"
         << "  status   Show current support status (default)\n"
         << "\n"
         << "Examples:\n"
         << "  " << programName << " on\n"
         << "  " << programName << " off\n"
         << "  " << programName << " toggle\n"
         << "  " << programName << " status\n"
         << endl;
}

bool checkSupport(shared_ptr<IFarfield>& service) {
    bool isSupported = false;
    auto status = service->isVoiceWakeupSupported(&isSupported);

    if (status.isOk()) {
        cout << "Voice wakeup support: " << (isSupported ? "SUPPORTED" : "NOT SUPPORTED") << endl;
        return isSupported;
    } else {
        cerr << "Error checking voice wakeup support: " << status.getMessage() << endl;
        return false;
    }
}

bool setVoiceWakeup(shared_ptr<IFarfield>& service, bool enable) {
    bool result = false;
    auto status = service->setVoiceWakeupEnabled(enable, &result);

    if (status.isOk()) {
        if (result) {
            cout << "Voice wakeup " << (enable ? "ENABLED" : "DISABLED") << " successfully" << endl;
            return true;
        } else {
            cout << "Voice wakeup " << (enable ? "enable" : "disable") << " operation failed" << endl;
            return false;
        }
    } else {
        cerr << "Error " << (enable ? "enabling" : "disabling") << " voice wakeup: " << status.getMessage() << endl;
        return false;
    }
}

bool getCurrentState(shared_ptr<IFarfield>& service) {
    // Since there's no direct API to get current state, we'll try to enable and see the result
    // This is a workaround - in a real implementation, you might want to track state differently
    bool result = false;
    auto status = service->setVoiceWakeupEnabled(true, &result);

    if (status.isOk()) {
        // If enable succeeded, it was previously disabled
        // Now disable it to restore original state
        bool restoreResult = false;
        service->setVoiceWakeupEnabled(false, &restoreResult);
        return false; // Was disabled
    } else {
        // If enable failed, it might already be enabled
        // Try disable to check
        status = service->setVoiceWakeupEnabled(false, &result);
        if (status.isOk() && result) {
            // Disable succeeded, so it was enabled - restore it
            service->setVoiceWakeupEnabled(true, &result);
            return true; // Was enabled
        }
    }

    return false; // Default to disabled if we can't determine
}

int main(int argc, char** argv) {
    string command = "status";

    if (argc > 1) {
        command = argv[1];
        if (command == "-h" || command == "--help") {
            printUsage(argv[0]);
            return 0;
        }
    }

    if (command != "on" && command != "off" && command != "toggle" && command != "status") {
        cerr << "Error: Invalid command '" << command << "'" << endl;
        printUsage(argv[0]);
        return 1;
    }

    // Get the Farfield service
    ndk::SpAIBinder binder(AServiceManager_waitForService("amazon.hardware.farfield.IFarfield/default"));
    if (!binder.get()) {
        cerr << "Error: Failed to get Farfield service" << endl;
        cerr << "Make sure the amazon.hardware.farfield service is running" << endl;
        return 1;
    }

    shared_ptr<IFarfield> service = IFarfield::fromBinder(binder);
    if (!service) {
        cerr << "Error: Service cast failed" << endl;
        return 1;
    }

    // Check support first
    if (!checkSupport(service)) {
        cerr << "Voice wakeup not supported on this platform" << endl;
        return 1;
    }

    // Execute command
    if (command == "status") {
        cout << "Voice wakeup is supported on this platform" << endl;
    } else if (command == "on") {
        return setVoiceWakeup(service, true) ? 0 : 1;
    } else if (command == "off") {
        return setVoiceWakeup(service, false) ? 0 : 1;
    } else if (command == "toggle") {
        cout << "Detecting current state..." << endl;
        bool currentState = getCurrentState(service);
        cout << "Current state: " << (currentState ? "ENABLED" : "DISABLED") << endl;
        cout << "Toggling to: " << (!currentState ? "ENABLED" : "DISABLED") << endl;
        return setVoiceWakeup(service, !currentState) ? 0 : 1;
    }

    return 0;
}
