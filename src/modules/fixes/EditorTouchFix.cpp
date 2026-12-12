#include "modules/fixes/EditorTouchFix.hpp"

using namespace geode::prelude;

bool EditorTouchFix::onToggled(bool state) {
    return true;
}

bool ETFEditorUI::ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    auto ret = EditorUI::ccTouchBegan(touch, event);
    m_fields->m_touches.insert(touch);
    return ret;
}

void ETFEditorUI::ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    EditorUI::ccTouchMoved(touch, event);
    m_fields->m_touches.insert(touch);
}

void ETFEditorUI::onPlaytest(cocos2d::CCObject* sender) {
    auto fields = m_fields.self();
    for (const auto& touch : fields->m_touches) {
        ccTouchCancelled(touch, nullptr);
    }

    m_touchID = -1;
    m_unk2fc = -1;
    m_unk31c = false;
    m_snapObjectExists = false;
    m_swipeActive = false;
    m_swipeSelected = false;

    fields->m_touches.clear();

    EditorUI::onPlaytest(sender);
}
