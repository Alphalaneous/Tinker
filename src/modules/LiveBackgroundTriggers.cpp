#include "modules/LiveBackgroundTriggers.hpp"
#include "utils/Constants.hpp"
#include <algorithm>

// Added by StarryDawn72

using namespace geode;
using namespace cocos2d;

void LiveBackgroundTriggers::onEditor() {

    using namespace tinker::constants::objects;

    for (auto* object : cocos::CCArrayExt<GameObject>(LevelEditorLayer::get()->m_objects)) {
        const int id = object->m_objectID;
        auto* trigger = cast::typeinfo_cast<ArtTriggerGameObject*>(object);

        if (!trigger || trigger->m_isSpawnTriggered || trigger->m_isTouchTriggered) continue;

        if (id == ChangeBackgroundTrigger)
            backgroundTriggers.push_back(trigger);

        else if (id == ChangeGroundTrigger)
            groundTriggers.push_back(trigger);

        else if (id == ChangeMiddlegroundTrigger)
            middlegroundTriggers.push_back(trigger);
    }

    sortTriggers();
}

void LiveBackgroundTriggers::sortTriggers() {

    std::stable_sort(backgroundTriggers.begin(), backgroundTriggers.end(), [](ArtTriggerGameObject* a, ArtTriggerGameObject* b) {
        return a->getPositionX() < b->getPositionX();
    });

    std::stable_sort(groundTriggers.begin(), groundTriggers.end(), [](ArtTriggerGameObject* a, ArtTriggerGameObject* b) {
        return a->getPositionX() < b->getPositionX();
    });

    std::stable_sort(middlegroundTriggers.begin(), middlegroundTriggers.end(), [](ArtTriggerGameObject* a, ArtTriggerGameObject* b) {
        return a->getPositionX() < b->getPositionX();
    });
}

ArtTriggerGameObject* LiveBackgroundTriggers::activeTriggerAtCamera(const std::vector<ArtTriggerGameObject*>& sorted) {

    auto* editor = LevelEditorLayer::get();
    CCLayer* objectLayer = editor->m_objectLayer;

    float x = editor->m_playbackActive
               ? editor->m_drawGridLayer->m_playbackX
               : ((CCDirector::get()->getWinSize().width / 2) - objectLayer->getPositionX()) / objectLayer->getScale();

    if (sorted.empty() || sorted[0]->getPositionX() > x) return nullptr;
    if (sorted.back()->getPositionX() <= x) return sorted.back();

    // binary search
    int start = 0, end = sorted.size() - 1;
    while (true) {
        int mid = (start + end) / 2;
        float tX = sorted[mid]->getPositionX();

        if (x < tX)
            end = mid;
        else
            start = mid;

        if (start == end - 1) return sorted[start];
    }
}

void LiveBackgroundTriggers::updateArtTriggers(ArtType type, const std::vector<ArtTriggerGameObject*>& sorted) {
    auto* trigger = activeTriggerAtCamera(sorted);
    auto* editor  = LevelEditorLayer::get();

    using namespace tinker::constants;

    const auto getArtIndex = [](ArtTriggerGameObject* trigger, int defaultIndex, int min, int max) {
        return std::clamp(trigger ? trigger->m_artIndex : defaultIndex, min, max);
    };

    switch (type) { using enum ArtType;
        case Background: {
            int id = getArtIndex(trigger, editor->m_levelSettings->m_backgroundIndex, 1, NumOfBackgrounds);
            if (id != lastBackgroundID) editor->swapBackground(id);
            break;
        }
        case Ground: {
            int id = getArtIndex(trigger, editor->m_levelSettings->m_groundIndex, 1, NumOfGrounds);
            if (id != lastGroundID) editor->swapGround(id);
            editor->m_groundLayer->scaleGround(editor->m_objectLayer->getScale());
            break;
        }
        case Middleground: {
            int id = getArtIndex(trigger, editor->m_levelSettings->m_middleGroundIndex, 0, NumOfMiddlegrounds);
            if (id != lastMiddlegroundID) {
                editor->swapMiddleground(id);

                if (id > 0 && !editor->m_middleground) {
                    editor->createMiddleground(id);
                }

            }
            break;
        }
    }
}

void LiveBackgroundTriggers::addToTriggers(ArtTriggerGameObject* trigger) {

    std::vector<ArtTriggerGameObject*>* arr = nullptr;

    switch (trigger->m_objectID) { using namespace tinker::constants::objects;

        case ChangeBackgroundTrigger:   arr = &backgroundTriggers; break;
        case ChangeGroundTrigger:       arr = &groundTriggers; break;
        case ChangeMiddlegroundTrigger: arr = &middlegroundTriggers; break;
        
        default: return;
    }

    if (!arr || std::find(arr->begin(), arr->end(), trigger) != arr->end()) return;

    if (trigger->m_isSpawnTriggered || trigger->m_isTouchTriggered) return;

    arr->push_back(trigger);
    sortTriggers();
}

