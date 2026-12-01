#include "DecorationGenerator.hpp"

#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/UndoObject.hpp>

#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>

using namespace geode::prelude;

namespace autogpt {
namespace {

// Verified Geometry Dash 2.2 decorative IDs:
// 1753 Triangle Swirl, 1754 Thin Line, 1755 Thin Line Glow,
// 1764 Tiny Circle, 1765 Tiny Cross, 1766 Tiny Triangle,
// 1767 Tiny Rectangle, 1768 Tiny Arrow.
constexpr int kColorTrigger = 899;
constexpr int kTriangleSwirl = 1753;
constexpr int kThinLine = 1754;
constexpr int kGlowLine = 1755;
constexpr int kTinyCircle = 1764;
constexpr int kTinyCross = 1765;
constexpr int kTinyTriangle = 1766;
constexpr int kTinyRectangle = 1767;
constexpr int kTinyArrow = 1768;

constexpr int kMaxEdgeSamples = 96;
constexpr int kMaxSideSamples = 64;
constexpr int kMaxGeneratedObjects = 1200;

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
    int mainChannel,
    int detailChannel,
    int zLayer,
    int zOrder
) {
    output += fmt::format(
        "1,{},2,{:.2f},3,{:.2f},6,{:.1f},21,{},22,{},24,{},25,{},32,{:.2f};",
        objectID, x, y, rotation, mainChannel, detailChannel, zLayer, zOrder, scale
    );
}

void appendColorTrigger(
    std::string& output,
    int channel,
    RGBColor color,
    float x,
    float y
) {
    output += fmt::format(
        "1,{},2,{:.2f},3,{:.2f},23,{},7,{},8,{},9,{},10,0,17,1;",
        kColorTrigger,
        x,
        y,
        channel,
        static_cast<int>(color.r),
        static_cast<int>(color.g),
        static_cast<int>(color.b)
    );
}

int motifForStyle(std::string_view style, int step) {
    if (style == "hell") {
        constexpr int motifs[] = {kTinyTriangle, kTinyCross, kTriangleSwirl, kTinyCircle};
        return motifs[step % 4];
    }
    if (style == "nightmare") {
        constexpr int motifs[] = {kTinyCross, kTinyCircle, kTinyArrow, kTriangleSwirl};
        return motifs[step % 4];
    }
    if (style == "unknown") {
        constexpr int motifs[] = {kTinyArrow, kTinyRectangle, kTinyCircle, kTinyTriangle};
        return motifs[step % 4];
    }
    if (style == "creepypasta") {
        constexpr int motifs[] = {kTinyCross, kTriangleSwirl, kTinyTriangle, kTinyCross};
        return motifs[step % 4];
    }
    if (style == "mysterious") {
        constexpr int motifs[] = {kTinyCircle, kTinyArrow, kTinyTriangle, kTriangleSwirl};
        return motifs[step % 4];
    }
    if (style == "void") {
        constexpr int motifs[] = {kTinyCircle, kTinyCircle, kTinyCross, kTinyArrow};
        return motifs[step % 4];
    }

    // Society uses a deliberate, architectural rhythm.
    constexpr int motifs[] = {kTinyRectangle, kTinyCircle, kTinyRectangle, kTinyCross};
    return motifs[step % 4];
}

int secondaryMotifForStyle(std::string_view style, int step) {
    if (style == "hell") return step % 2 == 0 ? kTriangleSwirl : kTinyTriangle;
    if (style == "nightmare") return step % 2 == 0 ? kTinyCross : kTinyArrow;
    if (style == "unknown") return step % 2 == 0 ? kTinyArrow : kTinyRectangle;
    if (style == "creepypasta") return step % 2 == 0 ? kTinyCross : kTinyCircle;
    if (style == "mysterious") return step % 2 == 0 ? kTinyCircle : kTinyArrow;
    if (style == "void") return step % 3 == 0 ? kTinyCircle : kTinyCross;
    return step % 2 == 0 ? kTinyRectangle : kTinyCircle;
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
        result.message = "Select the objects you want AUTO GPT to decorate first.";
        return result;
    }

    float width = bounds.maxX - bounds.minX;
    float height = bounds.maxY - bounds.minY;

