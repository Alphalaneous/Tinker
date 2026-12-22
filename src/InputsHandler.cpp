#include "InputsHandler.hpp"
#include "Events.hpp"
#include "alphalaneous.alphas-ui-pack/Utils.hpp"
#include "modules/BetterSelect.hpp"
#include "modules/CanvasRotate.hpp"
#include "modules/ScrollableObjects.hpp"
#include "modules/Gizmos/Gizmos.hpp"
#include <alphalaneous.alphas_geode_utils/ObjectModify.hpp>
#include <alphalaneous.alphas-ui-pack/API.hpp>
#include <alphalaneous.editortab_api/API.hpp>
#include <alphalaneous.editor-touch-api/API.hpp>
#include <geode.devtools/API.hpp>
#include "utils/Mod.hpp"
#include "utils/UI.hpp"
#include "utils/Settings.hpp"
#include "MainHooks.hpp"

using namespace geode::prelude;

using namespace alpha::prelude;

#ifdef GEODE_IS_MOBILE
void InputAppDelegate::applicationDidEnterBackground() {
    auto editor = InputEditorUI::get();
    if (!editor) {
        AppDelegate::applicationDidEnterBackground();
        return;
    }

    LostFocusEvent().send();
    AppDelegate::applicationDidEnterBackground();
}
#endif

InputEditorUI* InputEditorUI::get() {
    return modify_cast<InputEditorUI*>(MainEditorUI::get());
}

bool InputEditorUI::init(LevelEditorLayer* editorLayer) {
    if (!EditorUI::init(editorLayer)) return false;
    
    auto fields = m_fields.self();

    addEventListener(ScrollWheelEvent(), [this, fields](double x, double y) {
        fields->m_scroll = CCPoint{static_cast<float>(x), static_cast<float>(y)};
    });

    addEventListener(KeyboardInputEvent(enumKeyCodes::KEY_LeftShift), [this] (KeyboardInputData& data) {
        if (!m_swipeEnabled && data.action == KeyboardInputData::Action::Release && tinker::utils::settings::get<bool, "stop-swipe-on-shift-release">()) {
            m_swipeActive = false;
        }
    });
    
    addEventListener(KeyboardInputEvent(enumKeyCodes::KEY_RightShift), [this] (KeyboardInputData& data) {
        if (!m_swipeEnabled && data.action == KeyboardInputData::Action::Release && tinker::utils::settings::get<bool, "stop-swipe-on-shift-release">()) {
            m_swipeActive = false;
        }
    });

    if (!std::isfinite(editorLayer->m_objectLayer->getPosition().x) || !std::isfinite(editorLayer->m_objectLayer->getPosition().y) || editorLayer->m_level->m_lastBuildSave->count() == 0) {
        editorLayer->m_objectLayer->setPosition({130, tinker::utils::ui::getToolbarHeight() / 2.f});
    }

    addEventListener(alpha::editor_touch::events::MovePinchGesture(), [this] (cocos2d::CCTouch*& touch) {
        auto previousMid = (m_unkPoint300 + m_unkPoint308) / 2.f;
        auto point = touch->getLocation();

        if (touch->getID() == m_touchID) {
            m_unkPoint300 = point;
        }
        else if (touch->getID() == m_unk2fc) {
            m_unkPoint308 = point;
        }

        auto mid = (m_unkPoint300 + m_unkPoint308) / 2.f;

        auto objectLayer = m_editorLayer->m_objectLayer;
        objectLayer->setPosition(objectLayer->getPosition() + (mid - previousMid));

        float distance = m_unkPoint300.getDistance(m_unkPoint308);

        if (!m_unk31d) {
            if (distance <= 1.f || std::abs(distance - m_unk310) < m_unk314) {
                constrainGameLayerPosition(-100.f, -100.f);
                updateSlider();
                return ListenerResult::Stop;
            }

            m_unk31d = true;
            m_unk310 = distance;
        }

        float zoomMin = tinker::utils::settings::get<float, "zoom-minimum">();
        float zoomMax = tinker::utils::settings::get<float, "zoom-maximum">();

        float zoom = distance / m_unk310 * m_unk318;
        zoom = std::clamp(zoom, zoomMin, zoomMax);

        if (std::abs(zoom - 1.f) <= 0.02f) zoom = 1.f;

        updateZoom(zoom, mid);

        if (CanvasRotate::isEnabled()) {
            auto canvasRotate = CanvasRotate::get();
            if (!m_unk31d || !canvasRotate->getSetting<bool, "pinch-to-rotate">()) {
                return ListenerResult::Stop;
            }

            auto diff = m_unkPoint308 - m_unkPoint300;
            auto angle = std::atan2(diff.y, diff.x);
            auto delta = angle - canvasRotate->m_lastPinchAngle;
            canvasRotate->m_lastPinchAngle = angle;

            while (delta > M_PI) {
                delta -= 2.f * M_PI;
            }

            while (delta < -M_PI) {
                delta += 2.f * M_PI;
            }

            canvasRotate->updateCanvasRotation(CC_RADIANS_TO_DEGREES(delta));
        }

        return ListenerResult::Stop;
    }, -1);

    return true;
}

