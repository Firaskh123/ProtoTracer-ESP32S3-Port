# Custom changes in this fork

Everything here is specific to one build (ESP32-S3 N16R8, two P2.5 64x32 HUB75 panels chained to 128x32). It is not upstream code. Look for `[CUSTOM - Firaskh123 fork]` at the top of changed files.

| File | What changed |
|------|--------------|
| `platformio.ini` | Platform pinned to pioarduino 55.03.38, board `esp32_s3_n8r8`, PSRAM DMA flags removed, colour depth 6 bits, `OTA_BTN=0`, default env `esp32s3`, `set_mklittlefs.py` removed |
| `src/main.cpp` | USB serial TX timeout (10 ms) so it boots without a serial monitor, forced offline boot (`kForceOfflineBoot`), panel driver restart after BLE init, vertical flip of media frames |
| `src/Controllers/TasESP32S3KitV1.h` | **Pin layout (change for your wiring)**, chained 128x32 drawing, runtime brightness, optional RGB boot test (`HUB75_BOOT_COLOR_TEST`, off) |
| `src/Menu/ESPMenu.h` | Guards for a missing display, lip sync (mic) **off by default** (`MIC_DEFAULT_ENABLED`) because no mic is wired and GPIO1 picks up noise |
| `src/Animation/JsonDrivenProtogenAnimation.h` | Per-expression `show_mouth` is now applied |
| `data/example_animation.json`, `src/Animation/example_animation.json` | `Default` no longer forces brightness, `Heart` strength 1.0 (`data/` needs "Upload Filesystem Image") |
| `.gitmodules` | URL for the `lib/RevEng_PAJ7620` submodule; clone with `--recursive` |

Settings from the web app (face, colour, brightness, voice) are not saved across reboots.