void LiveBackgroundTriggers::removeFromTriggers(ArtTriggerGameObject* trigger) {
    switch (trigger->m_objectID) { using namespace tinker::constants::objects;

        case ChangeBackgroundTrigger:   std::erase(backgroundTriggers, trigger); break;
        case ChangeGroundTrigger:       std::erase(groundTriggers, trigger); break;
        case ChangeMiddlegroundTrigger: std::erase(middlegroundTriggers, trigger); break;
        
        default: return;
    }

    sortTriggers();
}

void LiveBackgroundTriggers::tryAddTrigger(GameObject *object) {
    if (auto trigger = cast::typeinfo_cast<ArtTriggerGameObject*>(object)) {
        addToTriggers(trigger);
    }
}

void LiveBackgroundTriggers::tryRemoveTrigger(GameObject *object) {
    if (auto trigger = cast::typeinfo_cast<ArtTriggerGameObject*>(object)) {
        removeFromTriggers(trigger);
    }
}

// avoid calling updateEditorMode because it does an unnecessary loop through every visible object
void LiveBackgroundTriggers::updateNonPreviewColors() {

    auto* editor = LevelEditorLayer::get();
    if (!editor) return;

    using namespace tinker::constants::colors;

    editor->m_background->setColor(DefaultBackground);

    for (int i = 0; i < 2; i++) {
        auto ground = i == 0 ? editor->m_groundLayer : editor->m_groundLayer2;
        ground->updateGround01Color(DefaultGround);
        ground->updateGround02Color(DefaultGround);
        ground->m_lineSprite->setColor(DefaultGroundLine);
        ground->m_lineSprite->setOpacity(255);
        ground->updateLineBlend(false);
    }

    if (editor->m_middleground) {
        editor->m_middleground->updateGroundColor(DefaultMiddleground1, true);
        editor->m_middleground->updateGroundColor(DefaultMiddleground2, false);
    }
}

void LBTLevelEditorLayer::updateGameObjects() {
    LevelEditorLayer::updateGameObjects();

    if (m_playbackMode != PlaybackMode::Not)
        return;

    auto* mod = LiveBackgroundTriggers::get();

    mod->updateArtTriggers(ArtType::Background,   mod->backgroundTriggers);
    mod->updateArtTriggers(ArtType::Ground,       mod->groundTriggers);
    mod->updateArtTriggers(ArtType::Middleground, mod->middlegroundTriggers);

    if (!m_previewMode) {
        mod->updateNonPreviewColors();
    }

    mod->lastBackgroundID   = m_gameState.m_background;
    mod->lastGroundID       = m_gameState.m_ground;
    mod->lastMiddlegroundID = m_gameState.m_middleground;
}

void LBTGJBaseGameLayer::removeObjectFromSection(GameObject* object) {
    GJBaseGameLayer::removeObjectFromSection(object);

    if (m_isEditor)
        LiveBackgroundTriggers::get()->tryRemoveTrigger(object);
}

void LBTGJBaseGameLayer::addToSection(GameObject* object) {
    GJBaseGameLayer::addToSection(object);

    if (m_isEditor)
        LiveBackgroundTriggers::get()->tryAddTrigger(object);
}

void LBTEditorUI::onPlaytest(CCObject* sender) {
    EditorUI::onPlaytest(sender);
    LiveBackgroundTriggers::get()->updateNonPreviewColors();
}

void LBTEditorUI::onStopPlaytest(CCObject* sender) {
    EditorUI::onStopPlaytest(sender);
    LiveBackgroundTriggers::get()->updateNonPreviewColors();
}

// add/remove when "spawn triggered" or "touch triggered" are enabled
void LBTSetupTriggerPopup::updateMultiTriggerBtn() {
    SetupTriggerPopup::updateMultiTriggerBtn();

    if (auto* popup = cast::typeinfo_cast<SetupArtSwitchPopup*>(this)) {

        const auto addOrRemove = [this](EffectGameObject* trigger) {

            if (!trigger) return;
            
            if (m_spawnTriggered || m_touchTriggered)
                LiveBackgroundTriggers::get()->tryRemoveTrigger(trigger);
            else
                LiveBackgroundTriggers::get()->tryAddTrigger(trigger);

        };

        addOrRemove(popup->m_gameObject);

        for (auto* object : cocos::CCArrayExt<EffectGameObject>(popup->m_gameObjects)) {
            addOrRemove(object);
        }
    }
}