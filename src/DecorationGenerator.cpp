#include "DecorationGenerator.hpp"

#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/UndoObject.hpp>

#include <algorithm>
#include <cmath>
#include <string>

using namespace geode::prelude;

namespace autogpt {
namespace {

constexpr int kColorTriggerObject = 899;
constexpr int kGlowLineObject = 1755;
constexpr int kTinyCircleObject = 1764;
constexpr int kTinyCrossObject = 1765;
constexpr int kTinyTriangleObject = 1766;
constexpr int kTinyRectangleObject = 1767;
constexpr int kTinyArrowObject = 1768;

struct Bounds {
    float minX = 0.f;
    float maxX = 0.f;
    float minY = 0.f;
    float maxY = 0.f;
};

bool getSelectionBounds(EditorUI* ui, Bounds& bounds, int& selectedCount) {
    if (!ui) return false;

    auto selected = ui->getSelectedObjects();
    if (!selected || selected->count() == 0) return false;

    bool first = true;
    for (int i = 0; i < selected->count(); ++i) {
        auto object = static_cast<GameObject*>(selected->objectAtIndex(i));
        if (!object) continue;

        auto rect = object->getObjectRect();
        if (first) {
            bounds.minX = rect.getMinX();
            bounds.maxX = rect.getMaxX();
            bounds.minY = rect.getMinY();
            bounds.maxY = rect.getMaxY();
            first = false;
        }
        else {
            bounds.minX = std::min(bounds.minX, rect.getMinX());
            bounds.maxX = std::max(bounds.maxX, rect.getMaxX());
            bounds.minY = std::min(bounds.minY, rect.getMinY());
            bounds.maxY = std::max(bounds.maxY, rect.getMaxY());
        }
        ++selectedCount;
    }

    return !first && selectedCount > 0;
}

void appendObject(
    std::string& output,
    int objectID,
    float x,
    float y,
    float rotation,
    float scale,
    int colorChannel,
    int zLayer,
    int zOrder
) {
    output += fmt::format(
        "1,{},2,{:.2f},3,{:.2f},6,{:.1f},21,{},24,{},25,{},32,{:.2f};",
        objectID, x, y, rotation, colorChannel, zLayer, zOrder, scale
    );
}

int motifForStyle(std::string_view style, int step) {
    if (style == "hell") {
        constexpr int motifs[] = {kTinyTriangleObject, kTinyCrossObject, kTinyTriangleObject, kTinyCircleObject};
        return motifs[step % 4];
    }
    if (style == "nightmare") {
        constexpr int motifs[] = {kTinyCrossObject, kTinyCircleObject, kTinyArrowObject, kTinyCrossObject};
        return motifs[step % 4];
    }
    if (style == "unknown") {
        constexpr int motifs[] = {kTinyArrowObject, kTinyRectangleObject, kTinyCircleObject, kTinyTriangleObject};
        return motifs[step % 4];
    }
    if (style == "creepypasta") {
        constexpr int motifs[] = {kTinyCrossObject, kTinyTriangleObject, kTinyCrossObject, kTinyRectangleObject};
        return motifs[step % 4];
    }
    if (style == "mysterious") {
        constexpr int motifs[] = {kTinyCircleObject, kTinyTriangleObject, kTinyArrowObject, kTinyCircleObject};
        return motifs[step % 4];
    }
    if (style == "void") {
        constexpr int motifs[] = {kTinyCircleObject, kTinyCircleObject, kTinyCrossObject, kTinyArrowObject};
        return motifs[step % 4];
    }

    // Society: a more structured mix of rectangles, lines and geometric accents.
    constexpr int motifs[] = {kTinyRectangleObject, kTinyCircleObject, kTinyRectangleObject, kTinyCrossObject};
    return motifs[step % 4];
}

} // namespace

DecorationResult decorateSelection(EditorUI* editorUI, StylePreset const& preset) {
    DecorationResult result;

    auto editor = LevelEditorLayer::get();
    if (!editor || !editorUI) {
        result.message = "The level editor is not available.";
        return result;
    }

    Bounds bounds;
    int selectedCount = 0;
    if (!getSelectionBounds(editorUI, bounds, selectedCount)) {
        result.message = "Select the part of your level you want decorated first.";
        return result;
    }

    auto width = bounds.maxX - bounds.minX;
    auto height = bounds.maxY - bounds.minY;
    if (width < 24.f) {
        auto padding = (24.f - width) * .5f;
        bounds.minX -= padding;
        bounds.maxX += padding;
        width = 24.f;
    }
    if (height < 24.f) {
        auto padding = (24.f - height) * .5f;
        bounds.minY -= padding;
        bounds.maxY += padding;
        height = 24.f;
    }

    // Limit density on extremely long selections to keep the editor responsive.
    auto spacing = std::clamp(54.f - preset.ornamentDensity * 25.f, 28.f, 52.f);
    auto lineScale = .68f + preset.glowStrength * .24f;
    auto motifScale = .58f + preset.ornamentDensity * .24f;

    int colorChannel = editor->getNextColorChannel();
    if (colorChannel <= 0) colorChannel = 1;

    std::string objects;
    objects.reserve(8192);

    auto const primary = preset.palette[2];

    // A color trigger gives this generated decoration its own palette channel.
    // It is placed at the beginning of the selected section and uses no gameplay objects.
    objects += fmt::format(
        "1,{},2,{:.2f},3,{:.2f},23,{},7,{},8,{},9,{},10,0,17,1;",
        kColorTriggerObject,
        bounds.minX - 30.f,
        bounds.maxY + 54.f,
        colorChannel,
        static_cast<int>(primary.r),
        static_cast<int>(primary.g),
        static_cast<int>(primary.b)
    );

    int order = 0;

    // Top and bottom framing: closely spaced glow-line ornaments.
    for (float x = bounds.minX; x <= bounds.maxX; x += spacing) {
        appendObject(objects, kGlowLineObject, x, bounds.maxY + 24.f, 0.f, lineScale,
                     colorChannel, 1, order++);
        appendObject(objects, kGlowLineObject, x, bounds.minY - 24.f, 0.f, lineScale,
                     colorChannel, -1, order++);

        auto motif = motifForStyle(preset.id, order);
        auto offset = (order % 2 == 0) ? 0.f : 5.f;
        appendObject(objects, motif, x, bounds.maxY + 39.f + offset, 0.f, motifScale,
                     colorChannel, 1, order++);
        appendObject(objects, motif, x, bounds.minY - 39.f - offset, 0.f, motifScale,
                     colorChannel, -1, order++);
    }

    // Side framing adds depth around narrow as well as wide selections.
    for (float y = bounds.minY; y <= bounds.maxY; y += spacing) {
        appendObject(objects, kGlowLineObject, bounds.minX - 24.f, y, 90.f, lineScale,
                     colorChannel, -1, order++);
        appendObject(objects, kGlowLineObject, bounds.maxX + 24.f, y, 90.f, lineScale,
                     colorChannel, 1, order++);

        if (preset.ornamentDensity > .72f) {
            auto motif = motifForStyle(preset.id, order + 1);
            appendObject(objects, motif, bounds.minX - 39.f, y, 0.f, motifScale,
                         colorChannel, 1, order++);
            appendObject(objects, motif, bounds.maxX + 39.f, y, 0.f, motifScale,
                         colorChannel, 1, order++);
        }
    }

    // Corner accents create a clear frame and make the style readable at a glance.
    for (int corner = 0; corner < 4; ++corner) {
        auto x = (corner % 2 == 0) ? bounds.minX - 24.f : bounds.maxX + 24.f;
        auto y = (corner < 2) ? bounds.minY - 24.f : bounds.maxY + 24.f;
        appendObject(objects, motifForStyle(preset.id, corner + 7), x, y, corner * 90.f,
                     motifScale * 1.25f, colorChannel, 1, order++);
    }

    auto created = editor->createObjectsFromString(std::string(objects), true, true);
    if (!created || created->count() == 0) {
        result.message = "Geometry Dash couldn't create the decoration objects.";
        return result;
    }

    // Keep the complete decoration in one undo step.
    editor->addToUndoList(
        UndoObject::createWithArray(created, UndoCommand::Paste),
        false
    );

    editorUI->deselectAll();
    editorUI->selectObjects(created, true);
    editorUI->updateButtons();

    result.objectCount = created->count();
    result.success = true;
    result.message = fmt::format(
        "Added {} decoration objects using the {} style.",
        result.objectCount - 1,
        preset.displayName
    );
    return result;
}

} // namespace autogpt
