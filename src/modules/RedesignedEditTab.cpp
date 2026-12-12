#include "modules/RedesignedEditTab.hpp"
#include <alphalaneous.editortab_api/API.hpp>
#include <alphalaneous.alphas-ui-pack/nodes/MirrorNode.hpp>
#include "modules/RepeatingEditorButtons.hpp"
#include "modules/UIScaling.hpp"
#include "nodes/PageLayer.hpp"
#include "MainHooks.hpp"
#include <numeric>

using namespace geode::prelude;

namespace tinker::ui {

MovePad* MovePad::create(std::string label, int button, float scale, EditCommand command) {
    auto ret = new MovePad();
    if (ret->init(std::move(label), button, scale, command)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool MovePad::init(std::string label, int button, float scale, EditCommand command) {
    m_baseCommand = command;

    setAnchorPoint({0.5f, 0.5f});
    setID(fmt::format("{}-dpad"_spr, label));

    m_stepLabel = geode::Label::create(std::move(label), "bigFont.fnt");
    m_stepLabel->setScale(0.25f);
    m_stepLabel->setAnchorPoint({0.5f, 1.f});
    m_stepLabel->setID("step-label"_spr);

    if (command == static_cast<EditCommand>(33)) {
        m_stepLabel->setColor({255, 130, 220});
        m_stepLabel->setText("Custom");

        m_customSizeButton = geode::Button::createWithSpriteFrameName("GJ_optionsBtn02_001.png", [] (auto sender) {
            EditorUI::get()->toggleWindow(5);
        });
        m_customSizeButton->setScale(0.4f);
        m_customSizeButton->setID("custom-step-button"_spr);

        addChild(m_customSizeButton);

        updateCustomLabel();
    }

    addChild(m_stepLabel);

    auto createButton = [&] (ZStringView spr, std::string id, int command) {
        auto sprite = CCSprite::createWithSpriteFrameName(spr.c_str());

        auto size = sprite->getContentSize();
        float fit = std::min(32.f / size.width, 32.f / size.height);

        auto base = ButtonSprite::create(sprite, 32.f, 0, 32.f, fit * scale, true, "GJ_button_01.png", false, 40.f);

        auto btn = geode::Button::createWithNode(base, [command] (auto sender) {
            EditorUI::get()->moveObjectCall(static_cast<EditCommand>(command));
        });

        btn->setScale(0.5f);
        btn->setID(std::move(id));

        RepeatingEditorButtons::setRepeatable(btn, true);

        return btn;
    };

    auto commandInt = static_cast<int>(command);

    std::string btnStr = "";
    if (button != 1) {
        btnStr = numToString(button);
    }

    m_left = createButton(fmt::format("edit_leftBtn{}_001.png", btnStr), "left-button"_spr, commandInt);
    m_right = createButton(fmt::format("edit_rightBtn{}_001.png", btnStr), "right-button"_spr, commandInt + 1);
    m_up = createButton(fmt::format("edit_upBtn{}_001.png", btnStr), "up-button"_spr, commandInt + 2);
    m_down = createButton(fmt::format("edit_downBtn{}_001.png", btnStr), "down-button"_spr, commandInt + 3);

    addChild(m_left);
    addChild(m_right);
    addChild(m_up);
    addChild(m_down);

    m_initialized = true;

    setContentSize({64.f, 53.5f});

    return true;
}

void MovePad::setContentSize(const cocos2d::CCSize& size) {
    CCNode::setContentSize(size);
    if (!m_initialized) return;

    float labelGap = 2.f;

    m_stepLabel->setPosition({size.width / 2.f, size.height });

    m_left->setPosition({m_left->getScaledContentWidth() / 2.f, (size.height - m_stepLabel->getScaledContentHeight() - labelGap) / 2.f});
    m_right->setPosition({size.width - m_right->getScaledContentWidth() / 2.f, (size.height  - m_stepLabel->getScaledContentHeight() - labelGap) / 2.f});

    m_up->setPosition({size.width / 2.f, size.height  - m_up->getScaledContentHeight() / 2.f - m_stepLabel->getScaledContentHeight() - labelGap});
    m_down->setPosition({size.width / 2.f, m_down->getScaledContentHeight() / 2.f});

    if (m_customSizeButton) {
        m_customSizeButton->setPosition(size - m_customSizeButton->getScaledContentSize() / 2.f - CCSize{2.f, 2.f});
    }
}

void MovePad::updateCustomLabel() {
    auto moveStep = MainEditorUI::get()->m_customMoveStep;

    int precision = 1000;
    
    long long ia = std::llround(moveStep * precision);
    long long ib = std::llround(10 * precision);

    if (ib == 0) {
        m_stepLabel->setText("0");
        return;
    }

    auto gcd = std::gcd(ia, ib) / static_cast<float>(precision);

    auto n = moveStep / gcd;
    auto d = 10 / gcd;

    if (d < 0) {
        m_stepLabel->setText("0");
        return;
    }

    if (d == 1) {
        m_stepLabel->setText(fmt::format("{}", n));
        return;
    }

    if (n > d) {
        auto whole = static_cast<int>(n / d);
        auto mod = std::fmod(n, d);

        m_stepLabel->setText(fmt::format("{} {}/{}", whole, mod, d));
        return;
    }

    m_stepLabel->setText(fmt::format("{}/{}", n, d));
}

}

void RETEditorUI::updateDpadStepLabel() {
    EditorUI::updateDpadStepLabel();

    auto customPad = RedesignedEditTab::get()->m_customPad;
    if (!customPad) return;
    
    customPad->updateCustomLabel();
}

bool RedesignedEditTab::onToggled(bool state) {
    if (state) {
        onEditor();
        reloadButtons();
    }
    else {
        removeEventListener("resize-edit-tab");
        removeEventListener("resize-new-edit-tab");
        removeEventListener("reload-edit-tab");
        removeEventListener("setup-move-menu-tab");

        auto editMode = alpha::editor_tabs::getMode(alpha::editor_tabs::Edit);
        if (editMode) {
            auto editTab = editMode->getTab("edit");
            if (editTab) {
                editTab->setHidden(m_editTabHidden);

                float toolbarScale = UIScaling::getToolbarScale();
                auto size = alpha::editor_tabs::EditorTab::getAvailableSize();
                size.width /= toolbarScale;

                editTab->getNode()->setContentSize(size);
            }
        }

        m_newEditTab->removeSelf();
        m_newEditTab = nullptr;
    }

    return true;
}

void RedesignedEditTab::onEditor() {
    auto editor = getEditor();

    auto editMode = alpha::editor_tabs::getMode(alpha::editor_tabs::Edit);
    if (!editMode) return;

    auto redesignedTab = alpha::editor_tabs::EditorTab::create();
    m_newEditTab = editMode->createTab("redesigned-edit"_spr, redesignedTab, CCSprite::createWithSpriteFrameName("GJ_hammerIcon_001.png"), -999);

    auto dpadContainer = tinker::ui::PageLayer::create();
    dpadContainer->setAnchorPoint({0.5f, 1.f});
    dpadContainer->setPositionY(45.f);
    dpadContainer->setArrowScale(0.55f);
    dpadContainer->setPageButtonOffset(-5.5f);
    dpadContainer->setGap(10.f);
    dpadContainer->setID("dpad-container"_spr);

    dpadContainer->addChild(tinker::ui::MovePad::create("1/15", 1, 1.f, EditCommand::SmallLeft));
    dpadContainer->addChild(tinker::ui::MovePad::create("1", 2, 1.f, EditCommand::Left));
    dpadContainer->addChild(tinker::ui::MovePad::create("5", 3, 1.f, EditCommand::BigLeft));
    dpadContainer->addChild(tinker::ui::MovePad::create("1/30", 1, 0.6f, EditCommand::TinyLeft));
    dpadContainer->addChild(tinker::ui::MovePad::create("1/2", 5, 1.f, EditCommand::HalfLeft));
    dpadContainer->addChild(tinker::ui::MovePad::create("1/4", 5, 0.6f, static_cast<EditCommand>(21)));
    dpadContainer->addChild(tinker::ui::MovePad::create("1/8", 5, 0.45f, static_cast<EditCommand>(29)));
    dpadContainer->addChild(tinker::ui::MovePad::create("Pixel", 1, 0.45f, static_cast<EditCommand>(25)));
    
    m_customPad = tinker::ui::MovePad::create("custom", 1, 1.f, static_cast<EditCommand>(33));
    dpadContainer->addChild(m_customPad);

    redesignedTab->addChild(dpadContainer);

    auto editTab = editMode->getTab("edit");
    editTab->getNode()->setContentSize({90.f, 90.f});
    m_editTabHidden = editTab->isHidden();
    editTab->setHidden(true);

    addEventListener("resize-edit-tab", alpha::editor_tabs::Tab::UpdateTabSizeEvent(editTab), [] (alpha::editor_tabs::EditorTab* node, const cocos2d::CCSize& size) {
        node->setContentSize({90.f, 90.f});
    });

    m_buttons = tinker::ui::PageLayer::create();
    m_buttons->setAnchorPoint({0.5f, 0.f});
    m_buttons->setPositionY(-40.f);
    m_buttons->setArrowScale(0.5f);
    m_buttons->setGap(3.f);
    m_buttons->setID("buttons-container"_spr);

    addEventListener("resize-new-edit-tab", alpha::editor_tabs::Tab::UpdateTabSizeEvent(m_newEditTab), [this, dpadContainer] (alpha::editor_tabs::EditorTab* node, const cocos2d::CCSize& size) {
        dpadContainer->setContentSize({size.width - 16.f, 56.f});
        m_buttons->setContentSize({size.width - 20.f, 25.f});
        reloadButtons();
    });

    addEventListener("reload-edit-tab", alpha::editor_tabs::Tab::TabLoadedEvent(editTab), [this] (alpha::editor_tabs::EditorTab* tabNode) {
        reloadButtons();
    });

    addEventListener("setup-move-menu-tab", alpha::editor_tabs::SetupMoveMenuEvent(), [this] (alpha::editor_tabs::Tab* tab) {
        removeEventListener("reload-edit-tab");
        addEventListener("reload-edit-tab", alpha::editor_tabs::Tab::TabLoadedEvent(tab), [this] (alpha::editor_tabs::EditorTab* tabNode) {
            reloadButtons();
        });

        reloadButtons();
    });

    float toolbarScale = UIScaling::getToolbarScale();
    auto size = alpha::editor_tabs::EditorTab::getAvailableSize();
    size.width /= toolbarScale;

    redesignedTab->setContentSize(size);
    redesignedTab->setScale(toolbarScale);
    redesignedTab->addChild(m_buttons);
};

void RedesignedEditTab::reloadButtons() {
    auto editMode = alpha::editor_tabs::getMode(alpha::editor_tabs::Edit);
    if (!editMode) return;

    auto editTab = editMode->getTab("edit");
    if (!editTab) return;

    editTab->getNode()->setContentSize({90.f, 90.f});

    m_buttons->removeAllChildren();
    for (auto node : editTab->getNode()->getItems()->asExt<CCNode>()) {
        node->setScale(0.575f);

        auto mirror = alpha::ui::MirrorNode::create(node);
        mirror->setViewportSize(node->getScaledContentSize());

        auto btn = geode::Button::createWithNode(mirror, [nodeRef = WeakRef(node)] (geode::Button* sender) {
            auto node = nodeRef.lock();
            if (!node) return;

            auto item = typeinfo_cast<CCMenuItem*>(node.data());
            if (!item) return;

            item->activate();
        });

        btn->setID(fmt::format("{}-mirror"_spr, node->getID()));

        btn->addSelectCallback("select-edit-item"_spr, [nodeRef = WeakRef(node), btn]  {
            auto node = nodeRef.lock();
            if (!node) return;

            auto item = typeinfo_cast<CCMenuItem*>(node.data());
            if (!item) return;

            if (!item->isEnabled()) {
                struct _Button : public geode::Button {
                    void resetDefaults() {
                        geode::Button::resetDefaults();
                    }
                };

                static_cast<_Button*>(btn)->resetDefaults();
            }
        });

        btn->setScale(0.9f);

        btn->runAction(CallFuncExt::create([node, btn] {
            bool isRepeatable = RepeatingEditorButtons::isRepeatable(typeinfo_cast<CCMenuItemSpriteExtra*>(node));
            RepeatingEditorButtons::setRepeatable(btn, isRepeatable);
        }));

        m_buttons->addChild(btn);
    }

    editTab->getNode()->runAction(CallFuncExt::create([node = editTab->getNode()] {
        node->setContentSize({90.f, 90.f});
        for (auto node : node->getItems()->asExt<CCNode>()) {
            node->setScale(0.575f);

            auto item = typeinfo_cast<CCMenuItemSpriteExtra*>(node);
            if (item) {
                item->m_baseScale = 0.575f;
            }
        }
    }));
}