#include "StylePickerPopup.hpp"

#include "DecorationGenerator.hpp"

#include <array>

using namespace geode::prelude;

AutoGPTStylePopup* AutoGPTStylePopup::create(EditorUI* editorUI) {
    auto ret = new AutoGPTStylePopup();
    if (ret && ret->init(editorUI)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool AutoGPTStylePopup::init(EditorUI* editorUI) {
    if (!Popup::init(320.f, 210.f)) return false;
    if (!editorUI) return false;

    m_editorUI = editorUI;
    auto presets = autogpt::getStylePresets();
    if (presets.empty()) return false;

    auto savedIndex = Mod::get()->getSavedValue<int64_t>("selected-style", 0);
    if (savedIndex >= 0 && static_cast<std::size_t>(savedIndex) < presets.size()) {
        m_styleIndex = static_cast<std::size_t>(savedIndex);
    }

    auto title = CCLabelBMFont::create("AUTO GPT", "bigFont.fnt");
    title->setScale(.78f);
    title->setPosition({160.f, 178.f});
    m_mainLayer->addChild(title);

    auto subtitle = CCLabelBMFont::create("SELECT A DECORATION STYLE", "chatFont.fnt");
    subtitle->setScale(.52f);
    subtitle->setOpacity(190);
    subtitle->setPosition({160.f, 151.f});
    m_mainLayer->addChild(subtitle);

    m_styleName = CCLabelBMFont::create("", "bigFont.fnt");
    m_styleName->setScale(.82f);
    m_styleName->setPosition({160.f, 112.f});
    m_mainLayer->addChild(m_styleName);

    m_styleCounter = CCLabelBMFont::create("", "chatFont.fnt");
    m_styleCounter->setScale(.55f);
    m_styleCounter->setPosition({160.f, 91.f});
    m_mainLayer->addChild(m_styleCounter);

    m_swatch = CCLayerColor::create({255, 255, 255, 255}, 104.f, 7.f);
    m_swatch->setPosition({108.f, 72.f});
    m_mainLayer->addChild(m_swatch);

    m_description = CCLabelBMFont::create(
        "Decorates the selected objects with a generated frame and details.",
        "chatFont.fnt"
    );
    m_description->setScale(.43f);
    m_description->setPosition({160.f, 54.f});
    m_description->setWidth(276.f);
    m_description->setOpacity(210);
    m_mainLayer->addChild(m_description);

    auto previousLabel = CCLabelBMFont::create("<", "bigFont.fnt");
    previousLabel->setScale(.95f);
    auto previous = CCMenuItemSpriteExtra::create(
        previousLabel, this, menu_selector(AutoGPTStylePopup::onPrevious)
    );
    previous->setPosition({82.f, 110.f});
    m_buttonMenu->addChild(previous);

    auto nextLabel = CCLabelBMFont::create(">", "bigFont.fnt");
    nextLabel->setScale(.95f);
    auto next = CCMenuItemSpriteExtra::create(
        nextLabel, this, menu_selector(AutoGPTStylePopup::onNext)
    );
    next->setPosition({238.f, 110.f});
    m_buttonMenu->addChild(next);

    auto decorateLabel = CCLabelBMFont::create("AUTO DECORATE", "bigFont.fnt");
    decorateLabel->setScale(.72f);
    auto decorate = CCMenuItemSpriteExtra::create(
        decorateLabel, this, menu_selector(AutoGPTStylePopup::onDecorate)
    );
    decorate->setPosition({160.f, 22.f});
    m_buttonMenu->addChild(decorate);

    this->refreshStyle();
    return true;
}

void AutoGPTStylePopup::refreshStyle() {
    auto presets = autogpt::getStylePresets();
    if (presets.empty()) return;

    auto const& preset = presets[m_styleIndex];
    m_styleName->setString(preset.displayName.data());
    m_styleCounter->setString(
        fmt::format("{} / {}", m_styleIndex + 1, presets.size()).c_str()
    );

    auto const color = preset.palette[2];
    m_swatch->setColor({color.r, color.g, color.b});
    m_description->setString(
        fmt::format(
            "Density {:.0f}%   Glow {:.0f}%   Atmosphere {:.0f}%",
            preset.ornamentDensity * 100.f,
            preset.glowStrength * 100.f,
            preset.atmosphereStrength * 100.f
        ).c_str()
    );
}

void AutoGPTStylePopup::onPrevious(CCObject*) {
    auto presets = autogpt::getStylePresets();
    if (presets.empty()) return;

    m_styleIndex = (m_styleIndex + presets.size() - 1) % presets.size();
    Mod::get()->setSavedValue<int64_t>("selected-style", static_cast<int64_t>(m_styleIndex));
    this->refreshStyle();
}

void AutoGPTStylePopup::onNext(CCObject*) {
    auto presets = autogpt::getStylePresets();
    if (presets.empty()) return;

    m_styleIndex = (m_styleIndex + 1) % presets.size();
    Mod::get()->setSavedValue<int64_t>("selected-style", static_cast<int64_t>(m_styleIndex));
    this->refreshStyle();
}

void AutoGPTStylePopup::onDecorate(CCObject*) {
    auto presets = autogpt::getStylePresets();
    if (presets.empty() || m_styleIndex >= presets.size()) return;

    auto result = autogpt::decorateSelection(m_editorUI, presets[m_styleIndex]);
    if (!result.success) {
        FLAlertLayer::create("AUTO GPT", result.message, "OK")->show();
        return;
    }

    Notification::create(result.message, NotificationIcon::Success)->show();
    this->onClose(nullptr);
}
