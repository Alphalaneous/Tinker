#pragma once

#include "Geode/cocos/sprite_nodes/CCSpriteFrame.h"
#include "ccTypes.h"
#include "module/Module.hpp"
#include <Geode/binding/GameObject.hpp>
#include <Geode/modify/AdvancedFollowEditObject.hpp>
#include <Geode/modify/AdvancedFollowTriggerObject.hpp>
#include <Geode/modify/ArtTriggerGameObject.hpp>
#include <Geode/modify/AudioLineGuideGameObject.hpp>
#include <Geode/modify/CameraTriggerGameObject.hpp>
#include <Geode/modify/CheckpointGameObject.hpp>
#include <Geode/modify/CountTriggerGameObject.hpp>
#include <Geode/modify/DashRingObject.hpp>
#include <Geode/modify/EffectGameObject.hpp>
#include <Geode/modify/EndTriggerGameObject.hpp>
#include <Geode/modify/EnhancedGameObject.hpp>
#include <Geode/modify/EnhancedTriggerObject.hpp>
#include <Geode/modify/EnterEffectObject.hpp>
#include <Geode/modify/EventLinkTrigger.hpp>
#include <Geode/modify/ForceBlockGameObject.hpp>
#include <Geode/modify/GameOptionsTrigger.hpp>
#include <Geode/modify/GradientTriggerObject.hpp>
#include <Geode/modify/ItemTriggerGameObject.hpp>
#include <Geode/modify/KeyframeAnimTriggerObject.hpp>
#include <Geode/modify/KeyframeGameObject.hpp>
#include <Geode/modify/LabelGameObject.hpp>
#include <Geode/modify/ObjectControlGameObject.hpp>
#include <Geode/modify/ParticleGameObject.hpp>
#include <Geode/modify/PlayerControlGameObject.hpp>
#include <Geode/modify/RandTriggerGameObject.hpp>
#include <Geode/modify/RingObject.hpp>
#include <Geode/modify/RotateGameplayGameObject.hpp>
#include <Geode/modify/SequenceTriggerGameObject.hpp>
#include <Geode/modify/SFXTriggerGameObject.hpp>
#include <Geode/modify/ShaderGameObject.hpp>
#include <Geode/modify/SmartGameObject.hpp>
#include <Geode/modify/SongTriggerGameObject.hpp>
#include <Geode/modify/SpawnParticleGameObject.hpp>
#include <Geode/modify/SpawnTriggerGameObject.hpp>
#include <Geode/modify/SpecialAnimGameObject.hpp>
#include <Geode/modify/StartPosObject.hpp>
#include <Geode/modify/TeleportPortalObject.hpp>
#include <Geode/modify/TextGameObject.hpp>
#include <Geode/modify/TimerTriggerGameObject.hpp>
#include <Geode/modify/TransformTriggerGameObject.hpp>
#include <Geode/modify/TriggerControlGameObject.hpp>
#include <Geode/modify/UISettingsGameObject.hpp>
#include <Geode/modify/ObjectToolbox.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/utils/StringMap.hpp>
#include <Geode/utils/ZStringView.hpp>
#include <optional>
#include <vector>

#define $replace(className) \
static void _onModify(auto& self) { \
    (void) self.setHookPriority(#className "::customObjectSetup", geode::Priority::Replace); \
}

#define FloatProperty(key) \
    OptimizedLoading::valueForObjectKey<float>(values, exists, key)

#define IntProperty(key) \
    OptimizedLoading::valueForObjectKey<int>(values, exists, key)

#define GLubyteProperty(key) \
    static_cast<GLubyte>(IntProperty(key))

#define PointProperty(x, y) \
    cocos2d::CCPoint{FloatProperty(x), FloatProperty(y)}

#define GroupProperty(key) \
    std::clamp(IntProperty(key), 0, 9999)

#define EasingRateProperty(key) [&] { \
    float rate = FloatProperty(key); \
    if (rate <= 0.f) rate = 2.f; \
    return rate; \
}()

#define EnumProperty(type, key) \
    static_cast<type>(IntProperty(key))

#define ColorProperty(r, g, b) \
    cocos2d::ccColor3B{GLubyteProperty(r), GLubyteProperty(g), GLubyteProperty(b)};

#define BoolProperty(key) \
    OptimizedLoading::valueForObjectKey<bool>(values, exists, key)

#define HSVProperty(key) \
    exists[key] ? OptimizedLoading::hsvFromString(values[key], 'a') : cocos2d::ccHSVValue{0.f, 1.f, 1.f, false, false}

