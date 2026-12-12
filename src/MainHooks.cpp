#include "MainHooks.hpp"
#include <Geode/ui/GeodeUI.hpp>
#include "nodes/AnimatedNotification.hpp"
#include "nodes/ShadowLabel.hpp"
#include "module/ModuleRegistry.hpp"
#include "modules/UIScaling.hpp"
#include "Events.hpp"
#include <alphalaneous.editortab_api/API.hpp>
#include "../../include/UIScaling.hpp"
#include "settings/SettingsPopup.hpp"
#include "utils/Timestamp.hpp"
#include "utils/next-free/NextFreeProvider.hpp"
#include "utils/UI.hpp"
#include "utils/Mod.hpp"
#include "utils/HijackCallback.hpp"
#include <alphalaneous.alphas_geode_utils/ObjectModify.hpp>

using namespace geode::prelude;

bool MainLevelEditorLayer::init(GJGameLevel* level, bool noUI) {
    auto fields = m_fields.self();
    auto timestamp = Timestamp("LevelEditorLayer::init");

    NextFreeProvider::get()->setEditorLayer(this);

    for (const auto& [k, v] : ModuleRegistry::get()->m_modules) {
        auto& data = ModuleRegistry::get()->getData(k);
        if (!data.isGlobal()) {
            fields->m_modules[k] = v();
        }
    }

    if (!LevelEditorLayer::init(level, noUI)) return false;

    return true;
}

bool MainLevelEditorLayer::saveLevel() {
    LevelSavedEvent().send();
    return LevelEditorLayer::saveLevel();
}

StringMap<std::unique_ptr<ModuleBase>>* MainLevelEditorLayer::getModules() {
    return &m_fields->m_modules;
}

void MainLevelEditorLayer::forEachModule(geode::Function<void(ModuleBase*)> moduleCallback) {
    if (!moduleCallback) return;
    for (auto& [k, v] : *getModules()) {
        auto& data = ModuleRegistry::get()->getData(k);
        if (data.moduleEnabled()) {
            moduleCallback(v.get());
        }
    }
}

MainLevelEditorLayer* MainLevelEditorLayer::get() {
    return static_cast<MainLevelEditorLayer*>(LevelEditorLayer::get());
}

EditorUI* MainEditorUI::s_editorUI = nullptr;

MainEditorUI::Fields::~Fields() {
    s_editorUI = nullptr;
    for (auto& [k, v] : ModuleRegistry::get()->m_data) {
        if (v.isGlobal()) continue;
        for (auto hook : v.getHooks()) {
            (void) hook->disable();
        }
    }
    EditorExitEvent().send();
};

