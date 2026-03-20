/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include <aidl/amazon/hardware/farfield/BnFarfield.h>
#include <aidl/amazon/hardware/farfield/ReadResult.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

using aidl::amazon::hardware::farfield::IFarfield;
using aidl::amazon::hardware::farfield::ReadResult;

constexpr int kSampleRate = 16000;
constexpr int kChannelCount = 2;
constexpr int kBytesPerSample = 2; // 16-bit
constexpr int kFrameSize = kChannelCount * kBytesPerSample;
constexpr int kReadDurationMs = 20;
constexpr const char* kDefaultOutputPath = "/data/local/tmp/test_output.wav";
constexpr int kDefaultDurationSec = 10;

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [OPTIONS] [OUTPUT_FILE]\n"
              << "\n"
              << "Test audio recording functionality through AIDL interface\n"
              << "\n"
              << "Arguments:\n"
              << "  OUTPUT_FILE     Output WAV file path (default: " << kDefaultOutputPath << ")\n"
              << "\n"
              << "Options:\n"
              << "  -t DURATION     Recording duration in seconds (default: " << kDefaultDurationSec << ")\n"
              << "  -h, --help      Show this help message\n"
              << "\n"
              << "Examples:\n"
              << "  " << programName << "\n"
              << "  " << programName << " /data/local/tmp/my_recording.wav\n"
              << "  " << programName << " -t 30 /data/local/tmp/long_recording.wav\n"
              << "\n"
              << "Output Format:\n"
              << "  Sample Rate: " << kSampleRate << " Hz\n"
              << "  Channels: " << kChannelCount << " (ASR + REF)\n"
              << "  Bit Depth: " << (kBytesPerSample * 8) << "-bit PCM\n"
              << std::endl;
}

void writeWavHeader(std::ofstream &ofs, uint32_t dataSize) {
  uint32_t byteRate = kSampleRate * kChannelCount * kBytesPerSample;
  uint16_t blockAlign = kChannelCount * kBytesPerSample;

  ofs.write("RIFF", 4);
  uint32_t chunkSize = 36 + dataSize;
  ofs.write(reinterpret_cast<const char *>(&chunkSize), 4);
  ofs.write("WAVE", 4);

  ofs.write("fmt ", 4);
  uint32_t subchunk1Size = 16;
  ofs.write(reinterpret_cast<const char *>(&subchunk1Size), 4);
  uint16_t audioFormat = 1;
  ofs.write(reinterpret_cast<const char *>(&audioFormat), 2);
  ofs.write(reinterpret_cast<const char *>(&kChannelCount), 2);
  ofs.write(reinterpret_cast<const char *>(&kSampleRate), 4);
  ofs.write(reinterpret_cast<const char *>(&byteRate), 4);
  ofs.write(reinterpret_cast<const char *>(&blockAlign), 2);
  int16_t bitsPerSample = kBytesPerSample * 8;
  ofs.write(reinterpret_cast<const char *>(&bitsPerSample), sizeof(bitsPerSample));

  ofs.write("data", 4);
  ofs.write(reinterpret_cast<const char *>(&dataSize), 4);
}

int main(int argc, char **argv) {
  const char *outputPath = kDefaultOutputPath;
  int durationSec = kDefaultDurationSec;

  // Parse command line arguments
  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
      printUsage(argv[0]);
      return 0;
    } else if (strcmp(argv[i], "-t") == 0) {
      if (i + 1 >= argc) {
        std::cerr << "Error: -t option requires a duration argument" << std::endl;
        printUsage(argv[0]);
        return 1;
      }
      char *endptr;
      errno = 0;
      long duration = strtol(argv[i + 1], &endptr, 10);

      // Check for conversion errors
      if (errno != 0 || *endptr != '\0') {
        std::cerr << "Error: Invalid duration format" << std::endl;
        printUsage(argv[0]);
        return 1;
      }

      // Check for reasonable duration range
      if (duration <= 0 || duration > INT_MAX) {
        std::cerr << "Error: Duration out of range" << std::endl;
        printUsage(argv[0]);
        return 1;
      }

      durationSec = (int)duration;
      ++i; // Skip the duration argument
    } else if (argv[i][0] != '-') {
      // This is the output file path
      outputPath = argv[i];
    } else {
      std::cerr << "Error: Unknown option " << argv[i] << std::endl;
      printUsage(argv[0]);
      return 1;
    }
  }

  std::cout << "Recording " << durationSec << "s to " << outputPath << std::endl;

  ndk::SpAIBinder binder(AServiceManager_waitForService("amazon.hardware.farfield.IFarfield/default"));
  if (!binder.get()) {
    std::cerr << "Failed to get Farfield service" << std::endl;
    return 1;
  }

  std::shared_ptr<IFarfield> service = IFarfield::fromBinder(binder);
  if (!service) {
    std::cerr << "Service cast failed" << std::endl;
    return 1;
  }

  bool started = false;
  if (!service->startStream(&started).isOk() || !started) {
    std::cerr << "Failed to start stream" << std::endl;
    return 1;
  }

  std::ofstream ofs(outputPath, std::ios::binary);
  if (!ofs.is_open()) {
    std::cerr << "Failed to open file: " << outputPath << std::endl;
    return 1;
  }

  uint32_t totalDataSize = 0;
  ofs.seekp(44); // Skip WAV header for now

  int bufferSize = (kSampleRate * kFrameSize * kReadDurationMs) / 1000;
  std::cout << "Recording for " << durationSec << "s, buffer size: " << bufferSize << " bytes" << std::endl;

  // Record based on system time, like tinycap
  auto startTime = std::chrono::steady_clock::now();
  auto targetDuration = std::chrono::seconds(durationSec);

  int readCount = 0;
  while (true) {
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsed = currentTime - startTime;

    // Check if we've recorded for the requested duration
    if (elapsed >= targetDuration) {
      break;
    }

    std::vector<uint8_t> buffer(bufferSize);
    ReadResult result;
    if (!service->readAudioData(&buffer, bufferSize, &result).isOk()) {
      std::cerr << "readAudioData failed at read " << readCount << std::endl;
      break;
    }

    if (result.bytesRead <= 0) {
      std::cerr << "No data read at iteration " << readCount << std::endl;
      break;
    }

    // Log voice wakeup if detected (for debugging)
    if (result.statusFlags & IFarfield::STATUS_VOICE_WAKEUP_OCCURRED) {
      std::cout << "Voice wakeup detected during recording!" << std::endl;
    }

    ofs.write(reinterpret_cast<const char *>(buffer.data()), result.bytesRead);
    totalDataSize += result.bytesRead;
    readCount++;

    // Progress indicator every second
    if (readCount % 50 == 0) {
      auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
      double progress = (double)elapsedMs / (durationSec * 1000) * 100.0;
      std::cout << "Progress: " << std::fixed << std::setprecision(1) << progress << "% ("
                << elapsedMs / 1000.0 << "s/" << durationSec << "s, " << totalDataSize << " bytes)" << std::endl;
    }
  }

  auto finalTime = std::chrono::steady_clock::now();
  auto actualDuration = std::chrono::duration_cast<std::chrono::milliseconds>(finalTime - startTime);

  std::cout << "Recording completed: " << readCount << " reads, " << totalDataSize
            << " bytes, actual duration: " << actualDuration.count() / 1000.0 << "s" << std::endl;

  ofs.seekp(0);
  writeWavHeader(ofs, totalDataSize);
  ofs.close();

  bool stopped = false;
  service->stopStream(&stopped);

  std::cout << "Recording complete. File saved: " << outputPath << std::endl;
  return 0;
}