bool InputEditorUI::handleAction(int action, bool down, double timestamp) {
    if (down && m_editorLayer->m_playbackMode == PlaybackMode::Playing) {
        switch (action) {
            case 10010: {
                if (tinker::utils::settings::get<bool, "Keybinds-enable-restart-keybind">()) {
                    onStopPlaytest(nullptr);
                    onPlaytest(nullptr);
                    return true;
                }
                break;
            }
            default: break;
        }
    }

    return EditorUI::handleAction(action, down, timestamp);
}

CCMenuItemSpriteExtra* InputEditorUI::getEditButtonByTag(int tag) {
    return static_cast<CCMenuItemSpriteExtra*>(m_editButtonDict->objectForKey(numToString(tag)));
}

void InputEditorUI::addTextInput(TextInput* input) {
    if (!input) return;

    input->addOnEnterCallback([input] {
        InputEditorUI::get()->m_fields->m_textInputs.insert(input);
    });
    input->addOnExitCallback([input] {
        InputEditorUI::get()->m_fields->m_textInputs.erase(input);
    });
}

void InputEditorUI::cancelAllTextInputs() {
    for (auto input : m_fields->m_allTextInputs) {
        input->onClickTrackNode(false);
    }
}

#ifdef GEODE_IS_MACOS
#include "utils/MacUtils.hpp"
#endif

CCPoint InputEditorUI::getRealMousePos() {
    #ifdef GEODE_IS_WINDOWS
    auto director = CCDirector::get();
    auto gl = CCEGLView::get();

    auto winSize = director->getWinSize();
    auto frameSize = gl->getFrameSize();
    auto mouse = gl->getMousePosition() / frameSize;

    return CCPoint{mouse.x, 1.f - mouse.y} * winSize;
#elif defined(GEODE_IS_MACOS)
    return tinker::utils::getRealMousePos();
#else
    return CCPoint{0, 0};
#endif
}

bool InputEditorUI::isInDevtools() {
    return getMousePos() == getRealMousePos() && devtools::isOpen();
}

void InputEditorUI::addActiveAlert(CCNode* alert) {
    auto fields = m_fields.self();

    if (fields->m_activeAlerts.empty()) {
        AlertsActiveEvent().send();
    }

    fields->m_activeAlerts.insert(alert);
}

void InputEditorUI::removeActiveAlert(CCNode* alert) {
    auto fields = m_fields.self();

    fields->m_activeAlerts.erase(alert);
}

void InputEditorUI::addActiveInput(CCTextInputNode* input) {
    auto fields = m_fields.self();

    fields->m_allTextInputs.insert(input);
}

