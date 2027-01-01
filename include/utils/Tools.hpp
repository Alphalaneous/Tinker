#pragma once

#include "Geode/cocos/menu_nodes/CCMenuItem.h"
#include <Geode/binding/EnhancedGameObject.hpp>
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <Geode/cocos/base_nodes/CCNode.h>

namespace tinker::utils::tools {

inline void construct(...) {}
    
void construct(cocos2d::CCObject* object);
void construct(cocos2d::CCComponentContainer* componentContainer, cocos2d::CCNode* node);
void construct(cocos2d::CCNode* node);
void construct(cocos2d::CCNodeRGBA* node);
void construct(cocos2d::CCMenuItem* node);
void construct(CCMenuItemSpriteExtra* node);

void construct(cocos2d::CCSprite* node);
void construct(CCSpritePlus* node);
void construct(GameObject* node);
void construct(EnhancedGameObject* node);
void construct(EffectGameObject* node);
void construct(EnterEffectObject* node);
void construct(TeleportPortalObject* node);
void construct(CountTriggerGameObject* node);
void construct(RingObject* node);
void construct(DashRingObject* node);
void construct(CameraTriggerGameObject* node);
void construct(ParticleGameObject* node);
void construct(TransformTriggerGameObject* node);
void construct(RotateGameplayGameObject* node);
void construct(GradientTriggerObject* node);
void construct(ShaderGameObject* node);
void construct(KeyframeGameObject* node);
void construct(KeyframeAnimTriggerObject* node);
void construct(SFXTriggerGameObject* node);
void construct(SpawnParticleGameObject* node);
void construct(TimerTriggerGameObject* node);
void construct(ItemTriggerGameObject* node);
void construct(AudioLineGuideGameObject* node);
void construct(AdvancedFollowTriggerObject* node);
void construct(AdvancedFollowEditObject* node);


template <typename F>
struct ScopeExit {
    F fn;
    ~ScopeExit() { fn(); }
};
template <typename F>
ScopeExit(F) -> ScopeExit<F>;

}