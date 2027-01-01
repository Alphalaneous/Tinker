#pragma once

#include "module/Module.hpp"
#include <Geode/modify/EditorUI.hpp>

class Group : public cocos2d::CCNode {};

class $module(PreviewObjectColors) {
    bool onToggled(bool state);
    void onEditor();
    void editColor();
    void setupButton(bool scrollable);

    GJSpriteColor* getBaseColor();
    GJSpriteColor* getDetailColor();

    void setButtonVisible(geode::Button* button);

    geode::Ref<cocos2d::CCNode> m_buttonContainer = nullptr;
    geode::Ref<geode::Button> m_buttonForScroll = nullptr;
    geode::Ref<GameObject> m_defaultObject = nullptr;

    bool m_callbacksAdded = false;
};

class $modify(POCEditorUI, EditorUI) {
    $registerHooks(PreviewObjectColors, true)

	static void _onModify(auto& self) {
        (void) self.setHookPriorityBeforePre("EditorUI::editObject", "ninkaz.editor_utils"); 
    }

    GameObject* createObject(int objectID, cocos2d::CCPoint position);
	void updateObjectColors(float dt);
};