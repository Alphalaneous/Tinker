#include "modules/ObjectSearch.hpp"
#include "modules/LazyLoadedObjectButtons.hpp"
#include "modules/LiveColors.hpp"
#include <alphalaneous.alphas-ui-pack/API.hpp>
#include <alphalaneous.editortab_api/API.hpp>
//#include <smjs.object-collab/object_collab_optional.hpp>
#include "modules/StatusBar.hpp"
#include "modules/UIScaling.hpp"
#include "third-party/ObjectIDDisplay.hpp"

using namespace geode::prelude;
using namespace alpha::prelude;

bool ObjectSearch::onToggled(bool state) {
    auto editor = getEditor();

    if (state) {
        onEditor();
    }
    else {
        editor->unschedule(schedule_selector(OSEditorUI::setupNextTab));

        m_loadingContainer->removeEventListener("update-tab-ui"_spr);

        if (m_searchField) {
            editor->m_uiItems->removeObject(m_searchField);
            m_searchField->removeFromParent();
        }

        removeEventListener("switch-tab");
        removeEventListener("switch-tab-keybind");
        removeEventListener("ui-scale");

        m_searchTab->removeSelf();

        m_items.clear();
        m_orderedItems.clear();

        m_searchBar = nullptr;
        m_searchTab = nullptr;
        m_searchField = nullptr;
        m_loadingContainer = nullptr;
        m_progressBar = nullptr;
        m_progressLabel = nullptr;

        m_initialLoaded = false;
        m_loadedCMIs = false;
        m_tabIndex = 0;
        m_itemIndex = 0;
        m_itemCount = 0;
        m_itemProgress = 0;
    }

    return true;
}

bool ObjectSearch::onSettingChanged(std::string_view key, const matjson::Value& value) {
    return true;
}

void ObjectSearch::onEditor() {
    auto editor = getEditor();
    auto winSize = CCDirector::get()->getWinSize();

    m_searchField = tinker::ui::SearchField::create();
    m_searchField->unfocus();
    m_searchField->setID("search-field"_spr);
    m_searchField->setVisible(false);
    m_searchField->setPositionX(winSize.width / 2.f);
    
    editor->m_uiItems->addObject(m_searchField);

    m_loadingContainer = CCNode::create();
    m_loadingContainer->setAnchorPoint({0.5f, 0.5f});
    m_loadingContainer->setContentSize({140.f, 35.f});
    m_loadingContainer->setID("loading-container"_spr);

    m_progressBar = ProgressBar::create(ProgressBar::Style::Solid);
    m_progressBar->setPosition({m_loadingContainer->getContentWidth() / 2.f, 15.f});
    m_progressBar->setScale(0.4f);
    m_progressBar->setAnchorPoint({0.5f, 0.5f});
    m_progressBar->setID("loading-progress-bar"_spr);

    m_loadingContainer->addChild(m_progressBar);

    m_progressLabel = geode::Label::create("Loading: 0%", "bigFont.fnt");
    m_progressLabel->setScale(0.35f);
    m_progressLabel->setPosition({m_loadingContainer->getContentWidth() / 2.f, 30.f});
    m_progressLabel->setID("loading-progress-label"_spr);

    m_loadingContainer->addChild(m_progressLabel);

    m_searchBar = alpha::editor_tabs::EditorTab::create({}, 0, true);
    m_searchBar->addChild(m_loadingContainer);

    auto buildMode = alpha::editor_tabs::getMode(alpha::editor_tabs::Build);
    m_searchTab = buildMode->createTab("all-objects"_spr, m_searchBar, CCSprite::create("search.png"_spr), -1000);

    m_loadingContainer->addEventListener("update-tab-ui"_spr, alpha::editor_tabs::Tab::UpdateTabUIEvent(m_searchTab), [this] (EditButtonBar* node) {
        m_loadingContainer->setPosition(node->getContentSize() / 2.f);
    });

    addEventListener("switch-tab", alpha::editor_tabs::Tab::SwitchTabEvent(m_searchTab), [this, editor] (bool show) {
        if (!m_searchField) return;

        if (show && !m_searchField->getParent()) {
            #ifndef GEODE_IS_MOBILE
            if (m_loadedCMIs) {
                m_searchField->focus();
            }
            #endif
            editor->addChild(m_searchField);

            if (LiveColors::isEnabled()) {
                LiveColors::get()->showMenu(false);
            }
        }
        else {
            m_searchField->unfocus();
            m_searchField->removeFromParent();

            if (LiveColors::isEnabled()) {
                LiveColors::get()->showMenu(true);
            }
        }
        if (show && !m_initialLoaded) {
            loadTab();
        }
    });

    addEventListener("switch-tab-keybind", KeybindSettingPressedEvent(Mod::get(), "ObjectSearch-keybind"), [this, editor] (Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (!down || repeat) return;
        if (editor->m_editorLayer->m_playbackMode == PlaybackMode::Playing) return;

        auto mode = alpha::editor_tabs::getMode(alpha::editor_tabs::Build);
        if (!mode) return;

        mode->show();
        alpha::editor_tabs::switchMode(mode);

        mode->switchTab("all-objects"_spr);
    });

    addEventListener("ui-scale", UIScaleUpdated(), [this, editor] (float scale, bool scaleToolbars) {
        auto winSize = CCDirector::get()->getWinSize();

        if (m_searchField) {
            m_searchField->setScale(0.6f * scale);
        }
    });

    for (const auto& tab : alpha::editor_tabs::getAllCreateObjects()) {
        m_itemCount += tab.size();
    }

    float toolbarScale = UIScaling::getToolbarScale();
    auto size = alpha::editor_tabs::EditorTab::getAvailableSize();
    size.width /= toolbarScale;

    m_searchField->setScale(0.6f * toolbarScale);
    
    m_searchBar->setContentSize(size);
    m_searchBar->setScale(toolbarScale);
    if (StatusBar::isEnabled()) {
        m_searchBar->setPositionY(StatusBar::get()->m_toolbarOffset);
    }

    editor->schedule(schedule_selector(OSEditorUI::setupNextTab));
}

