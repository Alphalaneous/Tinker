#include "modules/fixes/EditorTouchFix.hpp"

using namespace geode::prelude;

bool EditorTouchFix::onToggled(bool state) {
    return true;
}

bool ETFEditorUI::ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    auto ret = EditorUI::ccTouchBegan(touch, event);
    auto module = EditorTouchFix::get();

    module->m_touches.insert(touch);
    return ret;
}

void ETFEditorUI::ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    EditorUI::ccTouchMoved(touch, event);
    auto module = EditorTouchFix::get();

    module->m_touches.insert(touch);
}

void ETFEditorUI::onPlaytest(cocos2d::CCObject* sender) {
    auto module = EditorTouchFix::get();
    for (const auto& touch : module->m_touches) {
        ccTouchCancelled(touch, nullptr);
    }

    module->m_touches.clear();

    EditorUI::onPlaytest(sender);
}
