# FramePerfect Ding

A Geometry Dash 2.2091 Geode mod project with two separate development tracks.

## Stable release

The `main` branch is reserved for the finished player-facing mod: automatic frame-perfect recognition, a short ding, and a top-left notification showing the minimum FPS threshold. It is intended to behave as a normal independent Geode mod, not as a debug/test overlay.

**Current status:** the SDK metadata/CI compatibility issue has been fixed. The frame-perfect recognition algorithm and gameplay hooks are still being implemented; this repository does not yet contain a verified finished release. Do not treat an experimental build as a stable release.

## Experimental

The `experimental` branch has its own GitHub Actions workflow and uses a Debug build. It is where detection experiments and new features belong. Changes there do not automatically become stable releases.

## Build targets

- Geometry Dash 2.2091, Windows x64
- Geode SDK installed by GitHub Actions
- Stable workflow: `main`
- Experimental workflow: `experimental`

The workflows produce separate build artifacts. A successful compile confirms packaging, not in-game detection accuracy.
