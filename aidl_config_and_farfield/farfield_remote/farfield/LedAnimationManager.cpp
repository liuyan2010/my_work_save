/*
 * Copyright (c) 2025 Amazon.com, Inc. or its affiliates.  All rights reserved.
 *
 * PROPRIETARY/CONFIDENTIAL.  USE IS SUBJECT TO LICENSE TERMS.
 */

#include "LedAnimationManager.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <sys/stat.h>
#include <dirent.h>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <android-base/logging.h>

// Assuming LOG macro is defined elsewhere
#ifndef LOG
#define LOG(level) std::cout
#endif

// Animation timing constants
constexpr auto kStopCheckInterval = std::chrono::milliseconds(100);

// LED device path constants
constexpr const char* kLedDevicePath = "/sys/class/leds/ga\:0/brightness";
constexpr const char* kLedLightnessPath = "/sys/class/leds/ga\:0/max_lightness";

namespace {

// Color conversion structures
struct HSL {
  double h, s, l;  // Hue (0-360), Saturation (0-1), Lightness (0-1)
};

// RGB to HSL conversion
HSL RgbToHsl(uint8_t r, uint8_t g, uint8_t b) {
  // Normalize RGB values to 0-1 range
  double r_norm = r / 255.0;
  double g_norm = g / 255.0;
  double b_norm = b / 255.0;

  // Find min and max values
  double max_val = std::max({r_norm, g_norm, b_norm});
  double min_val = std::min({r_norm, g_norm, b_norm});
  double delta = max_val - min_val;

  HSL hsl;

  // Calculate Lightness
  hsl.l = (max_val + min_val) / 2.0;

  // Calculate Saturation
  if (delta == 0) {
    hsl.s = 0;  // No saturation (grayscale)
  } else {
    if (hsl.l < 0.5) {
      hsl.s = delta / (max_val + min_val);
    } else {
      hsl.s = delta / (2.0 - max_val - min_val);
    }
  }

  // Calculate Hue
  if (delta == 0) {
    hsl.h = 0;  // Undefined hue (grayscale)
  } else {
    if (max_val == r_norm) {
      hsl.h = 60.0 * (((g_norm - b_norm) / delta) + (g_norm < b_norm ? 6 : 0));
    } else if (max_val == g_norm) {
      hsl.h = 60.0 * (((b_norm - r_norm) / delta) + 2);
    } else {  // max_val == b_norm
      hsl.h = 60.0 * (((r_norm - g_norm) / delta) + 4);
    }
  }

  return hsl;
}

// Helper function for HSL to RGB conversion
double HueToRgb(double p, double q, double t) {
  if (t < 0) t += 1;
  if (t > 1) t -= 1;
  if (t < 1.0/6.0) return p + (q - p) * 6 * t;
  if (t < 1.0/2.0) return q;
  if (t < 2.0/3.0) return p + (q - p) * (2.0/3.0 - t) * 6;
  return p;
}

// HSL to RGB conversion
void HslToRgb(const HSL& hsl, uint8_t& r, uint8_t& g, uint8_t& b) {
  if (hsl.s == 0) {
    // Grayscale
    r = g = b = static_cast<uint8_t>(std::round(hsl.l * 255));
  } else {
    double q = hsl.l < 0.5 ? hsl.l * (1 + hsl.s) : hsl.l + hsl.s - hsl.l * hsl.s;
    double p = 2 * hsl.l - q;

    double h_norm = hsl.h / 360.0;  // Normalize hue to 0-1

    double r_norm = HueToRgb(p, q, h_norm + 1.0/3.0);
    double g_norm = HueToRgb(p, q, h_norm);
    double b_norm = HueToRgb(p, q, h_norm - 1.0/3.0);

    r = static_cast<uint8_t>(std::round(r_norm * 255));
    g = static_cast<uint8_t>(std::round(g_norm * 255));
    b = static_cast<uint8_t>(std::round(b_norm * 255));
  }

  // Clamp values to valid range
  r = std::max(static_cast<uint8_t>(0), std::min(static_cast<uint8_t>(255), r));
  g = std::max(static_cast<uint8_t>(0), std::min(static_cast<uint8_t>(255), g));
  b = std::max(static_cast<uint8_t>(0), std::min(static_cast<uint8_t>(255), b));
}

// Apply lightness adjustment (0-100)
HSL ApplyLightness(const HSL& hsl, int lightness_percent) {
  HSL adjusted = hsl;

  // Convert lightness from 0-100 to 0-1 scale
  double lightness_scale = lightness_percent / 100.0;

  // Apply lightness scaling
  adjusted.l = std::max(0.0, std::min(1.0, hsl.l * lightness_scale));

  return adjusted;
}

// Get max lightness from sysfs
int GetMaxLightness() {
  std::ifstream lightness_file(kLedLightnessPath);
  if (!lightness_file.is_open()) {
    LOG(WARNING) << "Failed to open lightness file: " << kLedLightnessPath;
    return -1;  // Return -1 to indicate failure, skip lightness adjustment
  }

  int lightness = 100;
  lightness_file >> lightness;

  if (lightness_file.fail()) {
    LOG(WARNING) << "Failed to read lightness value from: " << kLedLightnessPath;
    return -1;  // Return -1 to indicate failure, skip lightness adjustment
  }

  // Clamp lightness to valid range (0-100)
  lightness = std::max(0, std::min(100, lightness));
  LOG(INFO) << "LED lightness: " << lightness << "%";
  return lightness;
}

}  // anonymous namespace