#define FloatSetting(key) \
    OptimizedLoading::valueForSettingKey<float>(map, #key)

#define IntSetting(key) \
    OptimizedLoading::valueForSettingKey<int>(map, #key)

#define GLubyteSetting(key) \
    static_cast<GLubyte>(IntSetting(key))

#define EnumSetting(type, key) \
    static_cast<type>(IntSetting(key))

#define BoolSetting(key) \
    OptimizedLoading::valueForSettingKey<bool>(map, #key)

#define StringSetting(key) \
    OptimizedLoading::valueForSettingKey<geode::ZStringView>(map, #key)

#define ColorSetting(r, g, b) \
    cocos2d::ccColor3B{GLubyteSetting(r), GLubyteSetting(g), GLubyteSetting(b)}

#define HSVSetting(key) \
    hsvFromString(map[#key], 'a')

class $module(OptimizedLoading) {

    enum class ObjectClass {
        GameObject, EffectGameObject, EnhancedGameObject, EnterEffectObject, StartPosObject, RingObject, RingObject1, TeleportPortalObject, TeleportTrigger, EnhancedTriggerObject, TextGameObject,
        AnimatedGameObject, SpawnTriggerGameObject, CountTriggerGameObject, LabelGameObject, TriggerControlGameObject, DashRingObject, PlayerControlGameObject, SongTriggerGameObject, CameraTriggerGameObject,
        SpecialAnimGameObject, CheckpointGameObject, ParticleGameObject, TransformTriggerGameObject, RandTriggerGameObject, ForceBlockGameObject, SmartGameObject, GameOptionsTrigger, RotateGameplayGameObject,
        GradientTriggerObject, ShaderGameObject, AdvancedFollowTriggerObject, ArtTriggerGameObject, KeyframeGameObject, KeyframeAnimTriggerObject, EndTriggerGameObject, SFXTriggerGameObject, EventLinkTrigger,
        SequenceTriggerGameObject, SpawnParticleGameObject, UISettingsGameObject, TimerTriggerGameObject, ItemTriggerGameObject, AudioLineGuideGameObject, ObjectControlGameObject,
        AdvancedFollowEditObject, ProgressGameObject,
    };

    template <class T>
    static T valueForObjectKey(std::vector<std::string>& values, std::vector<void*>& exists, int key) {
        if (!exists[key]) return T{};

        if constexpr (std::is_same_v<T, float>) {
            float value = geode::utils::numFromString<float>(values[key]).unwrapOrDefault();
            if (value != value) return 0.f;
            return std::clamp(value, -1e9f, 1e9f);
        }
        else if constexpr (std::is_same_v<T, int>) {
            return geode::utils::numFromString<int>(values[key]).unwrapOrDefault();
        }
        else if constexpr (std::is_same_v<T, bool>) {
            auto value = geode::utils::numFromString<int>(values[key]).unwrapOrDefault();
            return value != 0;
        }

        return T{};
    }

    template <class T>
    static T valueForSettingKey(const geode::utils::StringMap<std::string>& map, geode::ZStringView key) {
        auto it = map.find(key);
        if (it == map.end()) return T{};

        if constexpr (std::is_same_v<T, float> || std::is_same_v<T, int>) {
            return geode::utils::numFromString<T>(it->second).unwrapOrDefault();
        }
        else if constexpr (std::is_same_v<T, bool>) {
            return !it->second.empty() && it->second != "0" && it->second != "false";
        }
        else if constexpr (std::is_same_v<T, geode::ZStringView>) {
            return it->second;
        }

        return T{};
    }

    struct RemainingObjectData {
        std::optional<std::string_view> groupParentString = std::nullopt;
        std::optional<std::string_view> startPosString = std::nullopt;
        std::string_view textObjectStr{}; // 31
        int kerning = 0; // 488
        bool property41 = false;
        bool property42 = false;
        cocos2d::ccHSVValue baseHSV{}; // 43
        cocos2d::ccHSVValue detailHSV{}; // 44
        int legacyColorID = 0; // 19
        int mainColorID = 0; // 21
        int detailColorID = 0; // 22
        float scale = 0.f; // 32
        float scaleX = 0.f; // 128
        float scaleY = 0.f; // 129
        float rotation = 0.f; // 6
        float rotationX = 0.f; // 131
        float rotationY = 0.f; // 132
        float posX = 0.f; // 2
        float posY = 0.f; // 3
    };

    struct BaseObjectInformation {
        GameObjectType objectType = GameObjectType::Solid;
        bool fixedZLayer = false;
        bool isInvisible = false;
        bool isInvisibleBlock = false;
        bool particleUseObjectColor = false;
        bool dontDraw = false;
        int defaultColorChannel = -1;

        std::string frameName{};
        std::string colorSpriteFrameName{};

        cocos2d::CCSpriteFrame* frame = nullptr;
        cocos2d::CCSpriteFrame* colorSpriteFrame = nullptr;
    };

    static ObjectClass ObjectClassForKey(int id);

    static int clampColorChannel(int channel);
    static cocos2d::ccHSVValue hsvFromString(std::string_view str, char delim);
    static GameObject* createWithKey(int id);
    static void preCustomSetup(GameObject* object);
    static GameObject* objectFromVector(std::vector<std::string>& values, std::vector<void*>& exists, bool lowDetail);
    
    static void initObject(GameObject* object);
    static void finishObjectSetup(GameObject* object, const RemainingObjectData& data, GJBaseGameLayer* gameLayer);
    
    static geode::utils::StringMap<std::string> splitStringToMap(std::string_view str, char delim);
    static void forEachTypeGroup(geode::ZStringView text, geode::Function<void(int type, std::string_view group)> handler);
    static void parseIDNames(geode::ZStringView text, std::unordered_map<int, std::unordered_map<int, std::string>>& out);
    static void parseIDNameOrder(geode::ZStringView text, std::unordered_map<int, std::vector<int>>& out);
    static void parseTextPairs(geode::ZStringView text, std::map<std::pair<int, int>, std::string>& out);
    static LevelSettingsObject* createSettings(const geode::utils::StringMap<std::string>& map);
    static std::string sanitizeIDName(std::string_view name);
    static void setupEffectManagerFromString(GJEffectManager* manager, geode::ZStringView str);
    static void setupColorAction(ColorAction* action, std::string_view value);

    bool onToggled(bool state);

    static std::map<int, BaseObjectInformation> s_baseObjectData;
};

// we want it to run at launch, rather than every editor open, so it isn't registered to this module
class $modify(OLLaunchObjectToolbox, ObjectToolbox) {
    bool init();
};

class $modify(OLObjectToolbox, ObjectToolbox) {
    $registerHooks(OptimizedLoading, true)

    static void _onModify(auto& self) {
        (void) self.setHookPriority("ObjectToolbox::intKeyToFrame", geode::Priority::Replace);
    }

    const char* intKeyToFrame(int key);
};

class $modify(OLLevelEditorLayer, LevelEditorLayer) {
    $registerHooks(OptimizedLoading, true)

    static void _onModify(auto& self) {
        (void) self.setHookPriority("LevelEditorLayer::createObjectsFromSetup", geode::Priority::Replace);
    }

    void createObjectsFromSetup(std::string& setup);
};

class $modify(OLAdvancedFollowEditObject, AdvancedFollowEditObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(AdvancedFollowEditObject)

    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLAdvancedFollowTriggerObject, AdvancedFollowTriggerObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(AdvancedFollowTriggerObject)

    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLArtTriggerGameObject, ArtTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(ArtTriggerGameObject)

    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLAudioLineGuideGameObject, AudioLineGuideGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(AudioLineGuideGameObject)

    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLCameraTriggerGameObject, CameraTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(CameraTriggerGameObject)

    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLCheckpointGameObject, CheckpointGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(CheckpointGameObject)

    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLCountTriggerGameObject, CountTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(CountTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLDashRingObject, DashRingObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(DashRingObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};


class $modify(OLEffectGameObject, EffectGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(EffectGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLEndTriggerGameObject, EndTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(EndTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLEnhancedGameObject, EnhancedGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(EnhancedGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLEnhancedTriggerObject, EnhancedTriggerObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(EnhancedTriggerObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLEnterEffectObject, EnterEffectObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(EnterEffectObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLEventLinkTrigger, EventLinkTrigger) {
    $registerHooks(OptimizedLoading, true)
    $replace(EventLinkTrigger)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLForceBlockGameObject, ForceBlockGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(ForceBlockGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLGameOptionsTrigger, GameOptionsTrigger) {
    $registerHooks(OptimizedLoading, true)
    $replace(GameOptionsTrigger)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLGradientTriggerObject, GradientTriggerObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(GradientTriggerObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLItemTriggerGameObject, ItemTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(ItemTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLKeyframeAnimTriggerObject, KeyframeAnimTriggerObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(KeyframeAnimTriggerObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLKeyframeGameObject, KeyframeGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(KeyframeGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

/*
class $modify(OLLabelGameObject, LabelGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(LabelGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};*/

class $modify(OLObjectControlGameObject, ObjectControlGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(ObjectControlGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLParticleGameObject, ParticleGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(ParticleGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLPlayerControlGameObject, PlayerControlGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(PlayerControlGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLRandTriggerGameObject, RandTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(RandTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLRingObject, RingObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(RingObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLRotateGameplayGameObject, RotateGameplayGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(RotateGameplayGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLSequenceTriggerGameObject, SequenceTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(SequenceTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLSFXTriggerGameObject, SFXTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(SFXTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLShaderGameObject, ShaderGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(ShaderGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLSmartGameObject, SmartGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(SmartGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLSongTriggerGameObject, SongTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(SongTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLSpawnParticleGameObject, SpawnParticleGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(SpawnParticleGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLSpawnTriggerGameObject, SpawnTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(SpawnTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLSpecialAnimGameObject, SpecialAnimGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(SpecialAnimGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLStartPosObject, StartPosObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(StartPosObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLTeleportPortalObject, TeleportPortalObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(TeleportPortalObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLTextGameObject, TextGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(TextGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLTimerTriggerGameObject, TimerTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(TimerTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLTransformTriggerGameObject, TransformTriggerGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(TransformTriggerGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLTriggerControlGameObject, TriggerControlGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(TriggerControlGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};

class $modify(OLUISettingsGameObject, UISettingsGameObject) {
    $registerHooks(OptimizedLoading, true)
    $replace(UISettingsGameObject)
    
    void customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists);
};