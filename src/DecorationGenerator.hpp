#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/EditorUI.hpp>
#include "StylePresets.hpp"

namespace autogpt {

struct DecorationResult {
    int objectCount = 0;
    bool success = false;
    std::string message;
};

DecorationResult decorateSelection(
    EditorUI* editorUI,
    StylePreset const& preset
);

} // namespace autogpt
