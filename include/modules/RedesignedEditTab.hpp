#pragma once

#include "module/Module.hpp"
#include <Geode/modify/EditorUI.hpp>
#include "nodes/PageLayer.hpp"
#include <Geode/Enums.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/Label.hpp>
#include <alphalaneous.editortab_api/API.hpp>

namespace tinker::ui {

class MovePad : public cocos2d::CCNode {
public:
    static MovePad* create(std::string label, int button, float scale, EditCommand command);

    void setContentSize(const cocos2d::CCSize& size) override;
    void updateCustomLabel();

protected:
    bool init(std::string label, int button, float scale, EditCommand command);

    EditCommand m_baseCommand;

    geode::Button* m_up = nullptr;
    geode::Button* m_down = nullptr;
    geode::Button* m_left = nullptr;
    geode::Button* m_right = nullptr;

    geode::Button* m_customSizeButton = nullptr;

    geode::Label* m_stepLabel = nullptr;

    bool m_initialized = false;
};

}

class $module(RedesignedEditTab) {
    bool onToggled(bool state);
	void onEditor();

    void reloadButtons();

    tinker::ui::PageLayer* m_buttons = nullptr;
    tinker::ui::MovePad* m_customPad = nullptr;
    bool m_editTabHidden = false;

    alpha::editor_tabs::Tab* m_newEditTab = nullptr;
};

class $modify(RETEditorUI, EditorUI) {
    $registerHooks(RedesignedEditTab)

    void updateDpadStepLabel();
};