LedAnimationManager::LedAnimationManager(const std::string& animation_dir) {
  // Scan directory for animation files during construction
  ScanAnimationDirectory(animation_dir);

  // Start the animation thread
  animation_thread_ = std::make_unique<std::thread>(
      &LedAnimationManager::AnimationThreadFunc, this);
}

LedAnimationManager::~LedAnimationManager() {
  // Signal thread to exit
  thread_should_exit_ = true;
  thread_cv_.notify_all();

  // Wait for thread to join
  if (animation_thread_ && animation_thread_->joinable()) {
    animation_thread_->join();
  }

  // Turn off LEDs
  ApplyLedColor(0, 0, 0);

  // Close LED device node
  if (led_device_.is_open()) {
    led_device_.close();
    LOG(INFO) << "LED device node closed";
  }
}

void LedAnimationManager::ScanAnimationDirectory(const std::string& animation_dir) {
  // Check if directory exists using POSIX stat
  struct stat dir_stat;
  if (stat(animation_dir.c_str(), &dir_stat) != 0 || !S_ISDIR(dir_stat.st_mode)) {
    LOG(ERROR) << "Animation directory does not exist or is not a directory: "
               << animation_dir;
    return;
  }

  // Caller should hold the lock - this is called from constructor so no locking needed
  available_animations_.clear();

  // Open directory using POSIX opendir
  DIR* dir = opendir(animation_dir.c_str());
  if (!dir) {
    LOG(ERROR) << "Failed to open directory: " << animation_dir;
    return;
  }

  // Track if we had any errors during iteration
  bool had_iteration_errors = false;

  struct dirent* entry;
  while ((entry = readdir(dir)) != nullptr) {
    // Skip . and .. entries
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
      continue;
    }

    std::string filename(entry->d_name);

    // Check if file ends with ".animation"
    const std::string animation_ext = ".animation";
    if (filename.length() < animation_ext.length() ||
        filename.compare(filename.length() - animation_ext.length(),
                        animation_ext.length(), animation_ext) != 0) {
      continue;
    }

    // Check if it's a regular file
    std::string full_path = animation_dir + "/" + filename;
    struct stat file_stat;
    if (stat(full_path.c_str(), &file_stat) != 0) {
      LOG(WARNING) << "Error checking file type: " << filename;
      had_iteration_errors = true;
      continue;
    }

    if (!S_ISREG(file_stat.st_mode)) {
      continue;
    }

    // Extract animation name (remove .animation extension)
    std::string animation_name = filename.substr(0, filename.length() - animation_ext.length());

    AnimationInfo info;
    info.file_path = full_path;
    info.animation = nullptr;  // Will be loaded lazily

    available_animations_.emplace(animation_name, std::move(info));
    LOG(INFO) << "Found animation file: " << animation_name;
  }

  closedir(dir);

  if (had_iteration_errors) {
    LOG(WARNING) << "Directory scan completed with some errors";
  }

  LOG(INFO) << "Scanned " << available_animations_.size() << " animation files";
}

