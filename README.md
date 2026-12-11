# FramePerfect Ding

A Geometry Dash 2.2091 Geode mod prototype for timing-interaction feedback.

## What this first build does

- Hooks player input and selected interaction callbacks.
- Shows a top-left timing-candidate notification with the measured frame rate.
- Plays a short built-in game sound when a candidate is detected.
- Includes settings for the notification and sound.

**Important:** this is an interaction-candidate detector, not yet a mathematically verified one-frame-window detector. Current FPS is not the same thing as the minimum FPS required for a frame perfect. The HUD marks candidates with a question mark until timing-window analysis is implemented.

## Build

Push to GitHub or run the **Build Geode mod** workflow manually. GitHub Actions installs the Geode SDK/toolchain and builds the Windows x64 `.geode` package.

The workflow uploads an artifact named `geode-build-win`.

Target: Geometry Dash **2.2091**, Windows x64.