    // Very small selections still receive a useful frame.
    if (width < 36.f) {
        const float padding = (36.f - width) * .5f;
        bounds.minX -= padding;
        bounds.maxX += padding;
        width = 36.f;
    }
    if (height < 36.f) {
        const float padding = (36.f - height) * .5f;
        bounds.minY -= padding;
        bounds.maxY += padding;
        height = 36.f;
    }

    // Density controls spacing. Hard caps prevent giant selections creating
    // thousands of expensive objects on mobile devices.
    const float baseSpacing = std::clamp(
        58.f - preset.ornamentDensity * 30.f,
        28.f,
        52.f
    );
    const float stepX = std::max(baseSpacing, width / static_cast<float>(kMaxEdgeSamples));
    const float stepY = std::max(baseSpacing, height / static_cast<float>(kMaxSideSamples));
    const float lineScale = .72f + preset.glowStrength * .30f;
    const float motifScale = .54f + preset.ornamentDensity * .28f;
    const float ambienceScale = .30f + preset.atmosphereStrength * .20f;
    const float foregroundScale = .36f + preset.foregroundDensity * .24f;

    // Reserve independent channels so the frame, details and highlights can
    // all use the selected preset palette without touching existing channels.
    const int primaryChannel = editor->getNextColorChannel();
    const int detailChannel = editor->getNextColorChannel();
    const int accentChannel = editor->getNextColorChannel();
    if (primaryChannel <= 0 || primaryChannel > 999 ||
        detailChannel <= 0 || detailChannel > 999 ||
        accentChannel <= 0 || accentChannel > 999) {
        result.message = "AUTO GPT couldn't find three free colour channels in this level.";
        return result;
    }

    std::string objects;
    objects.reserve(64000);

    const float triggerX = std::max(0.f, bounds.minX - 36.f);
    const float triggerY = bounds.maxY + 80.f;

    appendColorTrigger(objects, primaryChannel, preset.palette[2], triggerX, triggerY);
    appendColorTrigger(objects, detailChannel, preset.palette[3], triggerX, triggerY + 6.f);
    appendColorTrigger(objects, accentChannel, preset.palette[4], triggerX, triggerY + 12.f);

    int order = 0;
    int decorationCount = 0;

    auto add = [&](int id, float x, float y, float rotation, float scale,
                   int mainColor, int detailColor, int layer) {
        if (decorationCount >= kMaxGeneratedObjects - 3) return false;
        appendObject(
            objects, id, x, y, rotation, scale,
            mainColor, detailColor, layer, order++
        );
        ++decorationCount;
        return true;
    };

    // Primary frame: glowing rails backed by thin structural lines.
    for (float x = bounds.minX; x <= bounds.maxX; x += stepX) {
        if (!add(kGlowLine, x, bounds.maxY + 23.f, 0.f, lineScale,
                 primaryChannel, detailChannel, 1)) break;
        add(kThinLine, x, bounds.maxY + 30.f, 0.f, .62f, detailChannel, 0, 1);
        add(kGlowLine, x, bounds.minY - 23.f, 0.f, lineScale,
            primaryChannel, detailChannel, -1);
        add(kThinLine, x, bounds.minY - 30.f, 0.f, .62f, detailChannel, 0, -1);

        if (order % 2 == 0) {
            const int motif = motifForStyle(preset.id, order);
            add(motif, x, bounds.maxY + 43.f, 0.f, motifScale,
                accentChannel, detailChannel, 1);
            add(motif, x, bounds.minY - 43.f, 180.f, motifScale,
                accentChannel, detailChannel, -1);
        }
    }