void ObjectSearch::loadTab() {
    if (!m_loadedCMIs) return;

    auto arr = m_searchField->generateItemArrayForSearch("");
    
    auto cols = GameManager::get()->getIntGameVariable(GameVar::EditorButtonsPerRow);
    auto rows = GameManager::get()->getIntGameVariable(GameVar::EditorButtonRows);

    m_searchBar->loadFromItems(arr, cols, rows, false);
    m_initialLoaded = true;

    float toolbarOffset = 0.f;
    if (StatusBar::isEnabled()) {
        toolbarOffset = StatusBar::get()->m_toolbarOffset;
    }

    m_loadingContainer->removeFromParent();
    m_searchBar->setPositionY(toolbarOffset);
}

void OSEditorUI::setupNextTab(float dt) {
    auto allTabs = alpha::editor_tabs::getAllCreateObjects();
    auto objectSearch = ObjectSearch::get();

    if (objectSearch->m_tabIndex >= allTabs.size()) {
        unschedule(schedule_selector(OSEditorUI::setupNextTab));
        objectSearch->m_loadedCMIs = true;
        objectSearch->m_searchField->setVisible(true);

        if (objectSearch->m_searchBar->isVisible()) {
            ObjectSearch::get()->loadTab();
        }
        return;
    }

    auto tab = alpha::editor_tabs::getAllCreateObjects()[objectSearch->m_tabIndex];

    int count = 0;
    for (int i = objectSearch->m_itemIndex; i < tab.size(); i++) {
        if (count == 250) return;
        auto& obj = tab[i];

        auto newItem = tinker::ui::LazyCreateMenuItem::create(obj.id, obj.background, this, menu_selector(EditorUI::onCreateButton));
        ObjectIDDisplay::AddObjectIDLabelEvent().send(newItem);

        objectSearch->m_items[obj.id] = tinker::ui::SearchField::ItemInformation{newItem, obj.id, static_cast<int>(objectSearch->m_tabIndex)};
        objectSearch->m_orderedItems.push_back(&objectSearch->m_items[obj.id]);

        objectSearch->m_itemIndex++;
        count++;
        objectSearch->m_itemProgress++;
    }

    objectSearch->m_itemIndex = 0;
    objectSearch->m_tabIndex++;

    auto progress = static_cast<unsigned int>((objectSearch->m_itemProgress / static_cast<float>(objectSearch->m_itemCount)) * 100.f);

    objectSearch->m_progressBar->updateProgress(progress);
    objectSearch->m_progressLabel->setText(fmt::format("Progress: {}%", progress));
}

void OSEditorUI::onPause(CCObject* sender) {
    ObjectSearch::get()->m_searchField->unfocus();
    EditorUI::onPause(sender);
}

void OSEditorUI::updateCreateMenu(bool selectTab) {
    EditorUI::updateCreateMenu(selectTab);

    auto mode = alpha::editor_tabs::getMode(alpha::editor_tabs::Build);
    if (!mode) return;

    auto tab = mode->getTab("all-objects"_spr);
    if (!tab) return;

    auto node = tab->getNode();
    if (!node) return;

    auto allObjectsBar = static_cast<EditButtonBar*>(node);
    if (!allObjectsBar) return;
        
    for (auto item : node->getItems()->asExt<CCNode>()) {
        auto cmi = typeinfo_cast<CreateMenuItem*>(item);
        if (!cmi) continue;

        auto buttonSprite = cmi->getChildByType<ButtonSprite*>(0);

        if (cmi->m_objectID == m_selectedObjectIndex) {
            buttonSprite->m_subBGSprite->setColor({127, 127, 127});
        }
        else {
            buttonSprite->m_subBGSprite->setColor({255, 255, 255});
        }
    }
}