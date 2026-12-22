#pragma once

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/AppDelegate.hpp>
#include <Geode/loader/Priority.hpp>
#include "utils/Mod.hpp"

#ifdef GEODE_IS_MOBILE
class $modify(InputAppDelegate, AppDelegate) {
    static void onModify(auto& self) {
        for (const auto& [k, v] : self.m_hooks) { 
            v->setAutoEnable(false);
        }

        auto shouldLoad = tinker::utils::mod::shouldLoadTinker();
        for (const auto& [k, v] : self.m_hooks) { 
            (void) v->toggle(shouldLoad);
        }
    }
    
    void applicationDidEnterBackground();
};
#endif

class $modify(InputEditorUI, EditorUI) {

    static void onModify(auto& self) {
        (void) self.setHookPriorityPre("EditorUI::scrollWheel", geode::Priority::EarlyPre - 1);

        for (const auto& [k, v] : self.m_hooks) { 
            v->setAutoEnable(false);
        }

        auto shouldLoad = tinker::utils::mod::shouldLoadTinker();
        for (const auto& [k, v] : self.m_hooks) { 
            (void) v->toggle(shouldLoad);
        }
    }

    struct Fields {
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

        bool m_inGizmo = false;
        cocos2d::CCTargetedTouchDelegate* m_touchedGizmoChild = nullptr;
        GameObject* m_activeGizmoTouch = nullptr;

        float m_zoomVelocity = 0.f;
        bool m_zoomDecayActive = false;

        bool m_swipeActive = false;
    };

    static bool isEnabled() {
        return true;
    }

    bool init(LevelEditorLayer* editorLayer);
    bool scrollWheel(float y, float x);
    void updatePanDecay(float dt);
    void updateZoomDecay(float dt);

    void correctSwipe();

    void addActiveAlert(CCNode* alert);
    void removeActiveAlert(CCNode* alert);

    void addActiveInput(CCTextInputNode* input);
    void removeActiveInput(CCTextInputNode* input);

    void addActiveInput(geode::TextInput* input);
    void removeActiveInput(geode::TextInput* input);

    bool hasActiveAlerts();

    bool tryCancelGizmo(cocos2d::CCTouch* touch);

    bool handleAction(int action, bool down, double timestamp);

    void blockPause();
    void unblockPause();
    cocos2d::CCPoint getRealMousePos();
    bool isInDevtools();

    CCMenuItemSpriteExtra* getEditButtonByTag(int tag);

    static void addTextInput(geode::TextInput* input);
    void cancelAllTextInputs();

    void onPause(cocos2d::CCObject* sender);

    static InputEditorUI* get();
};

class $modify(InputEditorPauseLayer, EditorPauseLayer) {
    static void onModify(auto& self) {
        for (const auto& [k, v] : self.m_hooks) { 
            v->setAutoEnable(false);
        }

        auto shouldLoad = tinker::utils::mod::shouldLoadTinker();
        for (const auto& [k, v] : self.m_hooks) { 
            (void) v->toggle(shouldLoad);
        }
    }

    void customSetup();
};
