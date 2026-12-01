#pragma once

#include <Geode/Geode.hpp>
#include "StylePresets.hpp"

namespace autogpt {

struct DecorationResult {
    int objectCount = 0;
    bool success = false;
    std::string message;
};

DecorationResult decorateSelection(
    geode::EditorUI* editorUI,
    StylePreset const& preset
);

} // namespace autogpt