bool MainEditorUI::init(LevelEditorLayer* editorLayer) {
    auto fields = m_fields.self();
    s_editorUI = this;
    auto timestamp = Timestamp("EditorUI::init");

    if (!EditorUI::init(editorLayer)) return false;

    auto modules = static_cast<MainLevelEditorLayer*>(editorLayer)->getModules();

    for (const auto& [k, v] : *modules) {
        auto& data = ModuleRegistry::get()->getData(k);
        if (!data.moduleEnabled()) continue;
        
        data.onEditor();
    }
    for (const auto& [k, v] : ModuleRegistry::get()->m_modules) {
        auto& data = ModuleRegistry::get()->getData(k);
        if (!data.isGlobal() || !data.moduleEnabled()) continue;
        
        data.onEditor();
    }

    EditorEnterEvent().send(this);
    updateButtons();

    addEventListener(UpdateObjectLabel(), [this] () {
        float scale = UIScaling::getScale();
        float x = std::max(tinker::utils::ui::getFurthestLeft(m_objectInfoLabel, 150.f * scale), UIScaling::getSafeOffset().x);
        float offset = 10.f * scale;
        m_objectInfoLabel->setPositionX(x + offset);
    });

    editorLayer->schedule(schedule_selector(MainLevelEditorLayer::mainUpdate), 1.f / 60.f);

    runAction(CallFuncExt::create([this, editorLayer] {
        m_toolbarHeight = tinker::utils::ui::getToolbarHeight(false);
        EditorZoomEvent().send(editorLayer->m_objectLayer->getScale());
    }));

    bool dismissedEditTabAlert = Mod::get()->getSavedValue<bool>("Alerts/dismissed-edit-tab-alert", false);

    if (!dismissedEditTabAlert) {
        auto editTabAlert = geode::NineSlice::create("simple-popup-square.png"_spr);
        editTabAlert->setVisible(false);
        editTabAlert->setAnchorPoint({0.5f, 0.f});
        editTabAlert->setScale(UIScaling::getToolbarScale() * 0.9f);
        editTabAlert->setPosition({getContentWidth() / 2.f, tinker::utils::ui::getToolbarHeight() + 5.f});
        editTabAlert->setLayout(SimpleColumnLayout::create()
            ->setGap(5.f)
            ->setPadding({7.f, 7.f, 7.f, 7.f})
            ->setMainAxisScaling(AxisScaling::Fit)
            ->setCrossAxisScaling(AxisScaling::Fit)
        );
        editTabAlert->setID("try-betteredit-edit-tab-alert"_spr);
        editTabAlert->setZOrder(500);

        auto editTabAlertLabel = geode::Label::create("Prefer BetterEdit's Move Menu?", "bigFont.fnt");
        editTabAlertLabel->setScale(0.4f);
        editTabAlertLabel->setID("try-betteredit-edit-tab-label"_spr);

        editTabAlert->addChild(editTabAlertLabel);

        auto buttonContainer = CCNode::create();
        buttonContainer->setLayout(SimpleRowLayout::create()
            ->setGap(5.f)
            ->setMainAxisScaling(AxisScaling::Fit)
            ->setCrossAxisScaling(AxisScaling::Fit)
        );
        buttonContainer->setID("button-container"_spr);

        auto tryBtnSpr = ButtonSprite::create("Try it!", 100.f, 50.f, 1.f, false, "bigFont.fnt", "GJ_button_01.png", 32.f);
        auto tryBtn = geode::Button::createWithNode(tryBtnSpr, [editTabAlert] (auto sender) {
            editTabAlert->setVisible(false);
            
            tinker::ui::AnimatedNotification::create("Switched to the BetterEdit style Move Menu!", 3.f)->show();

            Mod::get()->setSettingValue("RedesignedEditTab-enabled", true);
            Mod::get()->setSavedValue("Alerts/dismissed-edit-tab-alert", true);
        });
        tryBtn->setScale(0.7f);
        tryBtn->setID("try-button"_spr);

        buttonContainer->addChild(tryBtn);

        auto noThanksBtnSpr = ButtonSprite::create("No Thanks", 100.f, 50.f, 1.f, false, "bigFont.fnt", "GJ_button_04.png", 32.f);
        auto noThanksBtn = geode::Button::createWithNode(noThanksBtnSpr, [editTabAlert] (auto sender) {
            editTabAlert->setVisible(false);
            tinker::ui::AnimatedNotification::create("You can always enable it in Tinker settings\nif you change your mind!", 3.f)->show();
            
            Mod::get()->setSavedValue("Alerts/dismissed-edit-tab-alert", true);
        });
        noThanksBtn->setScale(0.7f);
        noThanksBtn->setID("no-thanks"_spr);

        buttonContainer->addChild(noThanksBtn);

        buttonContainer->updateLayout();

        editTabAlert->addChild(buttonContainer);

        editTabAlert->updateLayout();

        addChild(editTabAlert);

        auto editMode = alpha::editor_tabs::getMode(alpha::editor_tabs::Edit);
        if (editMode) {
            auto editTab = editMode->getTab("edit");
            if (editTab) {
                addEventListener(alpha::editor_tabs::Tab::SwitchTabEvent(), [editTab, editTabAlert] (alpha::editor_tabs::Tab* tab, bool show) {
                    bool dismissedEditTabAlert = Mod::get()->getSavedValue<bool>("Alerts/dismissed-edit-tab-alert", false);
                    if (dismissedEditTabAlert) return;
                
                    editTabAlert->setVisible(show && tab == editTab);
                });
            }
        }

        editTabAlert->addEventListener(UIScaleUpdated(), [this, editTabAlert] (float scale, bool scaleToolbars) {
            editTabAlert->setScale(UIScaling::getToolbarScale() * 0.9f);
            editTabAlert->setPosition({getContentWidth() / 2.f, tinker::utils::ui::getToolbarHeight() + 5.f});
        });
    }

    /*auto mirror = alpha::ui::MirrorNode::create(this);
    mirror->showOriginal(false);
    mirror->setPosition(m_editorLayer->getContentSize() / 2.f);
    mirror->setZOrder(100);
    m_editorLayer->addChild(mirror);*/

    return true;
}

