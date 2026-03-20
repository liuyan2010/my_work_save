# Farfield Test Tools

This directory contains test utilities for the Amazon Hardware Farfield service.

## Available Test Tools

### 1. test_audio_recording
Tests audio recording functionality through the AIDL interface.

**Usage:**
```bash
test_audio_recording [OPTIONS] [OUTPUT_FILE]
```

**Options:**
- `-t DURATION` - Recording duration in seconds (default: 10)
- `-h, --help` - Show help message

**Examples:**
```bash
# Record 10 seconds to default location
test_audio_recording

# Record to specific file
test_audio_recording /data/local/tmp/my_recording.wav

# Record for 30 seconds
test_audio_recording -t 30 /data/local/tmp/long_recording.wav

# Show help
test_audio_recording -h
```

**Output Format:**
- Sample Rate: 16000 Hz
- Channels: 2 (ASR + REF)
- Bit Depth: 16-bit PCM
- Format: WAV

### 2. test_led_pattern
Tests LED pattern functionality through the AIDL interface.

**Usage:**
```bash
test_led_pattern [OPTIONS] [PATTERN_NAME]
```

**Options:**
- `-t DURATION` - Duration to run pattern in seconds (default: 5)
- `-s` - Stop animation explicitly (turn off LEDs) after duration
- `-l` - List available patterns by scanning led-resources directory
- `-h, --help` - Show help message

**Examples:**
```bash
# Test default "ready" pattern
test_led_pattern

# Test specific pattern
test_led_pattern active-thinking

# Test pattern for 10 seconds
test_led_pattern -t 10 active-thinking

# Test pattern and turn off LEDs after completion
test_led_pattern -s active-thinking

# List all available patterns
test_led_pattern -l

# Show help
test_led_pattern -h
```

## Building

Both test tools are built as part of the main Android.bp build configuration:

```bash
# Build specific test
mm test_audio_recording
mm test_led_pattern

# Build all tests
mm
```

## Prerequisites

- The `amazon.hardware.farfield-service` must be running
- Appropriate permissions to access the AIDL service
- For LED tests: LED animation files must be present in `/vendor/etc/led-resources/`
- For audio tests: Write permissions to output directory

## Common Issues

- **"Failed to get Farfield service"**: Make sure the farfield service is running
- **Permission denied**: Ensure proper SELinux permissions and file access rights
- **No LED changes**: Verify LED hardware is properly connected and configured
- **Audio file creation fails**: Check write permissions to the output directory
