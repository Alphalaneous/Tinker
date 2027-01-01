#include "utils/Tools.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace tinker::utils::tools {

void construct(cocos2d::CCObject* object) {
    object->m_nLuaID = 0;
    object->m_uReference = 1;
    object->m_uAutoReleaseCount = 0;

    /*auto temp = new CCObject();
    object->m_uID = temp->m_uID;
    delete temp;*/
}

void construct(cocos2d::CCComponentContainer* componentContainer, cocos2d::CCNode* node) {
    componentContainer->m_pComponents = nullptr;
    componentContainer->m_pOwner = node;
}

void construct(cocos2d::CCNode* node) {
    construct(static_cast<CCObject*>(node));

    node->m_fRotationX = 0.f;
    node->m_fRotationY = 0.f;
    node->m_fScaleX = 1.f;
    node->m_fScaleY = 1.f;
    node->m_fVertexZ = 0.f;
    node->m_obPosition = CCPointZero;
    node->m_fSkewX = 0.f;
    node->m_fSkewY = 0.f;
    node->m_obAnchorPointInPoints = CCPointZero;
    node->m_obAnchorPoint = CCPointZero;
    node->m_obContentSize = CCSizeZero;
    node->m_sAdditionalTransform = CCAffineTransformMakeIdentity();
    node->m_pCamera = nullptr;
    node->m_pGrid = nullptr;
    node->m_nZOrder = 0;
    node->m_pChildren = nullptr;
    node->m_pParent = nullptr;
    node->m_nTag = kCCNodeTagInvalid;
    node->m_pUserData = nullptr;
    node->m_pUserObject = nullptr;
    node->m_pShaderProgram = nullptr;
    node->m_eGLServerState = ccGLServerState(0);
    node->m_uOrderOfArrival = 0;
    node->m_bRunning = false;
    node->m_bTransformDirty = true;
    node->m_bInverseDirty = true;
    node->m_bAdditionalTransformDirty = false;
    node->m_bVisible = true;
    node->m_bIgnoreAnchorPointForPosition = false;
    node->m_bReorderChildDirty = false;
    node->m_nScriptHandler = 0;
    node->m_nUpdateScriptHandler = 0;
    node->m_pComponentContainer = nullptr;

    auto director = CCDirector::get();
    node->m_pActionManager = director->getActionManager();
    node->m_pActionManager->retain();
    node->m_pScheduler = director->getScheduler();
    node->m_pScheduler->retain();

    auto pEngine = CCScriptEngineManager::sharedManager()->getScriptEngine();
    node->m_eScriptType = pEngine != nullptr ? pEngine->getScriptType() : kScriptTypeNone;

    node->m_pComponentContainer = new CCComponentContainer(ZeroConstructor);
    construct(static_cast<CCComponentContainer*>(node->m_pComponentContainer), node);
}

void construct(cocos2d::CCNodeRGBA* node) {
    construct(static_cast<CCNode*>(node));

    node->_displayedOpacity = 255;
    node->_realOpacity = 255;
    node->_displayedColor = ccWHITE;
    node->_realColor = ccWHITE;
    node->_cascadeColorEnabled = false;
    node->_cascadeOpacityEnabled = false;
}

void construct(cocos2d::CCMenuItem* node) {
    construct(static_cast<CCNodeRGBA*>(node));

    node->m_bSelected = false;
    node->m_bEnabled = false;
    node->m_pListener = nullptr;
    node->m_pfnSelector = nullptr;
    node->m_nScriptTapHandler = 0;
}

void construct(CCMenuItemSpriteExtra* node) {
    construct(static_cast<CCMenuItem*>(node));

    node->m_pNormalImage = nullptr;
    node->m_pSelectedImage = nullptr;
    node->m_pDisabledImage = nullptr;
    
    node->m_scaleMultiplier = 1.f;
    node->m_baseScale = 0.f;
    node->m_animationEnabled = false;
    node->m_colorEnabled = false;
    node->m_volume = 1.f;
    node->m_colorDip = 0.784314f;
    node->m_duration = 0.3f;
    node->m_unselectedDuration = 0.4f;

    node->m_animationType = MenuAnimationType::Scale;
    node->m_iconType = IconType::Cube;
}

