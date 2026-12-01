#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include "StylePickerPopup.hpp"

using namespace geode::prelude;

class $modify(AutoGPTEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        constexpr float radius = 19.f;
        auto icon = CCNode::create();
        icon->setContentSize({radius * 2.f, radius * 2.f});

        auto drawing = CCDrawNode::create();
        drawing->drawCircle(
            {radius, radius},
            radius - 1.5f,
            {0.10f, 0.12f, 0.20f, 1.f},
            2.5f,
            {0.25f, 0.82f, 1.f, 1.f},
            48
        );
        icon->addChild(drawing);

        auto label = CCLabelBMFont::create("GPT", "bigFont.fnt");
        label->setScale(.43f);
        label->setPosition({radius, radius + .5f});
        icon->addChild(label);

        auto button = CCMenuItemSpriteExtra::create(
            icon, this, menu_selector(AutoGPTEditorUI::onOpenAutoGPT)
        );
        button->setID("auto-gpt-button"_spr);

        auto menu = CCMenu::create();
        menu->setID("auto-gpt-menu"_spr);
        menu->setContentSize({0.f, 0.f});
        menu->addChild(button);
        this->addChild(menu, 100);

        auto winSize = CCDirector::get()->getWinSize();
        CCPoint position = {95.f, winSize.height / 2.f + 75.f};
        if (auto playback = this->getChildByID("playback-menu")) {
            if (auto music = playback->getChildByID("music-playback-button")) {
                auto world = playback->convertToWorldSpace(music->getPosition());
                position = {
                    world.x + music->getScaledContentWidth() / 2.f + 31.f,
                    world.y
                };
            }
        }
        menu->setPosition(position);

        return true;
    }

    void onOpenAutoGPT(CCObject*) {
        if (auto popup = AutoGPTStylePopup::create(this)) {
            popup->show();
        }
    }
};

$on_mod(Loaded) {
    log::info("AUTO GPT editor tools loaded.");
}
