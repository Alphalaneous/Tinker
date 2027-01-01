#pragma once

#ifndef GEODE_IS_IOS

#include "module/Module.hpp"
#include <Geode/modify/LevelEditorLayer.hpp>

class $module(LiveBackgroundTriggers) {
    int m_lastBackgroundID = -1;
    int m_lastGroundID = -1;
    int m_lastMiddlegroundID = -1;

    bool onToggled(bool state);
};

class $modify(LBTLevelEditorLayer, LevelEditorLayer) {
    $registerHooks(LiveBackgroundTriggers)

    bool activateTriggerEffect(EffectGameObject* object, float currentTime, float playTime, float boundTime, bool active);
    void updateGameObjects();

    void addSpecial(GameObject* object);
    void removeSpecial(GameObject* object);
};

#endif