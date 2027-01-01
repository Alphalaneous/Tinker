#include "modules/PlaytestConfirmation.hpp"

using namespace geode::prelude;

bool PlaytestConfirmation::onToggled(bool state) {
    return true;
}

void PCEditorUI::onPlaytest(CCObject* sender) {
    if (m_editorLayer->m_playbackMode != PlaybackMode::Not) {
        return EditorUI::onPlaytest(sender);
    }
    if (auto node = typeinfo_cast<CCNode*>(sender)) {
        if (node->getUserFlag("start-pos-switcher"_spr)) {
            return EditorUI::onPlaytest(sender);
        }
    }
    auto module = PlaytestConfirmation::get();
    if (module->m_doPlaytest) {
        EditorUI::onPlaytest(sender);
        module->m_doPlaytest = false;
        return;
    }
    createQuickPopup("Playtest", "Are you sure you want to playtest?", "No", "Yes", [this, sender, module] (auto alert, bool pressed) {
        if (pressed) {
            module->m_doPlaytest = true;
            EditorUI::onPlaytest(sender);
        }
    });
}