    // Side rails close the frame. The secondary lines make it read as a
    // designed structure rather than a single row of repeated glow pieces.
    for (float y = bounds.minY; y <= bounds.maxY; y += stepY) {
        if (!add(kGlowLine, bounds.minX - 23.f, y, 90.f, lineScale,
                 primaryChannel, detailChannel, -1)) break;
        add(kThinLine, bounds.minX - 30.f, y, 90.f, .62f,
            detailChannel, 0, -1);
        add(kGlowLine, bounds.maxX + 23.f, y, 90.f, lineScale,
            primaryChannel, detailChannel, 1);
        add(kThinLine, bounds.maxX + 30.f, y, 90.f, .62f,
            detailChannel, 0, 1);

        if (preset.ornamentDensity > .70f && order % 2 == 0) {
            const int motif = secondaryMotifForStyle(preset.id, order);
            add(motif, bounds.minX - 43.f, y, 0.f, motifScale,
                accentChannel, detailChannel, 1);
            add(motif, bounds.maxX + 43.f, y, 180.f, motifScale,
                accentChannel, detailChannel, 1);
        }
    }

    // Corner crests provide a recognisable visual signature per style.
    for (int corner = 0; corner < 4; ++corner) {
        const float x = (corner % 2 == 0) ? bounds.minX - 26.f : bounds.maxX + 26.f;
        const float y = (corner < 2) ? bounds.minY - 26.f : bounds.maxY + 26.f;
        const float rotation = static_cast<float>(corner) * 90.f;

        add(kTriangleSwirl, x, y, rotation, motifScale * 1.35f,
            accentChannel, detailChannel, 1);
        add(motifForStyle(preset.id, corner + 7), x + (corner % 2 ? -15.f : 15.f),
            y + (corner < 2 ? 15.f : -15.f), rotation + 45.f,
            foregroundScale, detailChannel, accentChannel, 1);
        add(kTinyCircle, x, y, rotation, ambienceScale,
            primaryChannel, 0, -1);
    }

    // Ambient dots sit behind the frame to create depth without covering the
    // selected structure or introducing any gameplay collision objects.
    const float ambienceStep = std::max(stepX * .55f, 20.f);
    const float ambienceOffset = 54.f + preset.atmosphereStrength * 22.f;
    for (float x = bounds.minX; x <= bounds.maxX; x += ambienceStep) {
        if (!add(kTinyCircle, x, bounds.maxY + ambienceOffset, 0.f,
                 ambienceScale, detailChannel, 0, -1)) break;
        add(kTinyCircle, x, bounds.minY - ambienceOffset, 0.f,
            ambienceScale, detailChannel, 0, -1);

        if (preset.foregroundDensity > .72f && order % 3 == 0) {
            const int accent = secondaryMotifForStyle(preset.id, order);
            add(accent, x, bounds.maxY + ambienceOffset + 15.f, 0.f,
                foregroundScale, accentChannel, detailChannel, 1);
            add(accent, x, bounds.minY - ambienceOffset - 15.f, 180.f,
                foregroundScale, accentChannel, detailChannel, 1);
        }
    }

    // Society gets an extra ordered panel rhythm; horror styles get denser
    // asymmetric accents through their motif maps above.
    if (preset.id == "society") {
        for (float x = bounds.minX + stepX * .5f; x < bounds.maxX; x += stepX * 2.f) {
            if (!add(kTinyRectangle, x, bounds.maxY + 57.f, 0.f, .82f,
                     accentChannel, detailChannel, 1)) break;
            add(kTinyRectangle, x, bounds.minY - 57.f, 0.f, .82f,
                accentChannel, detailChannel, 1);
            add(kThinLine, x - 8.f, bounds.maxY + 57.f, 90.f, .42f,
                detailChannel, 0, 1);
            add(kThinLine, x + 8.f, bounds.minY - 57.f, 90.f, .42f,
                detailChannel, 0, 1);
        }
    }

    auto created = editor->createObjectsFromString(std::string(objects), true, true);
    if (!created || created->count() <= 3) {
        result.message = "Geometry Dash couldn't create the decoration objects.";
        return result;
    }

    // A single undo item covers all colour triggers and decorative pieces.
    editor->addToUndoList(
        UndoObject::createWithArray(created, UndoCommand::Paste),
        false
    );

    editorUI->deselectAll();
    editorUI->selectObjects(created, true);
    editorUI->updateButtons();

    result.objectCount = created->count() - 3;
    result.success = true;
    result.message = fmt::format(
        "AUTO GPT placed {} {} decoration pieces.",
        result.objectCount,
        preset.displayName
    );
    return result;
}

} // namespace autogpt