bool LedAnimationManager::EnsureAnimationLoaded(const std::string& name) {
  // Caller must hold the mutex
  auto it = available_animations_.find(name);
  if (it == available_animations_.end()) {
    LOG(ERROR) << "Animation not found: " << name;
    return false;
  }

  AnimationInfo& info = it->second;

  // Check if already loaded
  if (info.animation) {
    return true;
  }

  // Load the animation
  info.animation = std::make_unique<LedAnimation>();
  if (!LoadAnimationFromFile(info.file_path, *info.animation)) {
    LOG(ERROR) << "Failed to load animation " << name;
    info.animation.reset();
    return false;
  }

  // Apply lightness adjustment once during loading
  int current_lightness = led_lightness_ == -1 ? GetMaxLightness() : led_lightness_;
  if (current_lightness != -1) {
    led_lightness_ = current_lightness;  // Cache the lightness value
  }
  ApplyBrightnessToAnimation(*info.animation, current_lightness);

  LOG(INFO) << "Loaded animation: " << name;
  return true;
}

bool LedAnimationManager::LoadAnimationFromFile(
    const std::string& file_path,
    LedAnimation& animation) {
  std::ifstream file(file_path);
  if (!file) {
    LOG(ERROR) << "Failed to open animation file: " << file_path;
    return false;
  }

  std::string line;
  bool in_loop_block = false;

  // Extract filename from path for logging
  std::string filename = file_path;
  size_t last_slash = file_path.find_last_of('/');
  if (last_slash != std::string::npos) {
    filename = file_path.substr(last_slash + 1);
  }

  while (std::getline(file, line)) {
    // Skip empty lines
    if (line.empty()) continue;

    // Handle loop directive - check if line starts with "loop"
    if (line.length() >= 4 && line.substr(0, 4) == "loop") {
      in_loop_block = true;
      std::istringstream ss(line);
      std::string token;
      ss >> token; // "loop"
      if (ss >> animation.loop_count) {
        // loop N - finite loop
        animation.loop_forever = false;
      } else {
        // loop - infinite loop
        animation.loop_forever = true;
      }
      continue;
    }

    // Parse pattern line (time_ms:rgb1,rgb2,...)
    size_t colon_pos = line.find(':');
    if (colon_pos == std::string::npos) continue;

    // Parse duration - check for valid integer
    std::string duration_str = line.substr(0, colon_pos);
    char* end_ptr = nullptr;
    long duration_long = std::strtol(duration_str.c_str(), &end_ptr, 10);

    // Check if conversion was successful and value is in valid range
    if (end_ptr == duration_str.c_str() || *end_ptr != '\0' ||
        duration_long < 0 || duration_long > INT_MAX) {
      LOG(WARNING) << "Failed to parse duration in " << filename
                  << ": " << line;
      continue;
    }

    int duration = static_cast<int>(duration_long);
    std::string colors_str = line.substr(colon_pos + 1);

    // Parse RGB colors - handle multiple LEDs per line
    std::istringstream color_stream(colors_str);
    std::string rgb_token;

    std::vector<LedFrame> frames_for_line;

    while (std::getline(color_stream, rgb_token, ',')) {
      // Trim whitespace
      rgb_token.erase(0, rgb_token.find_first_not_of(" \t"));
      rgb_token.erase(rgb_token.find_last_not_of(" \t") + 1);

      uint8_t r = 0, g = 0, b = 0;

      if (rgb_token.size() == 3) {
        // 3-digit hex format (e.g., "F0A")
        // Parse each hex digit safely
        char* end_ptr_r = nullptr;
        char* end_ptr_g = nullptr;
        char* end_ptr_b = nullptr;

        std::string r_str(1, rgb_token[0]);
        std::string g_str(1, rgb_token[1]);
        std::string b_str(1, rgb_token[2]);

        long r_val = std::strtol(r_str.c_str(), &end_ptr_r, 16);
        long g_val = std::strtol(g_str.c_str(), &end_ptr_g, 16);
        long b_val = std::strtol(b_str.c_str(), &end_ptr_b, 16);

        if (end_ptr_r != r_str.c_str() && *end_ptr_r == '\0' && r_val >= 0 && r_val <= 15 &&
            end_ptr_g != g_str.c_str() && *end_ptr_g == '\0' && g_val >= 0 && g_val <= 15 &&
            end_ptr_b != b_str.c_str() && *end_ptr_b == '\0' && b_val >= 0 && b_val <= 15) {
          // Multiply by 17 to convert 4-bit (0-15) to 8-bit (0-255)
          r = static_cast<uint8_t>(r_val * 17);
          g = static_cast<uint8_t>(g_val * 17);
          b = static_cast<uint8_t>(b_val * 17);
        } else {
          LOG(WARNING) << "Invalid 3-digit hex color in " << filename
                      << ": " << rgb_token;
          continue;
        }
      } else if (rgb_token.size() == 6) {
        // 6-digit hex format (e.g., "FF00AA")
        char* end_ptr_r = nullptr;
        char* end_ptr_g = nullptr;
        char* end_ptr_b = nullptr;

        std::string r_str = rgb_token.substr(0, 2);
        std::string g_str = rgb_token.substr(2, 2);
        std::string b_str = rgb_token.substr(4, 2);

        long r_val = std::strtol(r_str.c_str(), &end_ptr_r, 16);
        long g_val = std::strtol(g_str.c_str(), &end_ptr_g, 16);
        long b_val = std::strtol(b_str.c_str(), &end_ptr_b, 16);

        if (end_ptr_r != r_str.c_str() && *end_ptr_r == '\0' && r_val >= 0 && r_val <= 255 &&
            end_ptr_g != g_str.c_str() && *end_ptr_g == '\0' && g_val >= 0 && g_val <= 255 &&
            end_ptr_b != b_str.c_str() && *end_ptr_b == '\0' && b_val >= 0 && b_val <= 255) {
          r = static_cast<uint8_t>(r_val);
          g = static_cast<uint8_t>(g_val);
          b = static_cast<uint8_t>(b_val);
        } else {
          LOG(WARNING) << "Invalid 6-digit hex color in " << filename
                      << ": " << rgb_token;
          continue;
        }
      } else {
        LOG(WARNING) << "Invalid color format in " << filename
                    << ": " << rgb_token << " (expected 3 or 6 hex digits)";
        continue;
      }

      LedFrame frame{duration, r, g, b, r, g, b};  // Initialize adjusted colors same as original
      frames_for_line.push_back(frame);
    }

    // For now, just use the first LED's color (matching original behavior)
    if (!frames_for_line.empty()) {
      if (in_loop_block) {
        animation.loop_frames.push_back(frames_for_line[0]);
      } else {
        animation.intro_frames.push_back(frames_for_line[0]);
      }
    }
  }

  return true;  // Successfully parsed the file
}

