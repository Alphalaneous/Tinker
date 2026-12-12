#include "modules/fixes/EditorTouchFix.hpp"

using namespace geode::prelude;

bool EditorTouchFix::onToggled(bool state) {
    return true;
}

bool ETFEditorUI::ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    auto ret = EditorUI::ccTouchBegan(touch, event);
    m_fields->m_touches.insert(touch);
    return ret;
}

void ETFEditorUI::ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
    EditorUI::ccTouchMoved(touch, event);
    m_fields->m_touches.insert(touch);
}

void ETFEditorUI::onPlaytest(cocos2d::CCObject* sender) {
    auto fields = m_fields.self();
    for (const auto& touch : fields->m_touches) {
        ccTouchCancelled(touch, nullptr);
    }

    m_swipeActive = false;
    m_swipeSelected = false;
    m_swipeModeTriggered = false;
    m_continueSwipe = false;
    m_touchID = -1;
    m_swipePosition = CCPoint{};
    m_swipeStart = CCPoint{};
    m_swipeEnd = CCPoint{};
    m_unkPoint300 = CCPoint{};
    m_unk31c = false;
    m_isDraggingCamera = false;
    m_unk2fc = -1;

    fields->m_touches.clear();

    EditorUI::onPlaytest(sender);
}
