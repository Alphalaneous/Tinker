#include "modules/fixes/NoTouchSpeedFix.hpp"

using namespace geode::prelude;

bool NoTouchSpeedFix::onToggled(bool state) {
    return true;
}

cocos2d::CCPoint NTSFLevelTools::posForTimeInternal(float time, cocos2d::CCArray* objects, int speed, bool platformer, bool ignoreMinorAxis, bool ignoreWarp, int& rotateChannel, int unused) {
    auto copy = objects->shallowCopy();
    for (auto obj : objects->asExt<GameObject>()) {
        if (obj->m_isNoTouch) {
            copy->removeObject(obj);
        }
    }

    return LevelTools::posForTimeInternal(time, copy, speed, platformer, ignoreMinorAxis, ignoreWarp, rotateChannel, unused);
}

float NTSFLevelTools::timeForPos(cocos2d::CCPoint position, cocos2d::CCArray* objects, int speed, int order, int channel, bool songTriggers, bool platformer, bool ignoreWarp, bool ignoreRotate, int id) {
    auto copy = objects->shallowCopy();
    for (auto obj : objects->asExt<GameObject>()) {
        if (obj->m_isNoTouch) {
            copy->removeObject(obj);
        }
    }

    return LevelTools::timeForPos(position, copy, speed, order, channel, songTriggers, platformer, ignoreWarp, ignoreRotate, id);
}

void NTSFSetupObjectOptionsPopup::onDisableObject(CCObject* sender) {
    SetupObjectOptionsPopup::onDisableObject(sender);

    auto editor = LevelEditorLayer::get();
    editor->m_drawGridLayer->m_updateSpeedObjects = true;
}