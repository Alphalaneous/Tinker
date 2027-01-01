#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/SetGroupIDLayer.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/CCTouchDispatcher.hpp>
#include <Geode/modify/CCTextInputNode.hpp>
#include <Geode/modify/ButtonSprite.hpp>
#include <memory>
#include "module/ModuleBase.hpp"
#include "utils/Mod.hpp"
#include "utils/Singleton.hpp"

class EditorFields {
public:
    EditorFields();
    ~EditorFields();

    static EditorFields* get();

    struct {
        geode::utils::StringMap<std::unique_ptr<ModuleBase>> m_modules{};
        int m_lastObjectCount = 0;
        int m_lastActiveObjectCount = 0;
        bool m_wasPlatformer = false;
        bool m_moveEventLocked = false;
        cocos2d::CCPoint m_lastPosition{};
        geode::KeyboardModifier m_lastModifier{};
    } main;

    struct {
        std::set<cocos2d::CCNode*> m_activeAlerts{};
        std::set<geode::TextInput*> m_textInputs{};
        std::set<CCTextInputNode*> m_allTextInputs{};
        std::set<geode::TextInput*> m_allGeodeTextInputs{};

        cocos2d::CCPoint m_startSwipe{};
        cocos2d::CCPoint m_scroll{};

        bool m_blockPause = false;

        float m_speedScale = false;

        geode::Ref<cocos2d::CCTouch> m_touch1 = nullptr;
        geode::Ref<cocos2d::CCTouch> m_touch2 = nullptr;

        float m_initialDistance = 0.f;
        float m_initialScale = 1.f;
        cocos2d::CCPoint m_touchMidPoint{};

        bool m_isPinching = false;
        float m_lastAngle = 0.f;

        float m_zoomVelocity = 0.f;
        bool m_zoomDecayActive = false;

        bool m_swipeActive = false;
    } input;

protected:
    static EditorFields* s_instance;
};

class $modify(MainLevelEditorLayer, LevelEditorLayer) {
    static void onModify(auto& self) {
        for (const auto& [k, v] : self.m_hooks) { 
            v->setAutoEnable(false);
        }

        auto shouldLoad = tinker::utils::mod::shouldLoadTinker();
        for (const auto& [k, v] : self.m_hooks) { 
            (void) v->toggle(shouldLoad);
        }
    }

    struct Fields {
        EditorFields fields{};
    };

    bool init(GJGameLevel* level, bool noUI);
    
    geode::utils::StringMap<std::unique_ptr<ModuleBase>>* getModules();
    void forEachModule(geode::Function<void(ModuleBase*)> moduleCallback);

    bool saveLevel();

    static MainLevelEditorLayer* get();
};

class $modify(MainEditorUI, EditorUI) {
    static EditorUI* s_editorUI;

    struct Fields {
        ~Fields();
    };

    static void onModify(auto& self) {
        (void) self.setHookPriority("EditorUI::init", geode::Priority::Late);
        (void) self.setHookPriorityPre("EditorUI::scrollWheel", geode::Priority::EarlyPre - 1);
        (void) self.setHookPriority("EditorUI::updateCreateMenu", geode::Priority::Replace);

        for (const auto& [k, v] : self.m_hooks) { 
            v->setAutoEnable(false);
        }

        auto shouldLoad = tinker::utils::mod::shouldLoadTinker();
        for (const auto& [k, v] : self.m_hooks) { 
            (void) v->toggle(shouldLoad);
        }
    }

    bool init(LevelEditorLayer* editorLayer);

    void mainUpdate(float dt);
    void updateFor(geode::ZStringView id);
    void updateLayouts();
    void showUI(bool show);
    void checkPlatformerState();
    void checkObjectPlacement();
    void checkModifierState();
    void checkEditorPosition();
    void checkActiveObjectCount();
    void updateButtons();
    void deactivateScaleControl();
    void updateCreateMenu(bool selectTab);
    void updateZoom(float zoom, cocos2d::CCPoint p1);
    void updateObjectInfoLabel();
    void moveObject(GameObject* object, cocos2d::CCPoint offset);
    void enableButton_(CreateMenuItem* button);
    void disableButton_(CreateMenuItem* button);

    static MainEditorUI* get();
};

class $modify(MainSetGroupIDLayer, SetGroupIDLayer) {
    static void onModify(auto& self) {
        for (const auto& [k, v] : self.m_hooks) { 
            v->setAutoEnable(false);
        }

        auto shouldLoad = tinker::utils::mod::shouldLoadTinker();
        for (const auto& [k, v] : self.m_hooks) { 
            (void) v->toggle(shouldLoad);
        }
    }

    bool init(GameObject* obj, cocos2d::CCArray* objs);
};

class $modify(MainEditorPauseLayer, EditorPauseLayer) {
    static EditorPauseLayer* s_editorPauseLayer;

    static void onModify(auto& self) {
        (void) self.setHookPriorityPost("EditorPauseLayer::init", geode::Priority::Late);

        for (const auto& [k, v] : self.m_hooks) { 
            v->setAutoEnable(false);
        }

        auto shouldLoad = tinker::utils::mod::shouldLoadTinker();
        for (const auto& [k, v] : self.m_hooks) { 
            (void) v->toggle(shouldLoad);
        }
    }

    struct Fields {
        bool m_wasIgnored = false;
        ~Fields();
    };

    static EditorPauseLayer* get();
    bool init(LevelEditorLayer* layer);
};