void InputEditorUI::removeActiveInput(CCTextInputNode* input) {
    auto fields = m_fields.self();

    fields->m_allTextInputs.erase(input);
}

void InputEditorUI::addActiveInput(geode::TextInput* input) {
    auto fields = m_fields.self();

    fields->m_allGeodeTextInputs.insert(input);
}

void InputEditorUI::removeActiveInput(geode::TextInput* input) {
    auto fields = m_fields.self();

    fields->m_allGeodeTextInputs.erase(input);
}

bool InputEditorUI::scrollWheel(float y, float x) {
    auto fields = m_fields.self();

    #ifndef GEODE_IS_MACOS
    x = fields->m_scroll.x * 12.f;
    #endif

    auto mousePos = getMousePos();

    if (m_editorLayer->m_playbackMode == PlaybackMode::Playing) return false;

    if (CCScene::get()->getChildByType<EditorPauseLayer>(0)) {
        return false;
    }

    for (auto alert : fields->m_activeAlerts) {
        if (alert && alert->getParentByType<CCScene>() && nodeIsVisible(alert)) {
            return false;
        }
    }

    if (isInDevtools()) {
        return false;
    }

    if (ScrollableObjects::isEnabled() && ScrollableObjects::get()->tryScroll(y)) {
        return true;
    }

    if (mousePos.y < tinker::utils::ui::getToolbarHeight()) {
        auto currentTab = alpha::editor_tabs::getCurrentTab();
        if (currentTab) {
            auto node = currentTab->getNode();
            if (node && node->getUserFlag("disable-editor-scroll"_spr)) {
                return false;
            }
        }
    }

    if (m_dpadMoveNode && nodeIsVisible(m_dpadMoveNode)) {
        auto scrollNode = m_dpadMoveNode->getChildByID("alphalaneous.editortab_api/edit-button-scroll-layer");
        if (scrollNode && isPointInsideNode(scrollNode, mousePos)) {
            return false;
        }
    }

    float scrollCount = y < 0.f ? 1.f : -1.f;
    if (CCKeyboardDispatcher::get()->getShiftKeyPressed()) {
        scrollCount /= 10.f;
    }
    else if (CCKeyboardDispatcher::get()->getControlKeyPressed()) {
        scrollCount *= 10.f;
    }

    for (auto input : fields->m_allTextInputs) {
        if (nodeIsVisible(input) && isPointInsideNode(input, mousePos)) {
            InputNodeScrolledEvent(input).send(scrollCount);
            return false;
        }
    }

    for (auto input : fields->m_allGeodeTextInputs) {
        if (nodeIsVisible(input) && isPointInsideNode(input, mousePos)) {
            TextInputScrolledEvent(input).send(scrollCount);
            return false;
        }
    }

    if (BetterSelect::isEnabled() && BetterSelect::get()->hoveringObjects()) {
        return false;
    }

    fields->m_swipeActive = m_swipeActive;
    if (fields->m_swipeActive) {
        fields->m_startSwipe = m_editorLayer->m_objectLayer->convertToNodeSpace(m_swipeStart);
    }

    bool smooth = tinker::utils::settings::get<bool, "smooth-scroll-enabled">();

    if (CCKeyboardDispatcher::get()->getControlKeyPressed()) {
        float zoomMin = tinker::utils::settings::get<float, "zoom-minimum">();
        float zoomMax = tinker::utils::settings::get<float, "zoom-maximum">();
        float zoomMultiplier = tinker::utils::settings::get<float, "zoom-multiplier">() / 12.f;
        bool zoomToCursor = tinker::utils::settings::get<bool, "zoom-to-cursor">();
        bool invertZoom = tinker::utils::settings::get<bool, "invert-zoom-scroll">();
        bool exponentialZoom = tinker::utils::settings::get<bool, "exponential-zoom">();

        if (smooth) {
            int dir = y > 0.f ? -1 : 1;
            if (invertZoom) dir *= -1;

            float sensitivity = GameManager::get()->m_scrollSensitivity;
            fields->m_zoomVelocity += sensitivity * (0.1f * zoomMultiplier) * dir;
        
            if (!fields->m_zoomDecayActive) {
                schedule(schedule_selector(InputEditorUI::updateZoomDecay));
                fields->m_zoomDecayActive = true;
            }
            return true;
        }
        else {
            unschedule(schedule_selector(InputEditorUI::updateZoomDecay));
            fields->m_zoomVelocity = 0.f;
            fields->m_zoomDecayActive = false;

            int dir = y > 0.f ? -1 : 1;
            if (invertZoom) dir *= -1;

            float zoom = 1.f;
            if (exponentialZoom) {
                float zoomFactor = 1.05f;

                zoom = m_editorLayer->m_objectLayer->getScale() * std::pow(zoomFactor, dir * zoomMultiplier);
                zoom = std::clamp(zoom, zoomMin, zoomMax);
            }
            else {
                zoom = m_editorLayer->m_objectLayer->getScale() + (0.1f * zoomMultiplier) * dir;
                zoom = std::clamp(std::round(zoom / 0.1f + 0.001f) * 0.1f, zoomMin, zoomMax);
            }

            if (zoomToCursor) {
                auto winSize = CCDirector::get()->getWinSize();
                auto rotatedMouse = tinker::utils::ui::rotatePointAroundPivot(mousePos, winSize / 2.f, m_editorLayer->m_gameState.m_cameraAngle);

                updateZoom(zoom, rotatedMouse);
            }
            else {
                updateZoom(zoom);
            }

            correctSwipe();
            return true;
        }
    }

    if (CCKeyboardDispatcher::get()->getShiftKeyPressed()) {
        std::swap(x, y);
        x *= -1;
    }

    if (tinker::utils::settings::get<bool, "invert-vertical-scroll">()) {
        y *= -1;
    }

    if (tinker::utils::settings::get<bool, "invert-horizontal-scroll">()) {
        x *= -1;
    }

    float multiplier = tinker::utils::settings::get<float, "scroll-multiplier">() / 12.f;
    x *= multiplier;
    y *= multiplier;

    if (smooth) {
        float sensitivity = GameManager::get()->m_scrollSensitivity;
        m_panVelocityX += sensitivity * x;
        m_panVelocityY += sensitivity * y;

        if (!m_panDecayActive) {
            schedule(schedule_selector(EditorUI::updatePanDecay));
            m_panDecayActive = true;
        }
    }
    else {
        unschedule(schedule_selector(EditorUI::updatePanDecay));
        m_panVelocityX = 0.f;
        m_panVelocityY = 0.f;
        m_panDecayActive = false;

        auto rotated = tinker::utils::ui::rotatePointAroundPivot({x, y}, {0.f, 0.f}, m_editorLayer->m_gameState.m_cameraAngle);

        moveGamelayer(rotated);
        updateSlider();

        correctSwipe();
    }

    return true;
}

