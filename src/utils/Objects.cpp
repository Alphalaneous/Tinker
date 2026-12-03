#include "utils/Objects.hpp"
#include <Geode/binding/EditorUI.hpp>
#include <Geode/cocos/cocoa/CCGeometry.h>
#include <Geode/cocos/sprite_nodes/CCSprite.h>
#include <Geode/utils/function.hpp>
#include "MainHooks.hpp"
#include "utils/Constants.hpp"
#include "utils/UI.hpp"
#include <Geode/binding/GJBaseGameLayer.hpp>
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <asp/iter.hpp>

using namespace geode::prelude;

namespace tinker::utils::objects {

bool isColorable(GameObject* object) {
    if (object->m_classType == GameObjectClassType::Effect) {
        return object->m_customColorType == 0 ? object->m_maybeNotColorable : object->m_customColorType == 1;
    }
    return true;
}

ColorData getActiveColor(int colorID) {
    using namespace tinker::constants::color_channels;

    auto editorLayer = LevelEditorLayer::get();

    for (auto action : editorLayer->m_effectManager->m_colorActionSpriteVector) {
        if (!action) continue;
        if (action->m_colorID != colorID || action->m_colorID <= 0) continue;

        cocos2d::ccColor3B color = action->m_color;

        if (colorID == PlayerColor1) color = GameManager::get()->colorForIdx(GameManager::get()->m_playerColor.value());
        if (colorID == PlayerColor2) color = GameManager::get()->colorForIdx(GameManager::get()->m_playerColor2.value());

        if (colorID == Black) color = {0, 0, 0};
        if (colorID == White) color = {255, 255, 255};

        for (auto& pulse : editorLayer->m_effectManager->m_pulseEffectVector) {
            if (pulse.m_targetGroupID == action->m_colorID) {
                color = editorLayer->m_effectManager->colorForPulseEffect(color, &pulse);
            }
        }

        bool blending = false;
        GLubyte opacity = 255;
        if (auto colorAction = action->m_colorAction) {
            blending = colorAction->m_blending;
            opacity = colorAction->m_currentOpacity * 255;
        }

        return {color, blending, opacity, action->m_colorAction};
    }
    return {{255, 255, 255}, false, 255};
}

void setGameObjectColor(GameObject* obj, std::optional<cocos2d::ccColor3B> baseColor, bool baseBlend, std::optional<cocos2d::ccColor3B> detailColor, bool detailBlend) {
    using namespace tinker::constants;
    using namespace tinker::constants::objects;
    
    auto anim = geode::cast::typeinfo_cast<AnimatedGameObject*>(obj);
    auto enhanced = geode::cast::typeinfo_cast<EnhancedGameObject*>(obj);

    auto base = obj->m_baseColor;
    auto detail = obj->m_detailColor;

    if (base && baseColor) {
        auto color = baseColor.value();

        obj->updateHSVState();

        auto blend = baseBlend 
            ? cocos2d::ccBlendFunc{GL_SRC_ALPHA, GL_ONE} 
            : cocos2d::ccBlendFunc{GL_ONE, GL_ONE_MINUS_SRC_ALPHA};

        if (anim) {
            auto paSpr = anim->m_animatedSprite ? anim->m_animatedSprite->m_paSprite : nullptr;
            if (paSpr) {
                for (auto child : paSpr->getChildrenExt()) {
                    if (child == anim->m_eyeSpritePart && !anim->m_childSprite) continue;

                    auto spr = geode::cast::typeinfo_cast<cocos2d::CCSprite*>(child);
                    if (!spr) continue;

                    spr->setBlendFunc(blend);
                }
            }
        }
        else if (enhanced || obj->m_hasCustomChild) {
            for (auto child : obj->getChildrenExt()) {
                if (child == obj->m_colorSprite) continue;

                auto spr = geode::cast::typeinfo_cast<cocos2d::CCSprite*>(child);
                if (!spr) continue;

                spr->setBlendFunc(blend);
            }
        }

        if (obj->m_objectID == SpikedSquareHazard 
         || obj->m_objectID == SpikedCircleHazard 
         || obj->m_objectID == TriangleHazard) {
            for (auto child : obj->getChildrenExt()) {
                if (child->getChildrenCount() != 0) continue;

                auto spr = geode::cast::typeinfo_cast<cocos2d::CCSprite*>(child);
                if (!spr) continue;
                
                spr->setBlendFunc(blend);
            }
        }

        obj->setBlendFunc(blend);

        if (base->m_usesHSV) {
            color = GameToolbox::transformColor(color, base->m_hsv);
        }

        obj->updateMainColor(color);
    }
    if (detail && detailColor) {
        auto color = detailColor.value();

        obj->updateHSVState();

        auto blend = detailBlend 
            ? cocos2d::ccBlendFunc{GL_SRC_ALPHA, GL_ONE} 
            : cocos2d::ccBlendFunc{GL_ONE, GL_ONE_MINUS_SRC_ALPHA};

        geode::Function<void(cocos2d::CCNode* node)> applyBlend = [&] (cocos2d::CCNode* node) {
            for (auto child : node->getChildrenExt()) {
                auto spr = geode::cast::typeinfo_cast<cocos2d::CCSprite*>(child);
                if (!spr) continue;

                spr->setBlendFunc(blend);
                applyBlend(spr);
            }
        };
        
        if (anim) {
            if (anim->m_childSprite) {
                anim->m_childSprite->setBlendFunc(blend);
            }
            else if (anim->m_eyeSpritePart) {
                anim->m_eyeSpritePart->setBlendFunc(blend);
            }
        }
        else if (enhanced) {
            for (auto child : obj->getChildrenExt()) {
                applyBlend(child);
            }
        }
        else {
            applyBlend(obj);
        }

        if (obj->m_colorSprite) {
            obj->m_colorSprite->setBlendFunc(blend);
        }

        if (detail->m_usesHSV) {
            color = GameToolbox::transformColor(color, detail->m_hsv);
        }
        obj->updateSecondaryColor(color);
    }

    obj->setOpacity(255);
}

void updateGameObjectColor(GameObject* obj) {
    using namespace tinker::constants;
    
    std::optional<cocos2d::ccColor3B> baseColor = std::nullopt;
    std::optional<cocos2d::ccColor3B> detailColor = std::nullopt;

    bool baseBlend = false;
    bool detailBlend = false;

    if (obj->m_baseColor) {
        auto colorData = getActiveColor(obj->m_baseColor->m_colorID);

        if (obj->m_baseColor->m_colorID == color_channels::Black) {
            baseColor = cocos2d::ccColor3B{0, 0, 0};
        }
        else {
            baseColor = colorData.color;
        }
        baseBlend = colorData.blending;
    }
    
    if (obj->m_detailColor) {
        auto colorData = getActiveColor(obj->m_detailColor->m_colorID);

        auto color = colorData.color;

        if (obj->m_detailColor->m_colorID == color_channels::Black) {
            detailColor = cocos2d::ccColor3B{0, 0, 0};
        }
        else {
            detailColor = colorData.color;
        }
        detailBlend = colorData.blending;
    }

    setGameObjectColor(obj, baseColor, baseBlend, detailColor, detailBlend);
}

void updateCreateButtonColor(cocos2d::CCNode* btn, int color1ID, int color2ID, const cocos2d::ccHSVValue& hsv1, const cocos2d::ccHSVValue& hsv2) {
    using namespace tinker::constants;
    
    auto btnSprite = btn->getChildByType<ButtonSprite>();
    if (!btnSprite) return;

    auto obj = btnSprite->getChildByType<GameObject>();
    if (!obj) return;

    if (obj->m_classType == GameObjectClassType::Effect) {
        bool colorable = obj->m_customColorType == 0 ? obj->m_maybeNotColorable : obj->m_customColorType == 1;
        if (!colorable) return;
    }

    std::optional<cocos2d::ccColor3B> baseColor = std::nullopt;
    std::optional<cocos2d::ccColor3B> detailColor = std::nullopt;

    bool baseBlend = false;
    bool detailBlend = false;

    if (obj->m_baseColor) {
        if (color1ID == color_channels::Default) {
            obj->m_baseColor->m_colorID = obj->m_baseColor->m_defaultColorID;
            obj->m_baseColor->m_hsv = cocos2d::ccHSVValue{0.f, 1.f, 1.f, false, false};
            obj->m_baseColor->m_opacity = 1.f;

            if (obj->m_baseColor->m_colorID == color_channels::Black) {
                baseColor = cocos2d::ccColor3B{0, 0, 0};
            }
            else {
                baseColor = cocos2d::ccColor3B{255, 255, 255};
            }
        }
        else {
            auto colorData = getActiveColor(color1ID);

            obj->m_baseColor->m_colorID = color1ID;
            obj->m_baseColor->m_hsv = hsv1;
            obj->m_baseColor->m_opacity = colorData.opacity / 255.f;
            baseColor = colorData.color;
            baseBlend = colorData.blending;
        }
    }
    if (obj->m_detailColor) {
        if (color2ID == color_channels::Default) {

            obj->m_detailColor->m_colorID = obj->m_detailColor->m_defaultColorID;
            obj->m_detailColor->m_hsv = cocos2d::ccHSVValue{0.f, 1.f, 1.f, false, false};
            obj->m_detailColor->m_opacity = 1.f;

            if (obj->m_detailColor->m_colorID == color_channels::Black) {
                detailColor = cocos2d::ccColor3B{0, 0, 0};
            }
            else {
                detailColor = cocos2d::ccColor3B{200, 200, 255};
            }
        }
        else {
            auto colorData = getActiveColor(color2ID);

            obj->m_detailColor->m_colorID = color2ID;
            obj->m_detailColor->m_hsv = hsv2;
            obj->m_detailColor->m_opacity = colorData.opacity / 255.f;
            detailColor = colorData.color;
            detailBlend = colorData.blending;
        }
    }

    setGameObjectColor(obj, baseColor, baseBlend, detailColor, detailBlend);
}

void forEachObject(geode::Function<void(GameObject*)> callback) {
    auto gjbgl = GJBaseGameLayer::get();

    int count = gjbgl->m_sections.empty() ? -1 : gjbgl->m_sections.size();
    for (int i = gjbgl->m_leftSectionIndex; i <= gjbgl->m_rightSectionIndex && i < count; ++i) {
        auto leftSection = gjbgl->m_sections[i];
        if (!leftSection) continue;

        auto leftSectionSize = leftSection->size();
        for (int j = gjbgl->m_bottomSectionIndex; j <= gjbgl->m_topSectionIndex && j < leftSectionSize; ++j) {
            auto section = leftSection->at(j);
            if (!section) continue;

            auto sectionSize = gjbgl->m_sectionSizes[i]->at(j);
            for (int k = 0; k < sectionSize; ++k) {
                auto obj = section->at(k);
                if (!obj) continue;

                callback(obj);
            }
        }
    }
}

cocos2d::ccColor3B getRealizedColor(int channelID, unsigned int depth) {
    auto channel = LevelEditorLayer::get()->m_levelSettings->m_effectManager->getColorAction(channelID);
    if (!channel) {
        return cocos2d::ccWHITE;
    }
    if (channel->m_copyColorLoop || depth > 10) {
        return cocos2d::ccGRAY;
    }
    if (channel->m_copyID) {
        return GameToolbox::transformColor(getRealizedColor(channel->m_copyID, depth + 1), channel->m_copyHSV);
    }
    return channel->m_fromColor;
}

cocos2d::CCPoint getEndPos(EffectGameObject* object) {
    using namespace tinker::constants::objects;

    auto dgl = LevelEditorLayer::get()->m_drawGridLayer;
    const auto* settings = dgl->m_editorLayer->m_levelSettings;
    const int startSpeed = static_cast<int>(settings->m_startSpeed);

    float duration = 0.f;

    if (object->m_objectID == PulseTrigger) {
        duration = object->m_fadeInDuration + object->m_holdDuration + object->m_fadeOutDuration;
    }
    else if (object->m_objectID == SFXTrigger) {
        SFXTriggerGameObject* sfxTrigger = static_cast<SFXTriggerGameObject*>(object);
        duration = sfxTrigger->m_soundDuration;
    }
    else {
        duration = object->m_duration;
    }

    auto currentPos = object->getPosition();
    if (currentPos.x < 0.f && !object->m_isSpawnTriggered)
        currentPos.x = 0.00001f;

    if (duration <= 0.f) {
        return currentPos;
    }

    if (object->m_isSpawnTriggered) {
        return {
            currentPos.x + duration * 311.5801f,
            currentPos.y
        };
    }

    const float currentTime = LevelTools::timeForPos(
        currentPos,
        dgl->m_speedObjects,
        startSpeed,
        object->m_ordValue,
        object->m_channelValue,
        false,
        dgl->m_editorLayer->m_isPlatformer,
        true,
        false,
        false
    );

    const bool wasRotated = LevelTools::getLastGameplayRotated();

    cocos2d::CCPoint newPos = LevelTools::posForTimeInternal(
        currentTime + duration,
        dgl->m_speedObjects,
        startSpeed,
        dgl->m_editorLayer->m_isPlatformer,
        false,
        true,
        dgl->m_editorLayer->m_gameState.m_rotateChannel,
        false
    );

    const bool nowRotated = LevelTools::getLastGameplayRotated();

    if (wasRotated == nowRotated) {
        return wasRotated ? cocos2d::CCPoint{currentPos.x, newPos.y} : cocos2d::CCPoint{newPos.x, currentPos.y};
    }

    return newPos;
}

EffectGameObject* getFurthestEndObject(const std::vector<EffectGameObject*>& objects, const cocos2d::CCPoint& unitRefDir) {
    float maxProj = -std::numeric_limits<float>::max();
    auto furthest = objects[0];

    auto refStart = furthest->getPosition();
    auto refEnd = furthest->m_endPosition;

    if (refEnd == cocos2d::CCPoint{0.f, 0.f}) refEnd = refStart;

    bool refIsLesser = refEnd.x < refStart.x;

    if (!furthest->m_isSpawnTriggered && !refIsLesser) {
        refStart.x = std::max(refStart.x, 0.f);
        refEnd.x = std::max(refEnd.x, 0.f);
    }

    for (auto obj : objects) {
        auto start = obj->getPosition();
        auto end = obj->m_endPosition;

        if (end == cocos2d::CCPoint{0.f, 0.f}) end = start;

        bool isLesser = end.x < start.x;

        if (!obj->m_isSpawnTriggered && !isLesser) {
            start.x = std::max(start.x, 0.f);
            end.x = std::max(end.x, 0.f);
        }

        if (isLesser != refIsLesser) continue;

        float proj = (end.x - refStart.x) * unitRefDir.x + (end.y - refStart.y) * unitRefDir.y;

        if (isLesser) {
            if (proj <= maxProj) {
                maxProj = proj;
                furthest = obj;
            }
        }
        else {
            if (proj >= maxProj) {
                maxProj = proj;
                furthest = obj;
            }
        }
    }

    return furthest;
}

geode::Result<std::pair<cocos2d::CCPoint, cocos2d::CCPoint>> getCenter() {
    using namespace tinker::constants::objects;

    auto editorUI = MainEditorUI::get();

    std::vector<EffectGameObject*> objects{};
    for (auto obj : editorUI->m_selectedObjects->asExt<GameObject*>()) {
        if (obj->m_dontIgnoreDuration && obj->m_objectID != SFXTrigger) {
            objects.push_back(static_cast<EffectGameObject*>(obj));
        }
    }

    if (objects.size() < 2) return geode::Err("Need at least two EffectGameObjects");

    auto refStart = objects[0]->getPosition();
    auto refEnd = objects[0]->m_endPosition;

    if (!objects[0]->m_isSpawnTriggered) {
        refStart.x = std::max(refStart.x, 0.f);
        refEnd.x = std::max(refEnd.x, 0.f);
    }

    if (refEnd == cocos2d::CCPoint{0.f, 0.f}) refEnd = refStart; 

    bool refNoDuration = objects[0]->m_duration == 0 || (objects[0]->m_objectID == PulseTrigger && objects[0]->m_fadeInDuration + objects[0]->m_holdDuration + objects[0]->m_fadeOutDuration == 0);

    auto refDir = refEnd - refStart;

    if (refDir.x <= 0.f) refDir.x = 0.00001f;

    float refLen = std::sqrt(refDir.x * refDir.x + refDir.y * refDir.y);
    if (refLen == 0.f) refLen = 0.00001f;

    auto unitRefDir = refDir / refLen;
    auto ortho = cocos2d::CCPoint{-unitRefDir.y, unitRefDir.x};

    float minProj = std::numeric_limits<float>::max();
    float maxProj = -std::numeric_limits<float>::max();
    for (auto obj : objects) {
        auto start = obj->getPosition();
        auto end = obj->m_endPosition;

        float proj = start.x * ortho.x + start.y * ortho.y;
        minProj = std::min(minProj, proj);
        maxProj = std::max(maxProj, proj);
    }

    float centerProj = (minProj + maxProj) / 2.f;
    float refProj = refStart.x * ortho.x + refStart.y * ortho.y;

    auto furthestObj = getFurthestEndObject(objects, unitRefDir);

    auto furthestStart = furthestObj->getPosition();
    if (furthestStart.x <= 0 && !furthestObj->m_isSpawnTriggered) furthestStart.x = 0.00001;

    auto furthestEnd = furthestObj->m_endPosition;

    if (furthestEnd == cocos2d::CCPoint{0.f, 0.f}) furthestEnd = furthestStart;

    bool isLesser = furthestEnd.x < furthestStart.x;
    int multiplier = isLesser ? -1 : 1;

    if (!furthestObj->m_isSpawnTriggered && !isLesser) {
        furthestStart.x = std::max(furthestStart.x, 0.f);
        furthestEnd.x = std::max(furthestEnd.x, 0.f);
    }

    float startAlong = (furthestStart.x - refStart.x) * unitRefDir.x + (furthestStart.y - refStart.y) * unitRefDir.y;

    float offset = 60.f * multiplier;

    float startAlongWith60 = startAlong + offset;

    auto startCenter = cocos2d::CCPoint{
        refStart.x + unitRefDir.x * startAlongWith60 + ortho.x * (centerProj - refProj),
        refStart.y + unitRefDir.y * startAlongWith60 + ortho.y * (centerProj - refProj)
    };

    float maxAlongDir = (furthestEnd.x - refStart.x) * unitRefDir.x + (furthestEnd.y - refStart.y) * unitRefDir.y;

    auto endCenter = cocos2d::CCPoint{
        refStart.x + unitRefDir.x * maxAlongDir + ortho.x * (centerProj - refProj),
        refStart.y + unitRefDir.y * maxAlongDir + ortho.y * (centerProj - refProj)
    };

    auto past = cocos2d::CCPoint{
        endCenter.x + unitRefDir.x * offset,
        endCenter.y + unitRefDir.y * offset
    };

    return geode::Ok(std::make_pair(startCenter, past));
}

cocos2d::CCPoint getCameraCenter() {
    auto editor = LevelEditorLayer::get();
    auto winSize = CCDirector::get()->getWinSize();

    return editor->m_objectLayer->convertToNodeSpace(winSize / 2.f + CCPoint{0.f, tinker::utils::ui::getToolbarHeight() / 2.f});
}

// todo fix camera centering to account for camera rotation
void moveCameraToPos(cocos2d::CCPoint position, bool showCircle) {
    auto editor = LevelEditorLayer::get();
    auto winSize = CCDirector::get()->getWinSize();

    editor->m_objectLayer->setPosition(-(position * editor->m_objectLayer->getScale()) + winSize / 2.f + CCPoint{0.f, tinker::utils::ui::getToolbarHeight() / 2.f});

    if (showCircle) {
        auto pos = editor->m_objectLayer->convertToWorldSpace(position);

        editor->m_editorUI->playCircleAnim(pos, 50.f, 0.8f);
        editor->m_editorUI->updateSlider();
    }
}

void moveCameraToObject(GameObject* object, bool showCircle) {
    if (!object) return;

    moveCameraToPos(object->getPosition(), showCircle);
}

void moveCameraToObjects(cocos2d::CCArray* objects, bool showCircle) {
    if (!objects) return;
    if (objects->count() == 0) return;

    auto editor = EditorUI::get();
    auto center = editor->getGroupCenter(objects, false);

    moveCameraToPos(center, showCircle);
}

void parseObjectString(ZStringView str, std::vector<std::string>& values, std::vector<void*>& exists, void* marker) {
    if (str.empty() || str.find(',') == std::string::npos) return;

    bool isKey = true;
    int key = 0;

    for (auto s : asp::iter::split(str, ",")) {
        if (isKey) {
            key = numFromString<int>(s).unwrapOrDefault();
        }
        else if (key > 0 && key < 606) {
            values[key] = s;
            exists[key] = marker;
        }
        isKey = !isKey;
    }
}

cocos2d::CCArray* createObjectsFromString(std::string const& str) {
    if (str == " " || str.empty()) return nullptr;
    auto editorUI = EditorUI::get();

    auto created = CCArray::create();

    std::vector<std::string> values{606};
    std::vector<void*> exists{606};
    auto objects = geode::utils::string::split(str, ";");

    for (const auto& obj : objects) {
        std::fill(exists.begin(), exists.end(), nullptr);

        parseObjectString(obj, values, exists, editorUI->m_editorLayer);

        auto object = GameObject::objectFromVector(values, exists, editorUI->m_editorLayer, false);
        if (object) {
            object->setVisible(false);
            editorUI->m_editorLayer->addToSection(object);
            editorUI->m_editorLayer->addSpecial(object);
            short layer = editorUI->m_editorLayer->m_currentLayer;
            if (layer != -1 && !editorUI->m_editorLayer->m_keepEditorLayer && object->m_editorLayer != layer && object->m_editorLayer2 != layer) {
                object->m_editorLayer = layer;
            }
            created->addObject(object);
        }
    }

    return created;
}

cocos2d::CCSprite* spriteFromObjectString(std::string str, bool absoluteCenter, bool useGroup, cocos2d::CCArray* objects, cocos2d::CCArray* group, GameObject* groupParent) {
    auto editorUI = EditorUI::get();
    
    auto sprite = CCSprite::create();
    auto created = createObjectsFromString(str);
    auto settings = editorUI->m_editorLayer->m_levelSettings;

    if (useGroup && group && created->count() != 0) {
        for (unsigned int i = 0; i < created->count() && i < group->count(); i++) {
            auto source = group->asExt<GameObject*>()[i];
            auto object = created->asExt<GameObject*>()[i];

            int colorID = 0;
            int slot = 0;

            if (object->m_baseColor) {
                colorID = object->m_baseColor->getColorMode();
                slot = std::clamp(colorID, 0, 1101);
            }

            auto effects = settings->m_effectManager;
            if (effects->m_colorActionVector[slot]) {
                auto action = effects->getColorAction(colorID);
                auto color = action->m_fromColor;
                object->updateMainColor(color);
                object->m_baseColor->m_opacity = action->m_fromOpacity;
            }
            if (source->m_colorSprite) {
                int detailID = object->m_detailColor ? object->m_detailColor->getColorMode() : 0;
                auto action = settings->m_effectManager->getColorAction(detailID);
                auto color = action->m_fromColor;
                object->updateSecondaryColor(color);
                object->m_detailColor->m_opacity = action->m_fromOpacity;
            }

            object->setOpacity(255);
            if (groupParent) {
                object->m_hasGroupParent = source == groupParent;
            }
        }
    }

    editorUI->repositionObjectsToCenter(created, CCPoint{1000.f, 1000.f}, absoluteCenter);
    editorUI->deleteTypeFromObjects(2065, created);

    float minX = 0.f;
    float maxX = 0.f;
    float minY = 0.f;
    float maxY = 0.f;

    auto normal = ccBlendFunc{GL_ONE, GL_ONE_MINUS_SRC_ALPHA};
    auto additive = ccBlendFunc{GL_SRC_ALPHA, GL_ONE};

    for (auto object : created->asExt<GameObject>()) {
        if (object) editorUI->m_editorLayer->removeObject(object, true);

        object->setPosition(object->getPosition() - CCPoint{1000.f, 1000.f});

        int zOrder = object->m_zOrder != 0 ? object->m_zOrder : object->m_defaultZOrder;
        ZLayer zLayer = object->m_zLayer != ZLayer::Default ? object->m_zLayer : object->m_defaultZLayer;

        sprite->addChild(object, static_cast<int>(zLayer) * 10000 + zOrder);

        if (objects) objects->addObject(object);

        bool blendBase = object->shouldBlendColor(object->m_baseColor, true);
        object->m_shouldBlendBase = blendBase;
        bool blendDetail = false;

        if (object->m_colorSprite) {
            int detailID = object->m_detailColor->getColorMode();
            if (detailID == 1012) {
                blendDetail = blendBase;
            }
            else {
                blendDetail = object->shouldBlendColor(object->m_detailColor, false);
            }
        }

        object->m_shouldBlendDetail = blendDetail;
        object->setBlendFunc(object->m_shouldBlendBase ? additive : normal);

        if (object->m_colorSprite && !object->m_unk28c) {
            object->m_colorSprite->setBlendFunc(object->m_shouldBlendDetail ? additive : normal);
            if (object->m_shouldBlendBase == object->m_shouldBlendDetail) {
                object->addColorSpriteToSelf();
            } 
            else {
                int zLayer = static_cast<int>(object->m_zLayer != ZLayer::Default ? object->m_zLayer : object->m_defaultZLayer);
                if (object->m_shouldBlendDetail && object->m_colorZLayerRelated) {
                    zLayer += 1;
                }
                int order = object->m_zOrder != 0 ? object->m_zOrder : object->m_defaultZOrder;
                object->m_colorSpriteLocked = false;
                object->m_colorSprite->setScaleX(object->getScaleX());
                object->m_colorSprite->setScaleY(object->getScaleY());
                object->m_colorSprite->setRotation(object->getRotation());
                object->m_colorSprite->setPosition(object->getPosition());
                object->m_colorSprite->removeFromParentAndCleanup(false);
                sprite->addChild(object->m_colorSprite, zLayer * 10000 + order);
            }
        }

        object->setStartPos(object->getPosition());
        const auto& rect = object->getObjectTextureRect();

        float rectMinX = rect.getMinX();
        float rectMaxX = rect.getMaxX();
        float rectMinY = rect.getMinY();
        float rectMaxY = rect.getMaxY();

        if (minX == 0.f || rectMinX < minX) minX = rectMinX;
        if (maxX == 0.f || maxX < rectMaxX) maxX = rectMaxX;
        if (minY == 0.f || rectMinY < minY) minY = rectMinY;
        if (maxY == 0.f || maxY < rectMaxY) maxY = rectMaxY;
    }

    sprite->setContentSize({maxX - minX, maxY - minY});

    for (auto object : created->asExt<GameObject>()) {
        object->setPosition(sprite->convertToNodeSpace(object->getPosition()));
        object->setVisible(!object->m_isHide);
    }

    return sprite;
}

}