#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <string_view>

namespace autogpt {

struct RGBColor {
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
};

struct StylePreset {
    std::string_view id;
    std::string_view displayName;
    std::array<RGBColor, 5> palette;

    // Relative visual tuning values in the range 0.0 to 1.0.
    float ornamentDensity;
    float glowStrength;
    float atmosphereStrength;
    float foregroundDensity;
};

[[nodiscard]] std::span<StylePreset const> getStylePresets() noexcept;
[[nodiscard]] StylePreset const* findStylePreset(std::string_view id) noexcept;

} // namespace autogpt