void InputEditorUI::correctSwipe() {
    auto fields = m_fields.self();
    if (fields->m_swipeActive != m_swipeActive) {
        fields->m_swipeActive = m_swipeActive;

        if (fields->m_swipeActive) {
            fields->m_startSwipe = m_editorLayer->m_objectLayer->convertToNodeSpace(m_swipeStart);
        }
    }

    if (fields->m_swipeActive) {
        m_swipeStart = m_editorLayer->m_objectLayer->convertToWorldSpace(fields->m_startSwipe);
    }
}

void InputEditorUI::updatePanDecay(float dt) {
    auto fields = m_fields.self();

    float stepX = m_panVelocityX * dt * 15.f;
    float stepY = m_panVelocityY * dt * 15.f;

    m_panVelocityX -= stepX;
    m_panVelocityY -= stepY;

    if (std::abs(m_panVelocityX) < 0.1f) {
        stepX += m_panVelocityX;
        m_panVelocityX = 0.f;
    }
    if (std::abs(m_panVelocityY) < 0.1f) {
        stepY += m_panVelocityY;
        m_panVelocityY = 0.f;
    }

    auto rotated = tinker::utils::ui::rotatePointAroundPivot({stepX, stepY}, {0.f, 0.f}, m_editorLayer->m_gameState.m_cameraAngle);

    moveGamelayer(rotated);
    updateSlider();

    correctSwipe();

    if (m_panVelocityX == 0.f && m_panVelocityY == 0.f) {
        unschedule(schedule_selector(EditorUI::updatePanDecay));
        m_panDecayActive = false;
    }  
}

