/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#define LOG_TAG "Farfield"

#include "Farfield.h"
#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

using aidl::amazon::hardware::farfield::Farfield;

int main() {
  LOG(INFO) << "Wakeword service starting...";
  ABinderProcess_setThreadPoolMaxThreadCount(0);

  std::shared_ptr<Farfield> service =
      ndk::SharedRefBase::make<Farfield>();

  const std::string instance =
      std::string() + Farfield::descriptor + "/default";
  binder_status_t status =
      AServiceManager_addService(service->asBinder().get(), instance.c_str());
  if (status != STATUS_OK) {
    LOG(INFO) << "Failed to add service: " << instance.c_str();
    return EXIT_FAILURE;
  }

  LOG(INFO) << "Farfield HAL service started.";
  ABinderProcess_joinThreadPool();
  return EXIT_SUCCESS;
}

