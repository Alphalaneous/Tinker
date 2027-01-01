#include "modules/RotationControl.hpp"
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <alphalaneous.editortab_api/API.hpp>

using namespace geode::prelude;

bool RotationControl::onSettingChanged(std::string_view key, const matjson::Value& value) {
    auto state = value.asBool().unwrapOrDefault();

    if (key == "use-refresh-button") {
        m_rotationXYControls->updateUI(state);
        return true;
    }
    if (key == "show-controls") {
        m_rotationXYControls->updateUI(state);
        return true;
    }
    if (key == "follow-ui-scale") {
        float controlScale = RotationControl::getSetting<float, "control-scale">();

        m_rotationXYControls->updateScale(state, controlScale);
        return true;
    }
    if (key == "scroll-inputs") {
        return true;
    }
    if (key == "control-scale") {
        bool followUIScale = RotationControl::getSetting<bool, "follow-ui-scale">();
        float controlScale = value.asFloat().unwrapOrDefault();

        m_rotationXYControls->updateScale(followUIScale, controlScale);
        return true;
    }
    if (key == "high-precision-inputs") {
        return true;
    }

    return false;
}

void RotationControl::onEditor() {
    auto mode = alpha::editor_tabs::getMode(alpha::editor_tabs::Edit);
    if (!mode) return;

    auto tab = mode->getTab("edit");
    if (!tab) return;

    auto node = tab->getNode();
    if (!node) return;

    auto editorUI = static_cast<RCEditorUI*>(getEditor());

    m_rotationXYControlsButton = alpha::editor_tabs::createEditButton(CCSprite::create("rotate-xy.png"_spr), 1, [this, editorUI] (auto sender) {
        editorUI->activateRotationXYControl();
    });
    m_rotationXYControlsButton->setID("rotation-xy-toggle"_spr);

    auto warp = node->findItemByID("warp-button");

    node->insertItemAfter(m_rotationXYControlsButton, warp);

    m_rotationXYControls = XYRotationControl::create();
    m_rotationXYControls->setVisible(false);

    editorUI->m_editorLayer->m_objectLayer->addChild(m_rotationXYControls);

    addEventListener(ObjectMovedEvent(), [editorUI] {
        if (!editorUI->m_selectedObject && (editorUI->m_selectedObjects && editorUI->m_selectedObjects->count() == 0)) {
            editorUI->deactivateRotationXYControl();
        }
    });

    addEventListener("show-controls-keybind", KeybindSettingPressedEvent(Mod::get(), "RotationControl-show-controls"), [this, editorUI] (Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (down && !repeat) {
            if (m_rotationXYControls->isVisible()) {
                editorUI->deactivateRotationXYControl();
            }
            else {
                editorUI->activateRotationXYControl();
            }
        }
    });
}

int RotationControl::getPrecision() {
    return m_rotationXYControls->getPrecision();
}

void RotationControl::resetModifiers() {
    auto editorUI = static_cast<RCEditorUI*>(getEditor());
    editorUI->resetModifiers();
}

void RCEditorUI::resetModifiers() {
    auto module = RotationControl::get();
    module->m_rotationXYControls->handleModifier(geode::KeyboardModifier{});
}

