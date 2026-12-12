#pragma once

#include "module/Module.hpp"
#include <Geode/modify/CCMenuItemSpriteExtra.hpp>
#include <Geode/modify/EditButtonBar.hpp>
#include <Geode/modify/LevelSettingsLayer.hpp>
#include <Geode/modify/CustomizeObjectLayer.hpp>
#include <Geode/modify/SetupTriggerPopup.hpp>
#include <Geode/modify/ConfigureValuePopup.hpp>
#include <alphalaneous.alphas_geode_utils/ObjectModify.hpp>

class $module(RepeatingEditorButtons) {
    void onEditor();
    bool onToggled(bool state);
    bool onSettingChanged(std::string_view key, const matjson::Value& value);

    void handleEditTab();

    static void applyRepeatIfExist(SetGroupIDLayer* setGroupIDLayer, geode::ZStringView id);
    static void recursivelySetRepeat(cocos2d::CCNode* node);
	static void setRepeatable(CCMenuItemSpriteExtra* item, bool repeatable);
	static void setRepeatable(geode::Button* button, bool repeatable);

    static bool isRepeatable(CCMenuItemSpriteExtra* item);
    static bool isRepeatable(geode::Button* button);

	static void forceNoRepeat(CCMenuItemSpriteExtra* item, bool force);
};

class $modify(REBCCMenuItemSpriteExtra, CCMenuItemSpriteExtra) {
	$registerHooks(RepeatingEditorButtons)

	struct Fields {
		bool m_isHolding = false;
		bool m_repeatable = false;
		bool m_forceNoRepeat = false;
	};

	void setRepeatable(bool repeatable);
    bool isRepeatable();
	void forceNoRepeat(bool force);
	void checkHold(float dt);
    void activate();
    void selected();
    void unselected();
};

class $classModify(REBButton, geode::Button) {

    struct Fields {
        bool m_isHolding = false;
		bool m_repeatable = false;
        float m_startScale = 1.f;
        bool m_skipSelectCheck = false;
        bool m_allowActivate = false;
    };

    void modify();

    void setRepeatable(bool repeatable);
    bool isRepeatable();

	void checkHold(float dt);
};

// not linked to any modules so they always run. These are lightweight and simply mark a flag on the button so they always can be toggled in settings
class $modify(REBCustomizeObjectLayer, CustomizeObjectLayer) {
    bool init(GameObject* object, cocos2d::CCArray* objects);
};

class $modify(REBEditButtonBar, EditButtonBar) {
	void loadFromItems(cocos2d::CCArray* objects, int rows, int columns, bool keepPage);
};

class $modify(REBLevelSettingsLayer, LevelSettingsLayer) {
    bool init(LevelSettingsObject* object, LevelEditorLayer* layer);
};

class $modify(REBConfigureValuePopup, ConfigureValuePopup) {
    bool init(ConfigureValuePopupDelegate* delegate, float value, float minimum, float maximum, std::string title, std::string description, int type);
};

class $modify(REBSetupTriggerPopup, SetupTriggerPopup) {
    bool init(EffectGameObject* trigger, cocos2d::CCArray* triggers, float width, float height, int background, float p5);
    void createEasingControls(cocos2d::CCPoint position, float scale, int page, int group);
    void createCustomEasingControls(std::string text, cocos2d::CCPoint position, float scale, int typeProperty, int rateProperty, int page, int group);
    cocos2d::CCArray* createValueControlAdvanced(int property, std::string label, cocos2d::CCPoint position, float scale, bool noSlider, InputValueType valueType, int length, bool arrows, float sliderMin, float sliderMax, int page, int group, GJInputStyle inputStyle, int decimalPlaces, bool allowDisable);
};