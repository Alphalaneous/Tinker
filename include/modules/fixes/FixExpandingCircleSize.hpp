#pragma once

#include "module/Module.hpp"
#include <Geode/modify/EnhancedGameObject.hpp>

class $module(FixExpandingCircleSize) {
    bool onToggled(bool state);
};

class $modify(FECSEnhancedGameObject, EnhancedGameObject) {
    $registerHooks(FixExpandingCircleSize)

    void updateSyncedAnimation(float totalTime, int frameIndex);
};