void InputEditorUI::updateZoomDecay(float dt) {
    auto fields = m_fields.self();
    
    float step = fields->m_zoomVelocity * dt * 15.f;

    fields->m_zoomVelocity -= step;

    if (std::abs(fields->m_zoomVelocity) < 0.01f) {
        fields->m_zoomVelocity = 0.f;
    }

    float zoomMin = tinker::utils::settings::get<float, "zoom-minimum">();
    float zoomMax = tinker::utils::settings::get<float, "zoom-maximum">();
    bool zoomToCursor = tinker::utils::settings::get<bool, "zoom-to-cursor">();
    bool exponentialZoom = tinker::utils::settings::get<bool, "exponential-zoom">();

    float zoom = 1.f;
    if (exponentialZoom) {
        float zoomFactor = 1.05f;
        float zoomSpeed = 10.f;

        zoom = m_editorLayer->m_objectLayer->getScale() * std::pow(zoomFactor, step * zoomSpeed);
    }
    else {
        zoom = m_editorLayer->m_objectLayer->getScale() + step;
    }

    zoom = std::clamp(zoom, zoomMin, zoomMax);

    if (zoomToCursor) {
        auto winSize = CCDirector::get()->getWinSize();
        auto mousePos = tinker::utils::ui::rotatePointAroundPivot(getMousePos(), winSize / 2.f, m_editorLayer->m_gameState.m_cameraAngle);

        updateZoom(zoom, mousePos);
    }
    else {
        updateZoom(zoom);
    }

    correctSwipe();

    if (fields->m_zoomVelocity == 0.f) {
        unschedule(schedule_selector(InputEditorUI::updateZoomDecay));
        fields->m_zoomDecayActive = false;
    }  
}