void LedAnimationManager::ApplyBrightnessToAnimation(LedAnimation& animation, int brightness) {
  // Skip if brightness is already applied or if brightness doesn't require adjustment
  if (animation.brightness_applied == brightness) {
    return;  // Already computed for this brightness level
  }

  // Apply brightness to all intro frames (by adjusting HSL lightness)
  for (auto& frame : animation.intro_frames) {
    ApplyBrightnessToFrame(frame, brightness);
  }

  // Apply brightness to all loop frames (by adjusting HSL lightness)
  for (auto& frame : animation.loop_frames) {
    ApplyBrightnessToFrame(frame, brightness);
  }

  // Mark the brightness level that was applied
  animation.brightness_applied = brightness;

  LOG(INFO) << "Applied brightness adjustment (" << brightness << "%)";
}

void LedAnimationManager::ApplyBrightnessToFrame(LedFrame& frame, int brightness) {
  // If brightness is -1 or 100, no adjustment needed
  if (brightness < 0 || brightness >= 100) {
    frame.adjusted_r = frame.r;
    frame.adjusted_g = frame.g;
    frame.adjusted_b = frame.b;
    return;
  }

  // Apply brightness by adjusting HSL lightness component
  HSL hsl = RgbToHsl(frame.r, frame.g, frame.b);
  HSL adjusted_hsl = ApplyLightness(hsl, brightness);
  HslToRgb(adjusted_hsl, frame.adjusted_r, frame.adjusted_g, frame.adjusted_b);
}

bool LedAnimationManager::PlayAnimation(const std::string& name) {
  // Check if animation exists and signal the animation thread to load and play
  {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = available_animations_.find(name);
    if (it == available_animations_.end()) {
      LOG(ERROR) << "Animation not found: " << name;
      return false;
    }

    should_stop_ = true;  // Stop current animation first
    current_animation_name_ = name;
    new_animation_requested_ = true;
  }

  thread_cv_.notify_one();
  return true;
}

void LedAnimationManager::StopAnimation() {
  {
    std::lock_guard<std::mutex> lock(mutex_);
    should_stop_ = true;
  }
  thread_cv_.notify_one();
}

