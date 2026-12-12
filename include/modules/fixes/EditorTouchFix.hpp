#pragma once

#include "module/Module.hpp"
#include <Geode/modify/EditorUI.hpp>

class $module(EditorTouchFix) {
    bool onToggled(bool state);
};

class $modify(ETFEditorUI, EditorUI) {
    $registerHooks(EditorTouchFix)

    struct Fields {
        std::set<geode::Ref<cocos2d::CCTouch>> m_touches{};
    };

    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
    void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
    void onPlaytest(cocos2d::CCObject* sender);
};