/*bool InputEditorUI::onTouchBegan(CCTouch* touch, geode::Function<bool(CCTouch* touch)> next) {
    auto fields = m_fields.self();
    
    if (CanvasRotate::isEnabled() && CanvasRotate::get()->isRotating()) {
        return false;
    }

    for (auto textInput : fields->m_textInputs) {
        if (nodeIsVisible(textInput) && isPointInsideNode(textInput, getTouchLocation(touch))) {
            return false;
        }
    }

    if (m_rotationTouchID == -1 && m_rotationControl && m_rotationControl->isVisible() && m_rotationControl->ccTouchBegan(touch, nullptr)) {
        m_rotationTouchID = touch->m_nId;
        return true;
    }

    if (m_scaleTouchID == -1 && m_scaleControl && m_scaleControl->isVisible() && m_scaleControl->ccTouchBegan(touch, nullptr)) {
        m_scaleTouchID = touch->m_nId;
        return true;
    }

    if (m_transformTouchID == -1 && m_transformControl && m_transformControl->isVisible() && m_transformControl->ccTouchBegan(touch, nullptr)) {
        m_transformTouchID = touch->m_nId;
        return true;
    }

    auto mainPos = getTouchLocation(touch);
    bool aboveToolbar = mainPos.y > tinker::utils::ui::getToolbarHeight();
    bool playing = m_editorLayer->m_playbackMode == PlaybackMode::Playing;

    if (aboveToolbar) {
        std::unordered_map<Gizmo*, std::set<CCTargetedTouchHandler*>> gizmoToHandlers{};
        std::map<ZLayer, std::vector<Gizmo*>> zLayerGizmos{};

        auto handlers = CCTouchDispatcher::get()->m_pTargetedHandlers->asExt<CCTargetedTouchHandler>();
        for (int i = handlers.size() - 1; i >= 0; i--) {
            auto node = typeinfo_cast<CCNode*>(handlers[i]->getDelegate());
            if (!node) continue;

            auto gizmo = node->getParentByType<Gizmo>();
            if (!gizmo) continue;

            if (gizmo->getOpacity() == 0) continue;
            if (playing && !gizmo->isInteractiveDuringPlaytest()) continue;

            gizmoToHandlers[gizmo].insert(handlers[i]);
            zLayerGizmos[gizmo->getObjectZLayer()].push_back(gizmo);
        }

        for (auto& [k, v] : zLayerGizmos) {
            std::sort(v.begin(), v.end(), [](Gizmo* a, Gizmo* b) {
                return a->getObjectZOrder() > b->getObjectZOrder(); 
            });
        }

        for (auto it = zLayerGizmos.rbegin(); it != zLayerGizmos.rend(); ++it) {
            for (auto gizmo : it->second) {
                if (m_editorLayer->validGroup(gizmo, false)) {
                    auto& handlers = gizmoToHandlers[gizmo];
                    for (auto handler : handlers) {
                        bool began = handler->getDelegate()->ccTouchBegan(touch, nullptr);
                        if (!began) continue;

                        if (handler->m_pClaimedTouches) {
                            handler->m_pClaimedTouches->addObject(touch);
                        }
                        fields->m_inGizmo = true;
                        fields->m_activeGizmoTouch = gizmo;
                        fields->m_touchedGizmoChild = static_cast<CCTargetedTouchDelegate*>(handler->getDelegate());
                        return true;
                    }
                }
            }
        }
    }

    if (!fields->m_blockPinching && tinker::utils::settings::get<bool, "pinch-to-zoom">()) {
        if (mainPos.y <= tinker::utils::ui::getToolbarHeight()) {
            if (!playing || m_playbackBtn->isVisible()) return false;

            m_editorLayer->m_uiLayer->ccTouchBegan(touch, nullptr);
            return true;
        }
        
        if (!playing && fields->m_touch1 && !fields->m_touch2) {
            stopActionByTag(123);
            
            auto firstPos = getTouchLocation(fields->m_touch1);
            auto secondPos = mainPos;

            fields->m_touchMidPoint = (firstPos + secondPos) / 2.f;
            fields->m_initialScale = std::max(m_editorLayer->m_objectLayer->getScale(), 0.01f);
            fields->m_initialDistance = std::max(firstPos.getDistance(secondPos), 0.01f);

            fields->m_touch2 = touch;

            if (CanvasRotate::isEnabled()) {
                fields->m_lastAngle = std::atan2(secondPos.y - firstPos.y, secondPos.x - firstPos.x);
            }

            fields->m_isPinching = true;
            m_swipeModeTriggered = false;
            m_isDraggingCamera = true;
            m_swipeSelected = false;
            m_swipeActive = false;

            return true;
        }
        else if (!fields->m_touch1 && next(touch)) {
            fields->m_touch1 = touch;
            return true;
        }
    }

    return next(touch);
}*/

bool InputEditorUI::tryCancelGizmo(CCTouch* touch) {
    auto fields = m_fields.self();
    if (!m_editorLayer->validGroup(fields->m_activeGizmoTouch, false)) {
        fields->m_touchedGizmoChild->ccTouchCancelled(touch, nullptr);
        fields->m_touchedGizmoChild = nullptr;
        fields->m_activeGizmoTouch = nullptr;
        fields->m_inGizmo = false;
        return true;
    }
    return false;
}

