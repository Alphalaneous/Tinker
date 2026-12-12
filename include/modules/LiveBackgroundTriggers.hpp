#pragma once

#include "module/Module.hpp"
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/SetupTriggerPopup.hpp>
#include <vector>

enum class ArtType {
    Background, Ground, Middleground
};

class $module(LiveBackgroundTriggers) {
public:
    std::vector<ArtTriggerGameObject*> backgroundTriggers = {};
    std::vector<ArtTriggerGameObject*> groundTriggers = {};
    std::vector<ArtTriggerGameObject*> middlegroundTriggers = {};

    int lastBackgroundID = -1;
    int lastGroundID = -1;
    int lastMiddlegroundID = -1;

    void onEditor();
    void sortTriggers();
    void updateArtTriggers(ArtType type, const std::vector<ArtTriggerGameObject*>& sorted);

    void addToTriggers(ArtTriggerGameObject* trigger);
    void removeFromTriggers(ArtTriggerGameObject* trigger);

    void tryAddTrigger(GameObject* object);
    void tryRemoveTrigger(GameObject* object);

    void updateNonPreviewColors();
    
    ArtTriggerGameObject* activeTriggerAtCamera(const std::vector<ArtTriggerGameObject*>& sorted);
};

class $modify(LBTLevelEditorLayer, LevelEditorLayer) {
    $registerHooks(LiveBackgroundTriggers)

    void updateGameObjects(); // vanilla GD's trigger preview function
};

class $modify(LBTGJBaseGameLayer, GJBaseGameLayer) {
    $registerHooks(LiveBackgroundTriggers)

    void removeObjectFromSection(GameObject* object);
    void addToSection(GameObject* object);

};

class $modify(LBTEditorUI, EditorUI) {
    $registerHooks(LiveBackgroundTriggers)

    void onPlaytest(CCObject* sender);
    void onStopPlaytest(CCObject* sender);
};

class $modify(LBTSetupTriggerPopup, SetupTriggerPopup) {
    $registerHooks(LiveBackgroundTriggers)

    void updateMultiTriggerBtn();
};