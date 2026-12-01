# AUTO GPT roadmap

## Stage 1 — Project foundation

- [x] Create the Geode CMake project.
- [x] Target Geometry Dash 2.2091 with Geode v6.0.0.
- [x] Register the seven requested visual style presets.
- [ ] Build and verify the mod for Android 64-bit.

## Stage 2 — Editor integration

- [x] Add an AUTO GPT entry point inside the level editor.
- [x] Add a style picker for Hell, Nightmare, Unknown, Creepypasta, Mysterious, Void and Society.
- [x] Remember the last selected style.
- [ ] Add explicit start/end range selection independent of object selection.
- [ ] Add density, detail and framing controls.

## Stage 3 — Decoration planner

- [x] Generate a decoration frame from the selected objects' bounds.
- [x] Use decorative line and geometric accent objects.
- [x] Apply a dedicated palette colour channel.
- [x] Keep all generated objects in one undo action.
- [ ] Build more varied block designs and layered structures for each style.
- [ ] Add background, foreground and atmospheric detail systems.
- [ ] Add spacing and overlap checks for irregular or rotated selections.

## Stage 4 — Preview and editing safety

- [ ] Show a preview before applying the generated decoration.
- [ ] Keep generated objects grouped or tagged so they can be selected again.
- [ ] Add an explicit remove-last-generation action.
- [ ] Test on Android and verify performance on large selections.

## Stage 5 — Release

- [ ] Pass the Android 64-bit build.
- [ ] Test on Geometry Dash 2.2091 with Geode v6.0.0.
- [ ] Test a range of level shapes and confirm undo/redo behavior.
- [ ] Package and publish a verified Android build.
