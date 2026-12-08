#pragma once

#include "module/Module.hpp"
#include <Geode/modify/LevelTools.hpp>
#include <Geode/modify/SetupObjectOptionsPopup.hpp>

class $module(NoTouchSpeedFix) {
    bool onToggled(bool state);
};

class $modify(NTSFLevelTools, LevelTools) {
    $registerHooks(NoTouchSpeedFix)

    static cocos2d::CCPoint posForTimeInternal(float time, cocos2d::CCArray* objects, int speed, bool platformer, bool ignoreMinorAxis, bool ignoreWarp, int& rotateChannel, int unused);
    static float timeForPos(cocos2d::CCPoint position, cocos2d::CCArray* objects, int speed, int order, int channel, bool songTriggers, bool platformer, bool ignoreWarp, bool ignoreRotate, int id);
};

class $modify(NTSFSetupObjectOptionsPopup, SetupObjectOptionsPopup) {
    $registerHooks(NoTouchSpeedFix)

    void onDisableObject(CCObject* sender);
};