/*#include <Geode/modify/CCNode.hpp>

class $modify(CCNode) {

    bool isVisible() {
        if (typeinfo_cast<EditorUI*>(this)) return true;
        return CCNode::isVisible();
    }
};*/

void MainEditorUI::showUI(bool show) {
    EditorUI::showUI(show);

    ShowUIEvent().send(show);
    updateLayouts();
    // to force delayed updates
    runAction(CallFuncExt::create([this] {
        updateLayouts();
    }));
    UpdateObjectLabel().send();
}

void MainEditorUI::updateFor(geode::ZStringView id) {
    auto node = getChildByID(id);
    if (node) {
        node->updateLayout();
    }
}

void MainEditorUI::updateLayouts() {
    updateFor("zoom-menu");
    updateFor("undo-menu");    
    updateFor("playback-menu");    
    updateFor("playtest-menu");    
    updateFor("editor-buttons-menu");    
    updateFor("settings-menu");    
}

void MainEditorUI::updateObjectInfoLabel() {
    EditorUI::updateObjectInfoLabel();
    UpdateObjectLabel().send();
}

void MainLevelEditorLayer::mainUpdate(float dt) {
    auto editor = MainEditorUI::get();
    auto fields = editor->m_fields.self();

    editor->checkObjectPlacement(fields);
    editor->checkPlatformerState(fields);
    editor->checkModifierState(fields);
    editor->checkEditorPosition(fields);
    editor->checkActiveObjectCount(fields);
}

void MainEditorUI::checkPlatformerState(MainEditorUI::Fields* fields) {
    bool wasPlatformer = fields->m_wasPlatformer;
    bool isPlatformer = m_editorLayer->m_levelSettings->m_platformerMode;

    if (wasPlatformer != isPlatformer) {
        LevelTypeChangedEvent().send(isPlatformer);
    }

    fields->m_wasPlatformer = isPlatformer;
}

void MainEditorUI::checkObjectPlacement(MainEditorUI::Fields* fields) {
    int last = fields->m_lastObjectCount;
    int cur = m_editorLayer->m_objectCount;

    if (last != cur) {
        ObjectChangeEvent().send(m_editorLayer->getLastObjectX());
    }

    fields->m_lastObjectCount = cur;
}

void MainEditorUI::checkEditorPosition(MainEditorUI::Fields* fields) {
    auto last = fields->m_lastPosition;
    auto cur = m_editorLayer->m_objectLayer->getPosition();

    if (last != cur) {
        EditorMoveEvent().send(cur);
    }

    fields->m_lastPosition = cur;
}

void MainEditorUI::checkModifierState(MainEditorUI::Fields* fields) {
    auto dispatcher = CCKeyboardDispatcher::get();

    KeyboardModifier mods{};

    if (dispatcher->getShiftKeyPressed()) mods |= KeyboardModifier::Shift;
    if (dispatcher->getControlKeyPressed()) mods |= KeyboardModifier::Control;
    if (dispatcher->getAltKeyPressed()) mods |= KeyboardModifier::Alt;

    if (fields->m_lastModifier != mods) {
        ModifierEvent().send(mods, fields->m_lastModifier);
    }

    fields->m_lastModifier = mods;
}

void MainEditorUI::checkActiveObjectCount(MainEditorUI::Fields* fields) {
    auto last = fields->m_lastActiveObjectCount;
    auto cur = m_editorLayer->m_activeObjectsCount;

    if (last != cur) {
        ActiveObjectsChangedEvent().send(cur);
    }

    fields->m_lastActiveObjectCount = cur;
}

