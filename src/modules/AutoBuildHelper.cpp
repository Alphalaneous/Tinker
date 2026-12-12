#include "modules/AutoBuildHelper.hpp"
#include "modules/TogglerOverflow.hpp"
#include "MainHooks.hpp"
//#include <alphalaneous.editorsounds/API.hpp>

using namespace geode::prelude;

void AutoBuildHelper::removeFromEditorUI() {
    if (!m_bhToggler) return;
    getEditor()->m_uiItems->removeObject(m_bhToggler);
    m_bhToggler->removeFromParent();

    auto menu = getEditor()->getChildByID("toolbar-toggles-menu");
    if (menu) {
        menu->updateLayout();
    }
    m_bhToggler = nullptr;

    if (TogglerOverflow::isEnabled()) {
        TogglerOverflow::get()->updateContainer();
    }
}

void AutoBuildHelper::removeFromPause() {
    auto pauseLayer = MainEditorPauseLayer::get();

    if (!m_bhToggler || !pauseLayer) return;

    m_bhToggler->removeFromParent();

    auto menu = pauseLayer->getChildByID("guidelines-menu");
    if (menu) {
        menu->updateLayout();
    }
    m_bhToggler = nullptr;
}

bool AutoBuildHelper::onToggled(bool state) {
    auto pauseLayer = MainEditorPauseLayer::get();

    if (state) {
        onEditor();
    }
    else {
        removeFromEditorUI();
    }

    return true;
}

bool AutoBuildHelper::onSettingChanged(std::string_view key, const matjson::Value& value) {
    return true;
}

void AutoBuildHelper::showOnEditorUI() {
    auto menu = getEditor()->getChildByID("toolbar-toggles-menu");
    if (!menu) return;

    auto spr = CCSprite::create("build_helper.png"_spr);
    spr->setID("auto-build-helper-sprite"_spr);
    
    auto sprOn = ButtonSprite::create(spr, 40, true, 40.f, "GJ_button_02.png", 1.f);
    auto sprOff = ButtonSprite::create(spr, 40, true, 40.f, "GJ_button_01.png", 1.f);
    
    sprOn->setID("auto-build-helper-sprite-on"_spr);
    sprOff->setID("auto-build-helper-sprite-off"_spr);

    sprOn->setContentSize({40.f, 40.f});
    sprOff->setContentSize({40.f, 40.f});

    sprOn->updateSpriteOffset({0.f, -1.5f});
    sprOff->updateSpriteOffset({0.f, -1.5f});

    m_bhToggler = CCMenuItemToggler::create(sprOff, sprOn, getEditor(), menu_selector(AutoBuildHelper::onToggleAutoBuildHelper));
    m_bhToggler->setID("auto-build-helper-button"_spr);
    //alpha::editor_sounds::assignToMenuItem(m_bhToggler, "toolbar-toggles");

    bool isToggled = getSaved<Save::Global, bool, "quick-toggle-on">();

    m_bhToggler->toggle(isToggled);
    m_autoBuildHelperEnabled = isToggled;

    menu->addChild(m_bhToggler);
    menu->updateLayout();
    
    getEditor()->m_uiItems->addObject(m_bhToggler);

    if (TogglerOverflow::isEnabled()) {
        TogglerOverflow::get()->updateContainer();
    }
}

void AutoBuildHelper::onEditor() {
    showOnEditorUI();
}

void AutoBuildHelper::onToggleAutoBuildHelper(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    AutoBuildHelper::get()->m_autoBuildHelperEnabled = !toggler->isOn();
    setSaved<Save::Global, "quick-toggle-on">(!toggler->isOn());
}

CCArray* ABHEditorUI::pasteObjects(std::string str, bool withColor, bool noUndo) {
    auto ret = EditorUI::pasteObjects(str, withColor, noUndo);

    if (!withColor && !noUndo && AutoBuildHelper::get()->m_autoBuildHelperEnabled) {
        dynamicGroupUpdate(false);
    }
    return ret;
}