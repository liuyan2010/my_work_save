# Amazon Remote Audio HAL

## 🔑 Key Components

### Libraries

- **`adpcm_codec/`** – IMA ADPCM decoder and unit test (`imaadpcm_test.cpp`).
- **`opus_codec/`** – Opus decoder and unit test (`opus_test.cpp`).
- **`single_audio_decoder.*`** – Unified current remote codec instance used in the HAL.

### HAL

- **`audio_remote_hal.cpp`** – Core Remote Audio HAL implementation.
- **`remote_audio_codec.h`** – Abstraction layer that connects the HAL with codec libraries.

### Tools / Tests

- **`audio_remote_test.cpp`** - Source File for the general test file
- **`imaadpcm_test.cpp`** - Source File for the adpcm codec test file
- **`opus_test.cpp`** - Source File for the opus codec test file

### Architecture

- **/integration_guide/Integration and Deployment Guide for ADPCM Voice Decoder Library.pdf** - Architecture Introduction of Amazon Remote Audio HAL



---

## ⚙️ Build Instructions

1. Place the repository inside your directory (for example somewhere under **vendor** directory, e.g., `vendor/<odm>/<project>/`).
2. From the AOSP root:
   
   ```bash
   source build/envsetup.sh
   lunch <target>    # e.g., aosp_arm64-userdebug
   ```
3. Build the Modules
   
   ```bash
   make amazon.audio.btle.default -j${proc}
   ```
4. Local Deployment
   
   ```bash
   adb root && adb remount
   adb push amazon.audio.btle.default.so /vendor/lib/hw && adb reboot
   ```

## ⚙️ Dump Data and Test Instructions

1. Set the macro flag in .mk or code to enable dumping data
   ```bash
   #define DEBUG_DUMP_BT_VOICE_RAW
   #define DEBUG_DUMP_BT_VOICE_PCM
   ```
2. Modify the permission of path

```bash
adb root
adb shell chmod 777 /data
```

4. Use the voice search and dump data and pull data
   
   ```bash
   adb pull /data/audio_BT_dump.bin ./
   ```
5. Build Test File
   
   ```bash
   make amazon.btle_audio_hal_test -j${proc}
   ```
6. Local Deploy and Test File
   
   ```bash
   make amazon.btle_audio_hal_test -j${proc}
   adb push imaadpcm_test /data/local/tmp/
   adb shell /data/local/tmp/imaadpcm_test /data/audio_BT_dump.bin /data/adpcm_decode.pcm FRAME_SIZE
   ```

7.Verify Unit Test Result

```bash
make amazon.btle_audio_hal_test -j${proc}
adb push imaadpcm_test /data/local/tmp/
adb pull  /data/adpcm_decode.pcm ./    #verify the file
```