#pragma once

#include "module/Module.hpp"
#include <Geode/modify/EditorUI.hpp>

class $module(EditorTouchFix) {
    bool onToggled(bool state);

    std::set<geode::Ref<cocos2d::CCTouch>> m_touches{};
};

class $modify(ETFEditorUI, EditorUI) {
    $registerHooks(EditorTouchFix)

    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
    void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
    void onPlaytest(cocos2d::CCObject* sender);
};