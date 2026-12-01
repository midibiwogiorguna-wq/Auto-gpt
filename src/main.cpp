#include <Geode/Geode.hpp>

#include "StylePresets.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    auto const presets = autogpt::getStylePresets();

    log::info(
        "AUTO GPT loaded. {} decoration style presets are registered.",
        presets.size()
    );
}