/*void InputEditorUI::onTouchMoved(CCTouch* touch, geode::Function<void(CCTouch* touch)> next) {
    auto fields = m_fields.self();

    if (fields->m_inGizmo) {
        if (tryCancelGizmo(touch)) return;
        fields->m_touchedGizmoChild->ccTouchMoved(touch, nullptr);
        return;
    }

    if (!fields->m_blockPinching && tinker::utils::settings::get<bool, "pinch-to-zoom">()) {
        if (m_editorLayer->m_playbackMode == PlaybackMode::Playing) {
            fields->m_touch1 = nullptr;
            fields->m_touch2 = nullptr;
            fields->m_isPinching = false;
            fields->m_lastAngle = 0;
        }
        if (m_editorLayer->m_playbackMode != PlaybackMode::Playing && fields->m_touch1 && fields->m_touch2) {
            auto layer = m_editorLayer->m_objectLayer;
            stopActionByTag(123);

            auto firstPos = getTouchLocation(fields->m_touch1);
            auto secondPos = getTouchLocation(fields->m_touch2);

            auto center = (firstPos + secondPos) / 2.f;
            auto distNow = std::max(firstPos.getDistance(secondPos), 0.01f);

            if (std::abs(distNow) >= 20.f) {
                auto mult = fields->m_initialDistance / distNow;

                auto zoom = std::clamp(fields->m_initialScale / mult, tinker::utils::settings::get<float, "zoom-minimum">(), tinker::utils::settings::get<float, "zoom-maximum">());

                auto midPos = tinker::utils::ui::rotatePointAroundPivot(fields->m_touchMidPoint, CCDirector::get()->getWinSize() / 2.f, m_editorLayer->m_gameState.m_cameraAngle);
                auto prevPos = layer->convertToNodeSpace(midPos);
            
                updateZoom(zoom);

                auto newPos = layer->convertToWorldSpace(prevPos);
                layer->setPosition(layer->getPosition() + midPos - newPos);

                fields->m_touchMidPoint = center;
                m_isDraggingCamera = true;
                
                if (CanvasRotate::isEnabled() && CanvasRotate::getSetting<bool, "pinch-to-rotate">()) {
                    auto diff = getTouchLocation(fields->m_touch2) - getTouchLocation(fields->m_touch1);
                    auto angle = std::atan2(diff.y, diff.x);
                    auto delta = angle - fields->m_lastAngle;

                    while (delta > M_PI) {
                        delta -= 2.f * M_PI;
                    }

                    while (delta < -M_PI) {
                        delta += 2.f * M_PI;
                    }

                    fields->m_lastAngle = angle;
                    CanvasRotate::get()->m_rotationNode->updateCanvasRotation(CC_RADIANS_TO_DEGREES(delta));
                }
                return;
            }
        }
    }
    if (!fields->m_isPinching) {
        next(touch);
    }
}*/

/*void InputEditorUI::onTouchEnded(CCTouch* touch, geode::Function<void(CCTouch* touch)> next) {
    auto fields = m_fields.self();

    if (fields->m_inGizmo) {
        fields->m_touchedGizmoChild->ccTouchEnded(touch, nullptr);
        fields->m_inGizmo = false;
        fields->m_touchedGizmoChild = nullptr;
        fields->m_activeGizmoTouch = nullptr;
        return;
    }

    if (tinker::utils::settings::get<bool, "pinch-to-zoom">()) {
        if (fields->m_touch1 == touch) {
            fields->m_touch1 = fields->m_touch2;
            fields->m_touch2 = nullptr;
        }
        if (fields->m_touch2 == touch) {
            fields->m_touch2 = nullptr;
        }

        if (!fields->m_touch1 && !fields->m_touch2) {
            fields->m_isPinching = false;
        }
    }

    next(touch);
}

void InputEditorUI::onTouchCancelled(CCTouch* touch, geode::Function<void(CCTouch* touch)> next) {
    auto fields = m_fields.self();

    if (fields->m_inGizmo) {
        fields->m_touchedGizmoChild->ccTouchCancelled(touch, nullptr);
        fields->m_inGizmo = false;
        fields->m_touchedGizmoChild = nullptr;
        fields->m_activeGizmoTouch = nullptr;
        return;
    }

    onTouchEnded(touch, std::move(next));
}*/