void LedAnimationManager::AnimationThreadFunc() {
  while (!thread_should_exit_) {
    // Wait for animation request or exit signal
    std::string animation_name;
    LedAnimation* animation = nullptr;

    {
      std::unique_lock<std::mutex> lock(mutex_);

      thread_cv_.wait(lock, [this] {
        return new_animation_requested_.load() || thread_should_exit_.load();
      });

      if (thread_should_exit_) {
        LOG(INFO) << "Animation thread exit";
        break;
      }

      if (new_animation_requested_) {
        new_animation_requested_ = false;
        should_stop_ = false;
        animation_name = current_animation_name_;

        // Load the animation if not already loaded (this happens in the animation thread)
        if (!EnsureAnimationLoaded(animation_name)) {
          LOG(ERROR) << "Failed to load animation: " << animation_name;
          continue;
        }

        // Get the animation data
        auto it = available_animations_.find(animation_name);
        if (it != available_animations_.end() && it->second.animation) {
          animation = it->second.animation.get();
        }
      }
    } // Lock released here

    if (!animation) {
      LOG(ERROR) << "Animation not available after loading: " << animation_name;
      continue;
    }

    // Initialize animation timeline
    animation_start_time_ = std::chrono::steady_clock::now();
    next_frame_time_ = std::chrono::milliseconds(0);

    // Play intro frames
    for (const auto& frame : animation->intro_frames) {
      if (should_stop_ || thread_should_exit_ || new_animation_requested_) {
        break;
      }
      PlayFrame(frame);
    }

    // Play loop frames
    if (!should_stop_ && !thread_should_exit_ && !new_animation_requested_ && !animation->loop_frames.empty()) {
      int loop_iterations = 0;

      while (!should_stop_ && !thread_should_exit_ && !new_animation_requested_) {
        if (!animation->loop_forever && loop_iterations >= animation->loop_count) {
          break;
        }

        for (const auto& frame : animation->loop_frames) {
          if (should_stop_ || thread_should_exit_ || new_animation_requested_) {
            break;
          }
          PlayFrame(frame);
        }

        if (!animation->loop_forever) {
          loop_iterations++;
        }
      }
    }
  }
}

void LedAnimationManager::PlayFrame(const LedFrame& frame) {
  // Use pre-computed brightness-adjusted colors
  ApplyLedColor(frame.adjusted_r, frame.adjusted_g, frame.adjusted_b);

  // Calculate when this frame should end based on absolute timeline
  next_frame_time_ += std::chrono::milliseconds(frame.duration_ms);
  auto target_time = animation_start_time_ + next_frame_time_;

  // Sleep until the target time, checking for stop conditions at regular intervals
  auto now = std::chrono::steady_clock::now();
  while (now < target_time && !should_stop_.load() && !thread_should_exit_.load() && !new_animation_requested_.load()) {
    auto sleep_duration = std::min(
        std::chrono::duration_cast<std::chrono::milliseconds>(target_time - now),
        kStopCheckInterval);

    std::this_thread::sleep_for(sleep_duration);
    now = std::chrono::steady_clock::now();
  }
}

void LedAnimationManager::ApplyLedColor(uint8_t r, uint8_t g, uint8_t b) {
  // Combine RGB values into a single 24-bit value (0xRRGGBB format)
  uint32_t rgb_value = (static_cast<uint32_t>(r) << 16) |
                       (static_cast<uint32_t>(g) << 8) |
                       static_cast<uint32_t>(b);

  // Only write to hardware if color has changed
  if (rgb_value == last_rgb_value_) {
    return;
  }

  // Open LED device on first use
  if (!led_device_.is_open()) {
    led_device_.open(kLedDevicePath);
    if (!led_device_.is_open()) {
      LOG(WARNING) << "Failed to open LED device node: " << kLedDevicePath;
      // Still log the color change for test verification
      LOG(INFO) << "LED Color (no hardware): R=" << static_cast<int>(r)
                << " G=" << static_cast<int>(g) << " B=" << static_cast<int>(b)
                << " (brightness adjusted)";
      // Reset to force retry on next ApplyLedColor call
      last_rgb_value_ = 0xFFFFFFFF;
      return;
    }
    LOG(INFO) << "LED device node opened successfully";
  }

  // Write to the persistent LED device handle
  // Write as hexadecimal string (e.g., "0xff0000" for red)
  //led_device_ << "0x" << std::hex << 0xff0000 << std::endl;
    led_device_ << rgb_value << std::endl;
  led_device_.flush();  // Ensure data is written immediately

  LOG(INFO) << "LED Color: R=" << static_cast<int>(r)
            << " G=" << static_cast<int>(g) << " B=" << static_cast<int>(b)
            << " (0x" << std::hex << rgb_value << std::dec << ")"
            << " (brightness adjusted)";

  last_rgb_value_ = rgb_value;
}
