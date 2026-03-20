/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#pragma once

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <fstream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

struct LedFrame {
  int duration_ms;
  uint8_t r, g, b;                    // Original colors from animation file
  uint8_t adjusted_r, adjusted_g, adjusted_b;  // Pre-computed lightness-adjusted colors
};

struct LedAnimation {
  std::vector<LedFrame> intro_frames;
  std::vector<LedFrame> loop_frames;
  int loop_count = 1;
  bool loop_forever = false;
  int brightness_applied = -1;        // Brightness level used for pre-computation (-1 = not computed)
};

class LedAnimationManager {
 public:
  explicit LedAnimationManager(const std::string& animation_dir);
  ~LedAnimationManager();

  // Non-copyable, non-movable
  LedAnimationManager(const LedAnimationManager&) = delete;
  LedAnimationManager& operator=(const LedAnimationManager&) = delete;
  LedAnimationManager(LedAnimationManager&&) = delete;
  LedAnimationManager& operator=(LedAnimationManager&&) = delete;

  bool PlayAnimation(const std::string& name);
  void StopAnimation();

 private:
  struct AnimationInfo {
    std::string file_path;
    std::unique_ptr<LedAnimation> animation;  // nullptr until loaded

    // Make it movable
    AnimationInfo() = default;
    AnimationInfo(const AnimationInfo&) = delete;
    AnimationInfo& operator=(const AnimationInfo&) = delete;
    AnimationInfo(AnimationInfo&&) = default;
    AnimationInfo& operator=(AnimationInfo&&) = default;
  };

  // Directory scanning
  void ScanAnimationDirectory(const std::string& animation_dir);

  // Lazy loading
  bool EnsureAnimationLoaded(const std::string& name);
  bool LoadAnimationFromFile(const std::string& file_path,
                             LedAnimation& animation);

  // Brightness pre-computation (applies brightness by adjusting HSL lightness)
  void ApplyBrightnessToAnimation(LedAnimation& animation, int brightness);
  void ApplyBrightnessToFrame(LedFrame& frame, int brightness);

  // Animation playback thread
  void AnimationThreadFunc();
  void PlayFrame(const LedFrame& frame);
  void ApplyLedColor(uint8_t r, uint8_t g, uint8_t b);

  // Member variables
  std::unordered_map<std::string, AnimationInfo> available_animations_;

  // Animation playback state
  std::atomic<bool> should_stop_{false};
  std::string current_animation_name_;
  std::chrono::steady_clock::time_point animation_start_time_;
  std::chrono::milliseconds next_frame_time_{0};

  // Threading
  std::unique_ptr<std::thread> animation_thread_;
  std::condition_variable thread_cv_;
  std::atomic<bool> thread_should_exit_{false};
  std::atomic<bool> new_animation_requested_{false};

  // Single mutex for all synchronization
  std::mutex mutex_;

  // LED hardware control
  std::ofstream led_device_;
  uint32_t last_rgb_value_{0xFFFFFFFF};
  // LED lightness value (0-100%), -1 = not initialized
  int led_lightness_{-1};
};
