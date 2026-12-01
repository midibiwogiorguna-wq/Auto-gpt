#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/EditorUI.hpp>
#include "StylePresets.hpp"

class AutoGPTStylePopup : public geode::Popup {
protected:
    EditorUI* m_editorUI = nullptr;
    std::size_t m_styleIndex = 0;
    cocos2d::CCLabelBMFont* m_styleName = nullptr;
    cocos2d::CCLabelBMFont* m_styleCounter = nullptr;
    cocos2d::CCLabelBMFont* m_description = nullptr;
    cocos2d::CCLayerColor* m_swatch = nullptr;

    bool init(EditorUI* editorUI);
    void refreshStyle();

    void onPrevious(cocos2d::CCObject*);
    void onNext(cocos2d::CCObject*);
    void onDecorate(cocos2d::CCObject*);

public:
    static AutoGPTStylePopup* create(EditorUI* editorUI);
};