void InputEditorUI::onPause(cocos2d::CCObject* sender) {
    if (!m_fields->m_blockPause) {
        EditorUI::onPause(sender);
    }
}

void InputEditorUI::blockPause() {
    m_fields->m_blockPause = true;
}

void InputEditorUI::unblockPause() {
    runAction(CallFuncExt::create([this] {
        m_fields->m_blockPause = false;
    }));
}

bool InputEditorUI::hasActiveAlerts() {
    return m_fields->m_activeAlerts.size() > 0;
}

void InputEditorPauseLayer::customSetup() {
    EditorPauseLayer::customSetup();
    if (!EditorUI::get() || getUserFlag("ignore"_spr)) return;

    InputEditorUI::get()->cancelAllTextInputs();

    addEventListener(KeybindSettingPressedEvent(Mod::get(), "Keybinds-exit-pause-menu"), [this] (Keybind const& keybind, bool down, bool repeat, double timestamp) {
        if (down && !repeat && !InputEditorUI::get()->hasActiveAlerts()) {
            auto ref = Ref(this);
            onResume(nullptr);
        }
    });

    addOnEnterCallback([] {
        if (auto editor = InputEditorUI::get()) {
            editor->blockPause();
        }
    });

    addOnExitCallback([] {
        if (auto editor = InputEditorUI::get()) {
            editor->unblockPause();
        }
    });
}

class $baseModify(InputCCTextInputNode, CCTextInputNode) {
    void modify() {
        if (!tinker::utils::mod::shouldLoadTinker()) return;

        addOnEnterCallback([this] {
            auto editor = InputEditorUI::get();
            if (editor) {
                editor->addActiveInput(this);
            }
        });

        addOnExitCallback([this] {
            auto editor = InputEditorUI::get();
            if (editor) {
                editor->removeActiveInput(this);
            }
        });
    }
};

class $baseModify(InputTextInput, geode::TextInput) {
    void modify() {
        if (!tinker::utils::mod::shouldLoadTinker()) return;

        addOnEnterCallback([this] {
            auto editor = InputEditorUI::get();
            if (editor) {
                editor->addActiveInput(this);
            }
        });

        addOnExitCallback([this] {
            auto editor = InputEditorUI::get();
            if (editor) {
                editor->removeActiveInput(this);
            }
        });
    }
};

class $baseModify(BlockingFLAlertLayer, FLAlertLayer) {
    void modify() {
        if (!tinker::utils::mod::shouldLoadTinker()) return;

        auto editor = InputEditorUI::get();
        if (!editor) return;

        if (typeinfo_cast<ColorSelectLiveOverlay*>(this) || typeinfo_cast<HSVLiveOverlay*>(this) || typeinfo_cast<EditorWindowPopup*>(this)) {
            return;
        }

        addOnEnterCallback([this] {
            auto editor = InputEditorUI::get();
            if (editor) {
                editor->addActiveAlert(this);
            }
        });

        addOnExitCallback([this] {
            auto editor = InputEditorUI::get();
            if (editor) {
                editor->removeActiveAlert(this);
            }
        });
    }
};

class $baseModify(BlockingGJDropDownLayer, GJDropDownLayer) {
    void modify() {
        if (!tinker::utils::mod::shouldLoadTinker()) return;

        auto editor = InputEditorUI::get();
        if (!editor) return;

        addOnEnterCallback([this] {
            auto editor = InputEditorUI::get();
            if (editor) {
                editor->addActiveAlert(this);
            }
        });

        addOnExitCallback([this] {
            auto editor = InputEditorUI::get();
            if (editor) {
                editor->removeActiveAlert(this);
            }
        });
    }
};