void MainEditorUI::updateButtons() {
    auto toolbarHeight = m_toolbarHeight;
    m_toolbarHeight = tinker::utils::ui::getToolbarHeight(false);
    EditorUI::updateButtons();
    m_toolbarHeight = toolbarHeight;
    UpdateButtonsEvent().send();
    UpdateObjectLabel().send();
}

void MainEditorUI::deactivateScaleControl() {
    for (auto child : m_scaleControl->getChildrenExt()) {
        if (auto textInput = typeinfo_cast<geode::TextInput*>(child)) {
            textInput->unfocus();
        }
    }
    EditorUI::deactivateScaleControl();
}

void MainEditorUI::enableButton_(CreateMenuItem* button) {
    auto sprite = static_cast<ButtonSprite*>(button->getNormalImage());
    if (sprite->m_subBGSprite) {
        sprite->m_subBGSprite->setColor({255, 255, 255});
    }
    else if (sprite->m_BGSprite) {
        sprite->m_BGSprite->setColor({255, 255, 255});
    }

    if (button->m_objectID < 0) return;

    auto object = static_cast<EffectGameObject*>(sprite->m_subSprite);
    if (object->m_classType == GameObjectClassType::Effect && object->isColorObject() && object->m_shouldPreview) {
        object->setObjectColor({200, 200, 255});
    }
    else {
        auto objectID = object->m_objectID;
        if (objectID == 918 || objectID == 919 || (objectID != 1584 && objectID != 2012) && object->getMainColorMode() != 1010) {
            object->setObjectColor({255, 255, 255});
        }
        else {
            object->setObjectColor({0, 0, 0});
        }
    }
    object->setChildColor({200, 200, 255});
}

void MainEditorUI::disableButton_(CreateMenuItem* button) {
    auto sprite = static_cast<ButtonSprite*>(button->getNormalImage());
    if (sprite->m_subBGSprite) {
        sprite->m_subBGSprite->setColor({127, 127, 127});
    }

    else if (sprite->m_BGSprite) {
        sprite->m_BGSprite->setColor({127, 127, 127});
    }
    if (button->m_objectID < 0) return;

    auto object = static_cast<EffectGameObject*>(sprite->m_subSprite);
    if (object->m_classType == GameObjectClassType::Effect && object->isColorObject() && object->m_shouldPreview) {
        object->setObjectColor({100, 100, 127});
    }
    else {
        object->setObjectColor({127, 127, 127});
    }
    object->setChildColor({100, 100, 127});
}

void MainEditorUI::updateCreateMenu(bool selectTab) {
    if (m_selectedObjectIndex == 749) {
        m_selectedObjectIndex = 0;
    }

    EditorUI::updateCreateMenu(selectTab);
}

void MainEditorUI::updateZoom(float zoom) {
    EditorUI::updateZoom(zoom);
    EditorZoomEvent().send(zoom);
}

void MainEditorUI::moveObject(GameObject* object, cocos2d::CCPoint offset) {
    EditorUI::moveObject(object, offset);
    auto fields = m_fields.self();
    if (fields->m_moveEventLocked) return;
    ObjectMovedEvent().send();

    fields->m_moveEventLocked = true;
    runAction(CallFuncExt::create([fields] {
        fields->m_moveEventLocked = false;
    }));
}

MainEditorUI* MainEditorUI::get() {
    return static_cast<MainEditorUI*>(s_editorUI);
}

bool MainSetGroupIDLayer::init(GameObject* obj, cocos2d::CCArray* objs) {
    if (!SetGroupIDLayer::init(obj, objs)) return false;

    SetGroupIDLayerOpenedEvent().send(this, obj, objs);

    return true;
}

EditorPauseLayer* MainEditorPauseLayer::s_editorPauseLayer = nullptr;

MainEditorPauseLayer::Fields::~Fields() {
    s_editorPauseLayer = nullptr;
    auto editorLayer = MainLevelEditorLayer::get();
    if (editorLayer) {
        if (!m_wasIgnored) {
            EditorUnpausedEvent().send();
        }
    }
}

EditorPauseLayer* MainEditorPauseLayer::get() {
    return s_editorPauseLayer;
}

