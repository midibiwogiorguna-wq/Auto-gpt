# AUTO GPT

AUTO GPT is a Geode mod for Geometry Dash 2.2091. It decorates the currently selected level objects with style-driven framing and small geometric details.

## Styles

- **Hell** — red and ember palette with sharp geometric accents.
- **Nightmare** — dark violet and crimson palette with dense, irregular details.
- **Unknown** — muted cool tones and abstract shapes.
- **Creepypasta** — dark red palette with unsettling crosses and triangles.
- **Mysterious** — deep blue and teal palette with circles and arrows.
- **Void** — deep blue-violet palette with sparse, glowing details.
- **Society** — structured framing with a denser, ordered geometric pattern.

## Implemented in the current source

- AUTO GPT button added to the Geometry Dash level editor.
- Style picker with all seven presets and a remembered selection.
- Generator uses the current editor selection as its decoration bounds.
- Generated framing uses Geometry Dash 2.2 decorative line and tiny-shape objects.
- A palette color trigger assigns a style colour channel to the generated decoration.
- Generated objects are added as one undo action and selected after placement.

This is an early procedural implementation, not an AI image or text model. It currently decorates around the selected objects rather than rebuilding their block designs. A separate preview, more complex block design generation, layered backgrounds and improved style-specific effects remain planned.

## Target

- Geometry Dash: **2.2091**
- Geode SDK: **v6.0.0**
- Primary platform: **Android 64-bit**

## Android build

A GitHub Actions workflow builds the Android 64-bit `.geode` package on pushes to `main`. The output is uploaded as a workflow artifact when the build succeeds.

The official [Geode Android build guide](https://docs.geode-sdk.org/getting-started/create-mod/#build-for-android) explains the SDK, NDK and manual build requirements.

## Project structure

- `mod.json` — Geode metadata and target game version.
- `CMakeLists.txt` — native build configuration.
- `src/main.cpp` — editor button and popup entry point.
- `src/StylePresets.*` — seven visual style presets.
- `src/StylePickerPopup.*` — style picker UI.
- `src/DecorationGenerator.*` — selection bounds and procedural decoration placement.
- `docs/ROADMAP.md` — planned implementation stages.

## Safety and editing

The generator is designed to use decorative objects only; it does not intentionally change the selected gameplay objects or their hitboxes. Test on a copy of a level first. The current implementation has not yet been verified in-game, and the Android build must pass before an installable mod can be shared.
