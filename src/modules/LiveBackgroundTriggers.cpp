#ifndef GEODE_IS_IOS

#include "modules/LiveBackgroundTriggers.hpp"
#include "utils/Constants.hpp"

using namespace geode::prelude;

// Original mod by StarryDawn72

bool LiveBackgroundTriggers::onToggled(bool state) {
    if (!state) {
        m_lastBackgroundID = -1;
        m_lastGroundID = -1;
        m_lastMiddlegroundID = -1;

        auto editor = getEditorLayer();
        auto gameManager = GameManager::get();

        gameManager->m_loadedBgID = 0;
        gameManager->m_loadedGroundID = 0;
        gameManager->m_loadedMG = 0;

        editor->swapBackground(editor->m_levelSettings->m_backgroundIndex);
        editor->swapGround(editor->m_levelSettings->m_groundIndex);
        editor->swapMiddleground(editor->m_levelSettings->m_middleGroundIndex);

        if (editor->m_groundLayer) {
            editor->m_groundLayer->scaleGround(editor->m_objectLayer->getScale());
        }
        if (editor->m_groundLayer2) {
            editor->m_groundLayer2->scaleGround(editor->m_objectLayer->getScale());
        }
        if (editor->m_middleground) {
            editor->m_middleground->scaleGround(editor->m_objectLayer->getScale());
        }
    }
    return true;
}

bool LBTLevelEditorLayer::activateTriggerEffect(EffectGameObject* object, float currentTime, float playTime, float boundTime, bool active) {
    auto ret = LevelEditorLayer::activateTriggerEffect(object, currentTime, playTime, boundTime, active);
    using namespace tinker::constants::objects;

    auto liveBG = LiveBackgroundTriggers::get();
    if (!liveBG || !object) return ret;

    if (object->m_isGroupDisabled) return true;
    if (m_hasHighDetail && object->m_isHighDetail) return true;
    if (object->m_isTouchTriggered && !object->hasBeenActivated()) return true;


    switch (object->m_objectID) {
        case ChangeBackgroundTrigger: {
            liveBG->m_lastBackgroundID = static_cast<ArtTriggerGameObject*>(object)->m_artIndex;
            break;
        }
        case ChangeGroundTrigger:{
            liveBG->m_lastGroundID = static_cast<ArtTriggerGameObject*>(object)->m_artIndex;
            break;
        }
        case ChangeMiddlegroundTrigger: {
            liveBG->m_lastMiddlegroundID = static_cast<ArtTriggerGameObject*>(object)->m_artIndex;
            break;
        }
        default: break;
    }

    return ret;
}

void LBTLevelEditorLayer::updateGameObjects() {
    auto liveBG = LiveBackgroundTriggers::get();
    if (!liveBG) {
        LevelEditorLayer::updateGameObjects();
        return;
    }

    liveBG->m_lastBackgroundID = m_levelSettings->m_backgroundIndex;
    liveBG->m_lastGroundID = std::max(m_levelSettings->m_groundIndex, 1);
    liveBG->m_lastMiddlegroundID = m_levelSettings->m_middleGroundIndex;

    LevelEditorLayer::updateGameObjects();

    if (m_playbackMode != PlaybackMode::Not) return;

    // I reset GameManager's loaded members since there's desync sometimes, and it'll skip loading if so
    auto gameManager = GameManager::get();

    if (liveBG->m_lastBackgroundID != m_gameState.m_background) {
        gameManager->m_loadedBgID = 0;
        swapBackground(liveBG->m_lastBackgroundID);
    }

    if (liveBG->m_lastGroundID != m_gameState.m_ground) {
        gameManager->m_loadedGroundID = 0;
        swapGround(liveBG->m_lastGroundID);
    }

    if (liveBG->m_lastMiddlegroundID != m_gameState.m_middleground) {
        gameManager->m_loadedMG = 0;
        swapMiddleground(liveBG->m_lastMiddlegroundID);
    }

    if (m_groundLayer) {
        m_groundLayer->scaleGround(m_objectLayer->getScale());
    }
    if (m_groundLayer2) {
        m_groundLayer2->scaleGround(m_objectLayer->getScale());
    }
    if (m_middleground) {
        m_middleground->scaleGround(m_objectLayer->getScale());
    }
}

void LBTLevelEditorLayer::addSpecial(GameObject* object) {
    LevelEditorLayer::addSpecial(object);
    using namespace tinker::constants::objects;

    if (object && (object->m_objectID == ChangeBackgroundTrigger || object->m_objectID == ChangeGroundTrigger || object->m_objectID == ChangeMiddlegroundTrigger)) {        
        object->m_isSpawnOrderTrigger = true;
        m_spawnOrderObjects->addObject(object);
        m_spawnOrderObjectsChanged = true;
    }
}

void LBTLevelEditorLayer::removeSpecial(GameObject* object) {
    using namespace tinker::constants::objects;

    if (object && (object->m_objectID == ChangeBackgroundTrigger || object->m_objectID == ChangeGroundTrigger || object->m_objectID == ChangeMiddlegroundTrigger)) {        
        m_spawnOrderObjects->removeObject(object);
        m_spawnOrderObjectsChanged = true;
    }

    LevelEditorLayer::removeSpecial(object);
}

#endif