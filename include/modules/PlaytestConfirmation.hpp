#pragma once

#include "module/Module.hpp"
#include <Geode/modify/EditorUI.hpp>

class $module(PlaytestConfirmation) {
    bool onToggled(bool state);

    bool m_doPlaytest = false;
};

class $modify(PCEditorUI, EditorUI) {
    $registerHooks(PlaytestConfirmation)

    void onPlaytest(cocos2d::CCObject* sender);
};