void construct(cocos2d::CCSprite* node) {
    construct(static_cast<CCNodeRGBA*>(node));
}

void construct(CCSpritePlus* node) {
    construct(static_cast<CCSprite*>(node));
}

void construct(GameObject* node) {
    construct(static_cast<CCSpritePlus*>(node));

    node->m_someOtherIndex = -1;
    node->m_innerSectionIndex = -1;
    node->m_boxOffsetCalculated = true;
    node->m_isUnmodifiedPosDirty = true;
    node->m_unk390 = 7;
    node->m_startScaleX = 1.f;
    node->m_startScaleY = 1.f;
    node->m_parentMode = -1;
    node->m_targetColor = 1;
    node->m_defaultZLayer = static_cast<ZLayer>(5);
    node->m_scaleX = 1.f;
    node->m_scaleY = 1.f;
    node->m_unk4C0 = -1;
    node->m_unk4C4 = -1;
    node->m_unk4C8 = -1;
    node->m_unk4CC = -1;
    node->m_unk50C = 1.f;
    node->m_pixelScaleX = 1.f;
    node->m_pixelScaleY = 1.f;
    node->m_areaOpacityRelated = 255;
}

void construct(EnhancedGameObject* node) {
    construct(static_cast<GameObject*>(node), true);

    node->m_poweredOn = false;
    node->m_state = 0;
    node->m_animationRandomizedStartValue = 0.f;
    node->m_animationStart = 0.f;
    node->m_unk540 = 0.f;
    node->m_unk544 = 0.f;
    node->m_unk548 = false;
    node->m_randomFrameTime = 1.f;
    node->m_visible = false;
    node->m_shouldNotHideAnimFreeze = false;
    node->m_usesSpecialAnimation = false;
    node->m_frameTime = 1.f;
    node->m_frames = 1;
    node->m_hasCustomAnimation = false;
    node->m_hasCustomRotation = false;
    node->m_disableRotation = false;
    node->m_rotationSpeed = 0.f;
    node->m_rotationAngle = 0.f;
    node->m_rotationDelta = 0.f;
    node->m_rotationAnimationSpeed = 0.f;
    node->m_animationRandomizedStart = false;
    node->m_animationSpeed = 1.f;
    node->m_animationShouldUseSpeed = false;
    node->m_animateOnTrigger = false;
    node->m_disableDelayedLoop = false;
    node->m_disableAnimShine = false;
    node->m_singleFrame = 0;
    node->m_animationOffset = false;
    node->m_animationTriggered = false;
    node->m_unkAnimationInt = 0;
    node->m_maybeAnimationVariableXInt = 0;
    node->m_maybeAnimationVariableYInt = 0;
    node->m_animateOnlyWhenActive = false;
    node->m_isNoMultiActivate = false;
    node->m_isMultiActivate = false;
    node->m_activated = false;
    node->m_activatedByPlayer1 = false;
    node->m_activatedByPlayer2 = false;
    node->m_hasUniqueCoin = false;
}

