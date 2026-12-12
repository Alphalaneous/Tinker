#include "modules/fixes/FixExpandingCircleSize.hpp"

using namespace geode::prelude;

bool FixExpandingCircleSize::onToggled(bool state) {
    return true;
}

void FECSEnhancedGameObject::updateSyncedAnimation(float totalTime, int frameIndex) {
    EnhancedGameObject::updateSyncedAnimation(totalTime, frameIndex);
    
    auto editor = LevelEditorLayer::get();
    if (!editor) return;

    bool noAnimation = m_animateOnTrigger;
    if (!editor->m_previewAnimations) {
        noAnimation = true;
    }

    if (!noAnimation || (m_objectID != 1839 && m_objectID != 1840 && m_objectID != 1841 && m_objectID != 1842)) {
        return;
    }

    for (auto child : getChildrenExt<CCSprite>()) {
        child->setScale(1.f);
        child->setOpacity(255);
    }
}