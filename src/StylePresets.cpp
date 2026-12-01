#include "StylePresets.hpp"

#include <algorithm>

namespace autogpt {
namespace {

constexpr std::array<StylePreset, 7> kStylePresets{{
    {
        "hell",
        "Hell",
        {{{20, 8, 12}, {91, 14, 23}, {176, 35, 25}, {255, 91, 28}, {255, 190, 92}}},
        0.82f, 0.76f, 0.88f, 0.58f
    },
    {
        "nightmare",
        "Nightmare",
        {{{10, 8, 22}, {42, 18, 65}, {107, 36, 116}, {188, 38, 75}, {228, 117, 151}}},
        0.90f, 0.82f, 0.95f, 0.72f
    },
    {
        "unknown",
        "Unknown",
        {{{13, 19, 27}, {44, 61, 72}, {98, 121, 128}, {150, 169, 160}, {206, 211, 190}}},
        0.68f, 0.34f, 0.78f, 0.46f
    },
    {
        "creepypasta",
        "Creepypasta",
        {{{8, 8, 10}, {35, 17, 22}, {93, 24, 33}, {160, 49, 53}, {205, 177, 156}}},
        0.86f, 0.48f, 0.96f, 0.66f
    },
    {
        "mysterious",
        "Mysterious",
        {{{8, 18, 38}, {17, 53, 76}, {34, 108, 120}, {107, 105, 125}, {224, 174, 105}}},
        0.72f, 0.52f, 0.84f, 0.54f
    },
    {
        "void",
        "Void",
        {{{3, 4, 12}, {15, 13, 39}, {47, 39, 104}, {35, 112, 160}, {121, 74, 220}}},
        0.78f, 0.88f, 0.92f, 0.62f
    },
    {
        "society",
        "Society",
        {{{13, 23, 37}, {28, 60, 76}, {193, 151, 83}, {229, 211, 169}, {143, 69, 61}}},
        0.96f, 0.58f, 0.64f, 0.88f
    }
}};

} // namespace

std::span<StylePreset const> getStylePresets() noexcept {
    return kStylePresets;
}

StylePreset const* findStylePreset(std::string_view id) noexcept {
    auto const it = std::find_if(
        kStylePresets.begin(),
        kStylePresets.end(),
        [id](StylePreset const& preset) {
            return preset.id == id;
        }
    );

    return it == kStylePresets.end() ? nullptr : &*it;
}

} // namespace autogpt