bool MainEditorPauseLayer::init(LevelEditorLayer* layer) {
    if (!EditorPauseLayer::init(layer)) return false;
    auto fields = m_fields.self();

    if (getUserFlag("ignore"_spr) || !EditorUI::get()) {
        fields->m_wasIgnored = true;
        return true;
    }

    s_editorPauseLayer = this;
    EditorPausedEvent().send(this);

    auto settingsMenu = getChildByID("settings-menu");
    if (!settingsMenu) return true;

    auto bg = NineSlice::create("GJ_button_05.png");
    bg->setContentSize({82.f, 26.f});
    bg->setLayout(SimpleRowLayout::create()
        ->setGap(4.f)
        ->setMainAxisScaling(AxisScaling::Scale)
        ->setCrossAxisScaling(AxisScaling::Scale)
        ->setPadding({8.f, 4.f, 8.f, 6.f})
    );

    auto label = Label::create("Tinker", "bigFont.fnt");
    label->setLimitLabelWidth(56.f, 0.5f, 0.01f);
    bg->addChild(label);

    auto icon = CCSprite::createWithSpriteFrameName("particle_196_001.png");
    bg->addChild(icon);

    bg->updateLayout();

    icon->setPositionY(icon->getPositionY() - 1.f);

    auto tinkerBtn = CCMenuItemExt::createSpriteExtra(bg, [] (auto sender) {
        tinker::ui::SettingsPopup::create(false)->show();
    });
    tinkerBtn->setZOrder(1000);
    tinkerBtn->setID("tinker-settings"_spr);

    settingsMenu->addChild(tinkerBtn);

    settingsMenu->updateLayout();

    auto versionLabel = tinker::ui::ShadowLabel::create(fmt::format("Tinker: {}", Mod::get()->getVersion().toVString()), "chatFont.fnt");
    versionLabel->setAnchorPoint({1.f, 0.f});
    versionLabel->setOpacity(125);
    versionLabel->setScale(0.4f);
    versionLabel->setID("version-label"_spr);

    auto winSize = CCDirector::get()->getWinSize();
    versionLabel->setPosition(CCPoint{winSize.width - 5.f, 5.f} - UIScaling::getSafeOffsetPause());

    addChild(versionLabel);

    return true;
}

class $classModify(UnloadedEditLevelLayer, EditLevelLayer) {

    void modify() {
        if (tinker::utils::mod::shouldLoadTinker()) return;

        auto editBtn = static_cast<CCMenuItemSpriteExtra*>(getChildByIDRecursive("edit-button"));
        if (!editBtn) return;

        tinker::utils::hijackButton(editBtn, [] (std::function<void(CCObject* sender)> orig, CCObject* sender) {
            createQuickPopup("Tinker Not Loaded!", "Tinker will not load with Multiplayer Edit enabled. I do not wish to recieve Tinker bug reports for issues caused by Multiplayer Edit, so I have chosen to make it not load.", "OK", nullptr, [orig, sender] (auto alert, bool selected) {
                orig(sender);
            });
        });
    }

};

$on_game(ModsLoaded) {
    if (!tinker::utils::mod::shouldLoadTinker()) return;

    static std::vector<std::shared_ptr<ModuleBase>> modules{};
    for (auto& [k, v] : ModuleRegistry::get()->m_modules) {
        auto& data = ModuleRegistry::get()->getData(k);
        if (data.isGlobal()) {
            modules.push_back(v());
        }
    }
}

$on_mod(Loaded) {
    UIScaleUpdated().listen([] (float scale, bool scaleToolbars) {
        tinker::api::ui_scaling::UIScaleUpdated().send(scale, scaleToolbars);
    }).leak();

    PauseUIScaleUpdated().listen([] (EditorPauseLayer* pauseLayer, float scale) {
        tinker::api::ui_scaling::PauseUIScaleUpdated().send(scale);
    }).leak();
}

bool FixCCTextInputNode::init(float width, float height, char const* placeholder, char const* textFont, int fontSize, char const* labelFont) {
    auto fields = m_fields.self();

    addOnEnterCallback([this, fields] {
        if (m_delegate) return;
        m_delegate = fields->m_delegate;
    });

    addOnExitCallback([this, fields] {
        fields->m_delegate = m_delegate;
        m_delegate = nullptr;
    });

    return CCTextInputNode::init(width, height, placeholder, textFont, fontSize, labelFont);
}