void RCEditorUI::activateRotationXYControl() {
    auto module = RotationControl::get();

    if (m_selectedObjects->count() == 0 && !m_selectedObject) return;

    deactivateTransformControl();
    deactivateScaleControl();
    deactivateRotationControl();
    
    if (module->m_rotationXYControls->isVisible()) {
        deactivateRotationXYControl();
        return;
    }

    if (module->m_rotationXYControls->isVisible() && !m_canActivateControls) return;

    if (m_selectedObject) {
        if (m_selectedObject->m_objectType == GameObjectType::Solid) return;
    }
    if (m_selectedObjects) {
        for (auto obj : m_selectedObjects->asExt<GameObject>()) {
            if (obj->m_objectType == GameObjectType::Solid) return;
        }
    }

    GameManager::get()->setGameVariable(GameVar::EnableRotate, false);
    auto sprite = static_cast<ButtonSprite*>(m_rotateBtn->getNormalImage());
    sprite->updateBGImage("GJ_button_01.png");

    m_canActivateControls = false;
    
    if (module->m_rotationXYControlsButton) {
        auto btnSprite = module->m_rotationXYControlsButton->getChildByType<ButtonSprite>();
        if (btnSprite) btnSprite->setColor({166, 166, 166});
    }

    m_pivotPoint = getSelectionCenter();
    
    module->m_rotationXYControls->setPosition(m_pivotPoint);
    module->m_rotationXYControls->setScale(1.f / m_editorLayer->m_objectLayer->getScale());
    module->m_rotationXYControls->setVisible(true);

    updateRotationXYControl();
}

void RCEditorUI::deactivateRotationXYControl() {
    auto module = RotationControl::get();
    if (!module->m_rotationXYControls) return;
    
    if (module->m_rotationXYControls->isVisible()) {
        module->m_rotationXYControls->setVisible(false);
        module->m_rotationXYControls->unfocus();
    }
    if (module->m_rotationXYControlsButton) {
        auto btnSprite = module->m_rotationXYControlsButton->getChildByType<ButtonSprite>(0);
        if (btnSprite) btnSprite->setColor({255, 255, 255});
    }
}

void RCEditorUI::updateRotationXYControl() {
    auto module = RotationControl::get();
    if (!module->m_rotationXYControls->isVisible()) return;

    auto control = module->m_rotationXYControls;
    control->loadValues(m_selectedObject, m_selectedObjects, m_objectEditorStates);
}

void RCEditorUI::updateTransformControl() {
    EditorUI::updateTransformControl();
    updateRotationXYControl();
}

CCPoint RCEditorUI::getSelectionCenter() {
    CCPoint position{};

    if (m_selectedObject) {
        position = m_selectedObject->getPosition();
    }
    else if (m_selectedObjects && m_selectedObjects->count() != 0) {
        position = getGroupCenter(m_selectedObjects, false);
    }

    return position;
}

void RCEditorUI::updateButtons() {
    EditorUI::updateButtons();
    auto module = RotationControl::get();

    if (module->m_rotationXYControls) {
        module->m_rotationXYControls->setPosition(getSelectionCenter());

        if (!m_selectedObject && (m_selectedObjects && m_selectedObjects->count() == 0)) {
            deactivateRotationXYControl();
        }
    }
}

void RCEditorUI::activateScaleControl(CCObject* sender) {
    deactivateRotationXYControl();
    EditorUI::activateScaleControl(sender);
}

void RCEditorUI::activateTransformControl(CCObject* sender) {
    deactivateRotationXYControl();
    EditorUI::activateTransformControl(sender);
}

void RCEditorUI::activateRotationControl(CCObject* sender) {
    deactivateRotationXYControl();
    EditorUI::activateRotationControl(sender);
}

void RCEditorUI::selectAllWithDirection(bool left) {
    EditorUI::selectAllWithDirection(left);
    deactivateRotationXYControl();
}

void RCEditorUI::deleteSmartBlocksFromObjects(CCArray* objects) {
    EditorUI::deleteSmartBlocksFromObjects(objects);
    deactivateRotationXYControl();
}

void RCEditorUI::deselectAll() {
    EditorUI::deselectAll();
    deactivateRotationXYControl();
}

void RCLevelEditorLayer::undoLastAction() {
    LevelEditorLayer::undoLastAction();
    static_cast<RCEditorUI*>(m_editorUI)->updateRotationXYControl();
}

void RCLevelEditorLayer::redoLastAction() {
    LevelEditorLayer::redoLastAction();
    static_cast<RCEditorUI*>(m_editorUI)->updateRotationXYControl();

}