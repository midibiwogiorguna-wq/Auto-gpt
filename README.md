# AUTO GPT

AUTO GPT is a Geode mod project for Geometry Dash 2.2091. Its goal is to help decorate a selected section of a level using distinct, high-detail visual styles.

## Planned styles

- **Hell** — hot reds, ember tones, scorched framing and intense contrast.
- **Nightmare** — dark violet and crimson atmosphere with unsettling detail.
- **Unknown** — muted, unfamiliar colors and abstract shapes.
- **Creepypasta** — eerie contrast, distressed details and unsettling atmosphere.
- **Mysterious** — deep blues, teals and subtle warm highlights.
- **Void** — near-black space, restrained neon accents and depth.
- **Society** — polished, high-end level decoration with layered structures, controlled colors and dense detail.

## Current status

This repository is the initial source scaffold. It contains the Geode project setup and the seven style preset definitions. The in-editor selection UI, decoration placement engine, preview and undo support are not implemented yet. No installable `.geode` build is included at this stage.

## Target

- Geometry Dash: **2.2091**
- Geode SDK: **v6.0.0**
- Primary platform: **Android 64-bit**

## Build requirements

Building an Android Geode mod requires the Geode SDK/CLI, Android NDK and Android Geode binaries. Follow the official [Geode Android build guide](https://docs.geode-sdk.org/getting-started/create-mod/#build-for-android).

Typical Android 64-bit build commands:

```sh
geode sdk install-binaries -p android64
geode build -p android64
```

The resulting `.geode` package is produced in the Android build output folder. It must be tested in Geometry Dash with the matching Geode version before it is considered ready.

## Project structure

- `mod.json` — Geode metadata and target game version.
- `CMakeLists.txt` — native build configuration.
- `src/main.cpp` — mod entry point.
- `src/StylePresets.*` — style names and visual parameter palettes.
- `docs/ROADMAP.md` — planned implementation stages.

## Important

AUTO GPT is intended to add decorative visuals only. It should not change gameplay paths, hitboxes or object behavior. The eventual generator should offer a preview and an undo path before committing changes to a level.
