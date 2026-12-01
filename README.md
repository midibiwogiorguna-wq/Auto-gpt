# AUTO GPT

AUTO GPT is a Geode mod project for Geometry Dash **2.2091**. It adds a style picker to the level editor and procedurally places decorative frames and accents around the currently selected objects.

## Visual styles

- **Hell** — ember reds, sharp motifs and dense framing.
- **Nightmare** — dark violet/crimson palette with unsettling geometric accents.
- **Unknown** — muted cool tones and abstract details.
- **Creepypasta** — deep reds, crosses, triangles and distressed motifs.
- **Mysterious** — deep blue/teal palette with circles, arrows and subtle highlights.
- **Void** — near-black blue/violet palette with restrained glowing details.
- **Society** — ordered architectural framing, repeated panels and gold-toned accents.

## Current implementation

- An AUTO GPT entry button in the Geometry Dash level editor.
- Seven selectable styles, with the last choice remembered.
- Selection-bound detection based on the objects selected in the editor.
- Layered top, bottom and side framing using decorative line objects.
- Style-specific geometric motifs, corner ornaments and ambient accents.
- Three palette channels for primary, detail and highlight colors.
- A mobile safety cap of 1,200 generated objects per run.
- One undo-list entry for the entire generated decoration.

AUTO GPT is currently a **procedural decoration tool**, not a remote AI service or an AI model. It uses the selected objects' bounds to design a frame around them. It does not yet rebuild every block into bespoke top-level decoration. A visual before/after preview, explicit range markers, more detailed block-by-block decoration, and advanced background/foreground systems remain in development.

## Compatibility and builds

- Geometry Dash: **2.2091**
- Geode SDK: **6.0.0**
- Android: **ARM64 and ARM32** packages built successfully from the current generator source.
- iOS and macOS: included in the automated build matrix.
- Windows: included in the automated build matrix; the Windows runner has had a Ninja download failure, so that target still needs a clean successful run.

The Android ARM64 package is the correct architecture for most modern Android phones, including the Samsung Galaxy A54. ARM32 is included for older 32-bit Android devices. A successful compile is not the same as a device/in-game compatibility test: the mod still needs testing inside Geometry Dash on each platform.

## Android installation

1. Download the Android64 `.geode` package from the build artifact.
2. Back up the level you plan to test.
3. Copy the file into:
   `/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/`
4. Launch Geometry Dash through Geode and check the installed-mod list.

If Android offers an app picker when opening the file, choose Geode. The manual folder method above is the fallback.

## Build automation

GitHub Actions builds Windows x64, macOS, iOS ARM64, Android ARM32 and Android ARM64. Successful platform builds are combined into a universal Geode package.

## Project structure

- `mod.json` — Geode metadata and supported game versions.
- `CMakeLists.txt` — native build configuration.
- `src/main.cpp` — editor button and popup entry point.
- `src/StylePresets.*` — seven palettes and visual tuning values.
- `src/StylePickerPopup.*` — style selection UI.
- `src/DecorationGenerator.*` — procedural object placement.
- `docs/ROADMAP.md` — remaining implementation and testing work.

## Editing safety

The generator is designed to add decorative objects only; it does not intentionally change the selected gameplay objects or their hitboxes. Always test on a copy of a level first. The generated decorations can be undone through Geometry Dash's undo action.