void construct(EffectGameObject* node) {
    construct(static_cast<EnhancedGameObject*>(node));

    node->m_unknownBool = false;
    node->m_duration = 0.5f; // set in init
    node->m_opacity = 1.f;
    node->m_triggerEffectPlaying = false;
    node->m_targetGroupID = 0;
    node->m_centerGroupID = 0;
    node->m_isTouchTriggered = false;
    node->m_isSpawnTriggered = false;
    node->m_hasCenterEffect = false;
    node->m_shakeStrength = 0.f;
    node->m_shakeInterval = 0.f;
    node->m_tintGround = false;
    node->m_usesPlayerColor1 = false;
    node->m_usesPlayerColor2 = false;
    node->m_usesBlending = false;
    node->m_moveOffset = CCPointZero;
    node->m_easingType = EasingType::None;
    node->m_easingRate = 2.f;
    node->m_lockToPlayerX = false;
    node->m_lockToPlayerY = false;
    node->m_lockToCameraX = false;
    node->m_lockToCameraY = false;
    node->m_useMoveTarget = false;
    node->m_moveTargetMode = MoveTargetType::Both;
    node->m_moveModX = 1.f;
    node->m_moveModY = 1.f;
    node->m_smallStep = false;
    node->m_isDirectionFollowSnap360 = false;
    node->m_targetModCenterID = 0;
    node->m_directionModeDistance = 0.f;
    node->m_isDynamicMode = false;
    node->m_isSilent = false;
    node->m_specialTarget = 0;
    node->m_rotationDegrees = 0.f;
    node->m_times360 = 0;
    node->m_lockObjectRotation = false;
    node->m_rotationTargetID = 0;
    node->m_rotationOffset = 0.f;
    node->m_dynamicModeEasing = 0;
    node->m_followXMod = 1.f;
    node->m_followYMod = 1.f;
    node->m_followYSpeed = 1.f;
    node->m_followYDelay = 0.f;
    node->m_followYOffset = 0;
    node->m_followYMaxSpeed = 0.f;
    node->m_fadeInDuration = 0.f;
    node->m_holdDuration = 0.f;
    node->m_fadeOutDuration = 0.f;
    node->m_pulseMode = 0;
    node->m_pulseTargetType = 0;
    node->m_triggerTargetColor = ccColor3B{255, 255, 255}; // set in init
    node->m_hsvValue = ccHSVValue{0.f, 1.f, 1.f, false, false};
    node->m_copyColorID = 0;
    node->m_copyOpacity = false;
    node->m_pulseMainOnly = false;
    node->m_pulseDetailOnly = false;
    node->m_pulseExclusive = false;
    node->m_legacyHSV = true; // set in init
    node->m_activateGroup = false;
    node->m_touchHoldMode = false;
    node->m_touchToggleMode = TouchTriggerType::Normal;
    node->m_touchPlayerMode = TouchTriggerControl::Both;
    node->m_isDualMode = false;
    node->m_animationID = 0;
    node->m_spawnXPosition = 0.f;
    node->m_spawnOrder = 0;
    node->m_isMultiTriggered = false;
    node->m_previewDisable = false;
    node->m_spawnOrdered = false;
    node->m_triggerOnExit = false;
    node->m_itemID2 = 0;
    node->m_controlID = 0;
    node->m_targetControlID = false;
    node->m_isDynamicBlock = false;
    node->m_itemID = 0;
    node->m_targetPlayer1 = false;
    node->m_targetPlayer2 = false;
    node->m_followCPP = false;
    node->m_subtractCount = false;
    node->m_collectibleIsPickupItem = false;
    node->m_collectibleIsToggleTrigger = false;
    node->m_collectibleParticleID = 0;
    node->m_hasNoAnimation = false;
    node->m_unk698 = nullptr;
    node->m_forceModID = 0;
    node->m_rotateFollowP1 = false;
    node->m_rotateFollowP2 = false;
    node->m_unk6a8 = 0.f;
    node->m_unk6ac = 0.f;
    node->m_unk6b0 = 0.f;
    node->m_unk6b4 = false;
    node->m_gravityValue = 1.f;
    node->m_isSinglePTouch = false;
    node->m_zoomValue = 1.f;
    node->m_cameraIsFreeMode = false;
    node->m_cameraEditCameraSettings = false;
    node->m_cameraEasingValue = 10.f;
    node->m_cameraPaddingValue = 0.5f;
    node->m_cameraDisableGridSnap = false;
    node->m_endReversed = false;
    node->m_timeWarpTimeMod = 1.f;
    node->m_shouldPreview = false;
    node->m_ordValue = 0;
    node->m_channelValue = 0;
    node->m_isReverse = false;
    node->m_speedModType = 0;
    node->m_speedStart = CCPointZero;
    node->m_secretCoinID = 0;
    node->m_unk6f4 = false;
    node->m_unk6f5 = false;
    node->m_isPost2208Remap = false;
    node->m_endPosition = CCPointZero;
    node->m_spawnTriggerDelay = 0.f;
    node->m_gravityMod = 0.f;
    node->m_unk708 = false;
    node->m_objectLabel = nullptr;
    node->m_ignoreGroupParent = false;
    node->m_ignoreLinkedObjects = false;
    node->m_channelChanged = false;
    node->m_canSpawnTriggers = false;
}

}