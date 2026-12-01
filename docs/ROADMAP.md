# AUTO GPT roadmap

## Stage 1 — Project foundation

- [x] Create the Geode CMake project.
- [x] Target Geometry Dash 2.2091 with Geode 6.0.0.
- [x] Register the seven requested visual style presets.
- [x] Compile Android ARM64 and Android ARM32 packages.

## Stage 2 — Editor integration

- [x] Add an AUTO GPT entry point inside the level editor.
- [x] Add a style picker for all seven requested styles.
- [x] Remember the last selected style.
- [ ] Add explicit start/end range selection independent of object selection.
- [ ] Add density, detail and framing controls.

## Stage 3 — Decoration planner

- [x] Generate a decoration frame from the selected objects' bounds.
- [x] Add layered rails, geometric motifs, corner ornaments and ambient accents.
- [x] Apply separate primary, detail and highlight palette channels.
- [x] Add a mobile object-count cap.
- [x] Keep generated objects in one undo action.
- [ ] Add varied block-by-block designs that respond to each block's shape.
- [ ] Add deeper style-specific background and foreground systems.
- [ ] Add overlap checks for irregular and rotated selections.

## Stage 4 — Preview and editing safety

- [ ] Show a before/after preview before applying generated decoration.
- [ ] Keep generated objects grouped or tagged for later editing.
- [ ] Add an explicit remove-last-generation action.
- [x] Keep the generator limited to decorative object IDs.
- [ ] Test on real devices and verify visual results, channel behavior and undo/redo.

## Stage 5 — Cross-platform release

- [x] Build Android ARM64.
- [x] Build Android ARM32.
- [ ] Complete iOS and macOS builds from the latest source revision.
- [ ] Complete Windows x64 build.
- [ ] Test on Geometry Dash 2.2091 + Geode 6.0.0 on each supported platform.
- [ ] Publish a universal, device-tested release.
