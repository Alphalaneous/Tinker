#pragma once

#include "module/Module.hpp"
#include <Geode/modify/EditorUI.hpp>
#include "nodes/SearchField.hpp"
#include <alphalaneous.editortab_api/API.hpp>

class $module(ObjectSearch) {
    bool onToggled(bool state);
    bool onSettingChanged(std::string_view key, const matjson::Value& value);

    void onEditor();
    void loadTab();

    std::unordered_map<unsigned int, tinker::ui::SearchField::ItemInformation> m_items{};
    std::vector<tinker::ui::SearchField::ItemInformation*> m_orderedItems{};

    alpha::editor_tabs::EditorTab* m_searchBar = nullptr;
    alpha::editor_tabs::Tab* m_searchTab = nullptr;
    geode::Ref<tinker::ui::SearchField> m_searchField = nullptr;
    geode::Ref<cocos2d::CCNode> m_loadingContainer = nullptr;
    geode::ProgressBar* m_progressBar = nullptr;
    geode::Label* m_progressLabel = nullptr;

    bool m_initialLoaded = false;
    bool m_loadedCMIs = false;
    unsigned int m_tabIndex = 0;
    unsigned int m_itemIndex = 0;

    unsigned int m_itemCount = 0;
    unsigned int m_itemProgress = 0;
};

class $modify(OSEditorUI, EditorUI) {
    $registerHooks(ObjectSearch)

    void setupNextTab(float dt);
    void updateCreateMenu(bool selectTab);
    void onPause(cocos2d::CCObject* sender);
};