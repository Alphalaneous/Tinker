#include "modules/OptimizedLoading.hpp"
#include "Geode/DefaultInclude.hpp"
#include "Geode/cocos/base_nodes/CCNode.h"
#include "Geode/cocos/cocoa/CCGeometry.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/cocos/sprite_nodes/CCSpriteFrame.h"
#include "Geode/cocos/sprite_nodes/CCSpriteFrameCache.h"
#include "Geode/loader/Dirs.hpp"
#include "Geode/loader/Formatter.hpp"
#include "Geode/loader/Log.hpp"
#include "Geode/platform/windows.hpp"
#include "Geode/utils/StringBuffer.hpp"
#include "Geode/utils/ZStringView.hpp"
#include "Geode/utils/file.hpp"
#include "Geode/utils/function.hpp"
#include "Geode/utils/general.hpp"
#include "Geode/utils/string.hpp"
#include "ccTypes.h"
#include "utils/Constants.hpp"
#include "utils/Mod.hpp"
#include "utils/Timestamp.hpp"
#include "utils/Tools.hpp"
#include <Geode/Enums.hpp>
#include <Geode/Geode.hpp>
#include <Geode/binding/CCSpritePlus.hpp>
#include <Geode/binding/ColorAction.hpp>
#include <Geode/binding/EffectGameObject.hpp>
#include <Geode/binding/EnhancedGameObject.hpp>
#include <Geode/binding/EnhancedTriggerObject.hpp>
#include <Geode/binding/EnterEffectObject.hpp>
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/GradientTriggerObject.hpp>
#include <Geode/binding/KeyframeGameObject.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/RingObject.hpp>
#include <Geode/binding/StartPosObject.hpp>
#include <Geode/binding/TriggerControlGameObject.hpp>
#include <algorithm>
#include <asp/iter.hpp>
#include <fmt/format.h>
#include <matjson.hpp>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <Geode/utils/base64.hpp>
#include <vector>

using namespace geode::prelude;

std::map<int, OptimizedLoading::BaseObjectInformation> OptimizedLoading::s_baseObjectData{};

bool OptimizedLoading::onToggled(bool state) {
    return true;
}

OptimizedLoading::ObjectClass OptimizedLoading::ObjectClassForKey(int id) {
    static std::unordered_map<int, OptimizedLoading::ObjectClass> kinds = {
        // effect
        {  10, ObjectClass::EffectGameObject}, {  11, ObjectClass::EffectGameObject}, {  12, ObjectClass::EffectGameObject}, {  13, ObjectClass::EffectGameObject}, {  29, ObjectClass::EffectGameObject},
        {  30, ObjectClass::EffectGameObject}, {  32, ObjectClass::EffectGameObject}, {  33, ObjectClass::EffectGameObject}, {  35, ObjectClass::EffectGameObject}, {  45, ObjectClass::EffectGameObject},
        {  46, ObjectClass::EffectGameObject}, {  47, ObjectClass::EffectGameObject}, {  67, ObjectClass::EffectGameObject}, {  99, ObjectClass::EffectGameObject}, { 101, ObjectClass::EffectGameObject},
        { 105, ObjectClass::EffectGameObject}, { 111, ObjectClass::EffectGameObject}, { 140, ObjectClass::EffectGameObject}, { 142, ObjectClass::EffectGameObject}, { 200, ObjectClass::EffectGameObject},
        { 201, ObjectClass::EffectGameObject}, { 202, ObjectClass::EffectGameObject}, { 203, ObjectClass::EffectGameObject}, { 286, ObjectClass::EffectGameObject}, { 287, ObjectClass::EffectGameObject},
        { 660, ObjectClass::EffectGameObject}, { 744, ObjectClass::EffectGameObject}, { 745, ObjectClass::EffectGameObject}, { 899, ObjectClass::EffectGameObject}, { 900, ObjectClass::EffectGameObject},
        { 915, ObjectClass::EffectGameObject}, {1006, ObjectClass::EffectGameObject}, {1007, ObjectClass::EffectGameObject}, {1049, ObjectClass::EffectGameObject}, {1275, ObjectClass::EffectGameObject},
        {1329, ObjectClass::EffectGameObject}, {1331, ObjectClass::EffectGameObject}, {1332, ObjectClass::EffectGameObject}, {1334, ObjectClass::EffectGameObject}, {1347, ObjectClass::EffectGameObject},
        {1520, ObjectClass::EffectGameObject}, {1585, ObjectClass::EffectGameObject}, {1587, ObjectClass::EffectGameObject}, {1589, ObjectClass::EffectGameObject}, {1595, ObjectClass::EffectGameObject},
        {1598, ObjectClass::EffectGameObject}, {1612, ObjectClass::EffectGameObject}, {1613, ObjectClass::EffectGameObject}, {1614, ObjectClass::EffectGameObject}, {1755, ObjectClass::EffectGameObject},
        {1812, ObjectClass::EffectGameObject}, {1813, ObjectClass::EffectGameObject}, {1814, ObjectClass::EffectGameObject}, {1815, ObjectClass::EffectGameObject}, {1816, ObjectClass::EffectGameObject},
        {1818, ObjectClass::EffectGameObject}, {1819, ObjectClass::EffectGameObject}, {1829, ObjectClass::EffectGameObject}, {1859, ObjectClass::EffectGameObject}, {1912, ObjectClass::EffectGameObject},
        {1913, ObjectClass::EffectGameObject}, {1917, ObjectClass::EffectGameObject}, {1931, ObjectClass::EffectGameObject}, {1933, ObjectClass::EffectGameObject}, {1935, ObjectClass::EffectGameObject},
        {2066, ObjectClass::EffectGameObject}, {2866, ObjectClass::EffectGameObject}, {2901, ObjectClass::EffectGameObject}, {2926, ObjectClass::EffectGameObject}, {2999, ObjectClass::EffectGameObject},
        {3005, ObjectClass::EffectGameObject}, {3601, ObjectClass::EffectGameObject}, {3606, ObjectClass::EffectGameObject}, {3609, ObjectClass::EffectGameObject}, {3612, ObjectClass::EffectGameObject},
        {3618, ObjectClass::EffectGameObject}, {3640, ObjectClass::EffectGameObject}, {3662, ObjectClass::EffectGameObject}, {4401, ObjectClass::EffectGameObject}, {4402, ObjectClass::EffectGameObject},
        {4403, ObjectClass::EffectGameObject}, {4404, ObjectClass::EffectGameObject}, {4405, ObjectClass::EffectGameObject}, {4406, ObjectClass::EffectGameObject}, {4407, ObjectClass::EffectGameObject},
        {4408, ObjectClass::EffectGameObject}, {4409, ObjectClass::EffectGameObject}, {4410, ObjectClass::EffectGameObject}, {4411, ObjectClass::EffectGameObject}, {4412, ObjectClass::EffectGameObject},
        {4413, ObjectClass::EffectGameObject}, {4414, ObjectClass::EffectGameObject}, {4415, ObjectClass::EffectGameObject}, {4416, ObjectClass::EffectGameObject}, {4417, ObjectClass::EffectGameObject},
        {4418, ObjectClass::EffectGameObject}, {4419, ObjectClass::EffectGameObject}, {4420, ObjectClass::EffectGameObject}, {4421, ObjectClass::EffectGameObject}, {4422, ObjectClass::EffectGameObject},
        {4423, ObjectClass::EffectGameObject}, {4424, ObjectClass::EffectGameObject}, {4425, ObjectClass::EffectGameObject}, {4426, ObjectClass::EffectGameObject}, {4427, ObjectClass::EffectGameObject},
        {4428, ObjectClass::EffectGameObject}, {4429, ObjectClass::EffectGameObject}, {4430, ObjectClass::EffectGameObject}, {4431, ObjectClass::EffectGameObject}, {4432, ObjectClass::EffectGameObject},
        {4433, ObjectClass::EffectGameObject}, {4434, ObjectClass::EffectGameObject}, {4435, ObjectClass::EffectGameObject}, {4436, ObjectClass::EffectGameObject}, {4437, ObjectClass::EffectGameObject},
        {4438, ObjectClass::EffectGameObject}, {4439, ObjectClass::EffectGameObject}, {4440, ObjectClass::EffectGameObject}, {4441, ObjectClass::EffectGameObject}, {4442, ObjectClass::EffectGameObject},
        {4443, ObjectClass::EffectGameObject}, {4444, ObjectClass::EffectGameObject}, {4445, ObjectClass::EffectGameObject}, {4446, ObjectClass::EffectGameObject}, {4447, ObjectClass::EffectGameObject},
        {4448, ObjectClass::EffectGameObject}, {4449, ObjectClass::EffectGameObject}, {4450, ObjectClass::EffectGameObject}, {4451, ObjectClass::EffectGameObject}, {4452, ObjectClass::EffectGameObject},
        {4453, ObjectClass::EffectGameObject}, {4454, ObjectClass::EffectGameObject}, {4455, ObjectClass::EffectGameObject}, {4456, ObjectClass::EffectGameObject}, {4457, ObjectClass::EffectGameObject},
        {4458, ObjectClass::EffectGameObject}, {4459, ObjectClass::EffectGameObject}, {4460, ObjectClass::EffectGameObject}, {4461, ObjectClass::EffectGameObject}, {4462, ObjectClass::EffectGameObject},
        {4463, ObjectClass::EffectGameObject}, {4464, ObjectClass::EffectGameObject}, {4465, ObjectClass::EffectGameObject}, {4466, ObjectClass::EffectGameObject}, {4467, ObjectClass::EffectGameObject},
        {4468, ObjectClass::EffectGameObject}, {4469, ObjectClass::EffectGameObject}, {4470, ObjectClass::EffectGameObject}, {4471, ObjectClass::EffectGameObject}, {4472, ObjectClass::EffectGameObject},
        {4473, ObjectClass::EffectGameObject}, {4474, ObjectClass::EffectGameObject}, {4475, ObjectClass::EffectGameObject}, {4476, ObjectClass::EffectGameObject}, {4477, ObjectClass::EffectGameObject},
        {4478, ObjectClass::EffectGameObject}, {4479, ObjectClass::EffectGameObject}, {4480, ObjectClass::EffectGameObject}, {4481, ObjectClass::EffectGameObject}, {4482, ObjectClass::EffectGameObject},
        {4483, ObjectClass::EffectGameObject}, {4484, ObjectClass::EffectGameObject}, {4485, ObjectClass::EffectGameObject}, {4486, ObjectClass::EffectGameObject}, {4487, ObjectClass::EffectGameObject},
        {4488, ObjectClass::EffectGameObject}, {4489, ObjectClass::EffectGameObject}, {4490, ObjectClass::EffectGameObject}, {4491, ObjectClass::EffectGameObject}, {4492, ObjectClass::EffectGameObject},
        {4493, ObjectClass::EffectGameObject}, {4494, ObjectClass::EffectGameObject}, {4495, ObjectClass::EffectGameObject}, {4496, ObjectClass::EffectGameObject}, {4497, ObjectClass::EffectGameObject},
        {4498, ObjectClass::EffectGameObject}, {4499, ObjectClass::EffectGameObject}, {4500, ObjectClass::EffectGameObject}, {4501, ObjectClass::EffectGameObject}, {4502, ObjectClass::EffectGameObject},
        {4503, ObjectClass::EffectGameObject}, {4504, ObjectClass::EffectGameObject}, {4505, ObjectClass::EffectGameObject}, {4506, ObjectClass::EffectGameObject}, {4507, ObjectClass::EffectGameObject},
        {4508, ObjectClass::EffectGameObject}, {4509, ObjectClass::EffectGameObject}, {4510, ObjectClass::EffectGameObject}, {4511, ObjectClass::EffectGameObject}, {4512, ObjectClass::EffectGameObject},
        {4513, ObjectClass::EffectGameObject}, {4514, ObjectClass::EffectGameObject}, {4515, ObjectClass::EffectGameObject}, {4516, ObjectClass::EffectGameObject}, {4517, ObjectClass::EffectGameObject},
        {4518, ObjectClass::EffectGameObject}, {4519, ObjectClass::EffectGameObject}, {4520, ObjectClass::EffectGameObject}, {4521, ObjectClass::EffectGameObject}, {4522, ObjectClass::EffectGameObject},
        {4523, ObjectClass::EffectGameObject}, {4524, ObjectClass::EffectGameObject}, {4525, ObjectClass::EffectGameObject}, {4526, ObjectClass::EffectGameObject}, {4527, ObjectClass::EffectGameObject},
        {4528, ObjectClass::EffectGameObject}, {4529, ObjectClass::EffectGameObject}, {4530, ObjectClass::EffectGameObject}, {4531, ObjectClass::EffectGameObject}, {4532, ObjectClass::EffectGameObject},
        {4533, ObjectClass::EffectGameObject}, {4534, ObjectClass::EffectGameObject}, {4535, ObjectClass::EffectGameObject}, {4536, ObjectClass::EffectGameObject}, {4537, ObjectClass::EffectGameObject},
        {4538, ObjectClass::EffectGameObject}, {4539, ObjectClass::EffectGameObject},

        // enhanced
        {  85, ObjectClass::EnhancedGameObject}, {  86, ObjectClass::EnhancedGameObject}, {  87, ObjectClass::EnhancedGameObject}, {  88, ObjectClass::EnhancedGameObject}, {  89, ObjectClass::EnhancedGameObject},
        {  97, ObjectClass::EnhancedGameObject}, {  98, ObjectClass::EnhancedGameObject}, { 137, ObjectClass::EnhancedGameObject}, { 138, ObjectClass::EnhancedGameObject}, { 139, ObjectClass::EnhancedGameObject},
        { 154, ObjectClass::EnhancedGameObject}, { 155, ObjectClass::EnhancedGameObject}, { 156, ObjectClass::EnhancedGameObject}, { 180, ObjectClass::EnhancedGameObject}, { 181, ObjectClass::EnhancedGameObject},
        { 182, ObjectClass::EnhancedGameObject}, { 183, ObjectClass::EnhancedGameObject}, { 184, ObjectClass::EnhancedGameObject}, { 185, ObjectClass::EnhancedGameObject}, { 186, ObjectClass::EnhancedGameObject},
        { 187, ObjectClass::EnhancedGameObject}, { 188, ObjectClass::EnhancedGameObject}, { 222, ObjectClass::EnhancedGameObject}, { 223, ObjectClass::EnhancedGameObject}, { 224, ObjectClass::EnhancedGameObject},
        { 997, ObjectClass::EnhancedGameObject}, { 675, ObjectClass::EnhancedGameObject}, { 676, ObjectClass::EnhancedGameObject}, { 677, ObjectClass::EnhancedGameObject}, { 678, ObjectClass::EnhancedGameObject},
        { 679, ObjectClass::EnhancedGameObject}, { 680, ObjectClass::EnhancedGameObject}, { 740, ObjectClass::EnhancedGameObject}, { 741, ObjectClass::EnhancedGameObject}, { 742, ObjectClass::EnhancedGameObject},
        { 920, ObjectClass::EnhancedGameObject}, { 921, ObjectClass::EnhancedGameObject}, { 923, ObjectClass::EnhancedGameObject}, { 924, ObjectClass::EnhancedGameObject}, { 998, ObjectClass::EnhancedGameObject},
        { 999, ObjectClass::EnhancedGameObject}, {1000, ObjectClass::EnhancedGameObject}, {1019, ObjectClass::EnhancedGameObject}, {1020, ObjectClass::EnhancedGameObject}, {1021, ObjectClass::EnhancedGameObject},
        {1050, ObjectClass::EnhancedGameObject}, {1051, ObjectClass::EnhancedGameObject}, {1052, ObjectClass::EnhancedGameObject}, {1053, ObjectClass::EnhancedGameObject}, {1054, ObjectClass::EnhancedGameObject},
        {1055, ObjectClass::EnhancedGameObject}, {1056, ObjectClass::EnhancedGameObject}, {1057, ObjectClass::EnhancedGameObject}, {1058, ObjectClass::EnhancedGameObject}, {1059, ObjectClass::EnhancedGameObject},
        {1060, ObjectClass::EnhancedGameObject}, {1061, ObjectClass::EnhancedGameObject}, {1582, ObjectClass::EnhancedGameObject}, {1516, ObjectClass::EnhancedGameObject}, {1518, ObjectClass::EnhancedGameObject},
        {1519, ObjectClass::EnhancedGameObject}, {1521, ObjectClass::EnhancedGameObject}, {1522, ObjectClass::EnhancedGameObject}, {1523, ObjectClass::EnhancedGameObject}, {1524, ObjectClass::EnhancedGameObject},
        {1525, ObjectClass::EnhancedGameObject}, {1526, ObjectClass::EnhancedGameObject}, {1527, ObjectClass::EnhancedGameObject}, {1528, ObjectClass::EnhancedGameObject}, {1583, ObjectClass::EnhancedGameObject},
        {1591, ObjectClass::EnhancedGameObject}, {1592, ObjectClass::EnhancedGameObject}, {1593, ObjectClass::EnhancedGameObject}, {1618, ObjectClass::EnhancedGameObject}, {1619, ObjectClass::EnhancedGameObject},
        {1620, ObjectClass::EnhancedGameObject}, {1697, ObjectClass::EnhancedGameObject}, {1698, ObjectClass::EnhancedGameObject}, {1699, ObjectClass::EnhancedGameObject}, {1705, ObjectClass::EnhancedGameObject},
        {1706, ObjectClass::EnhancedGameObject}, {1707, ObjectClass::EnhancedGameObject}, {1708, ObjectClass::EnhancedGameObject}, {1709, ObjectClass::EnhancedGameObject}, {1710, ObjectClass::EnhancedGameObject},
        {1734, ObjectClass::EnhancedGameObject}, {1735, ObjectClass::EnhancedGameObject}, {1736, ObjectClass::EnhancedGameObject}, {1752, ObjectClass::EnhancedGameObject}, {1831, ObjectClass::EnhancedGameObject},
        {1832, ObjectClass::EnhancedGameObject}, {1833, ObjectClass::EnhancedGameObject}, {1834, ObjectClass::EnhancedGameObject}, {1839, ObjectClass::EnhancedGameObject}, {1840, ObjectClass::EnhancedGameObject},
        {1841, ObjectClass::EnhancedGameObject}, {1842, ObjectClass::EnhancedGameObject}, {1849, ObjectClass::EnhancedGameObject}, {1850, ObjectClass::EnhancedGameObject}, {1851, ObjectClass::EnhancedGameObject},
        {1852, ObjectClass::EnhancedGameObject}, {1853, ObjectClass::EnhancedGameObject}, {1854, ObjectClass::EnhancedGameObject}, {1855, ObjectClass::EnhancedGameObject}, {1856, ObjectClass::EnhancedGameObject},
        {1857, ObjectClass::EnhancedGameObject}, {1858, ObjectClass::EnhancedGameObject}, {1860, ObjectClass::EnhancedGameObject}, {1936, ObjectClass::EnhancedGameObject}, {1937, ObjectClass::EnhancedGameObject},
        {1938, ObjectClass::EnhancedGameObject}, {1939, ObjectClass::EnhancedGameObject}, {2605, ObjectClass::EnhancedGameObject}, {4300, ObjectClass::EnhancedGameObject}, {2864, ObjectClass::EnhancedGameObject},
        {2629, ObjectClass::EnhancedGameObject}, {2630, ObjectClass::EnhancedGameObject}, {2694, ObjectClass::EnhancedGameObject}, {2223, ObjectClass::EnhancedGameObject}, {2246, ObjectClass::EnhancedGameObject},
        {3219, ObjectClass::EnhancedGameObject}, {4211, ObjectClass::EnhancedGameObject}, {3482, ObjectClass::EnhancedGameObject}, {3303, ObjectClass::EnhancedGameObject}, {3304, ObjectClass::EnhancedGameObject},
        {3483, ObjectClass::EnhancedGameObject}, {3484, ObjectClass::EnhancedGameObject}, {3492, ObjectClass::EnhancedGameObject}, {3493, ObjectClass::EnhancedGameObject}, { 375, ObjectClass::EnhancedGameObject},
        { 376, ObjectClass::EnhancedGameObject}, { 377, ObjectClass::EnhancedGameObject}, { 378, ObjectClass::EnhancedGameObject}, { 394, ObjectClass::EnhancedGameObject}, { 395, ObjectClass::EnhancedGameObject},
        { 396, ObjectClass::EnhancedGameObject}, { 397, ObjectClass::EnhancedGameObject}, { 398, ObjectClass::EnhancedGameObject}, { 399, ObjectClass::EnhancedGameObject}, {2020, ObjectClass::EnhancedGameObject},
        {2021, ObjectClass::EnhancedGameObject}, {2022, ObjectClass::EnhancedGameObject}, {2023, ObjectClass::EnhancedGameObject}, {2024, ObjectClass::EnhancedGameObject}, {2025, ObjectClass::EnhancedGameObject},
        {2026, ObjectClass::EnhancedGameObject}, {2027, ObjectClass::EnhancedGameObject}, {2028, ObjectClass::EnhancedGameObject}, {2029, ObjectClass::EnhancedGameObject}, {2030, ObjectClass::EnhancedGameObject},
        {2031, ObjectClass::EnhancedGameObject}, {2032, ObjectClass::EnhancedGameObject}, {2033, ObjectClass::EnhancedGameObject}, {2034, ObjectClass::EnhancedGameObject}, {3035, ObjectClass::EnhancedGameObject},
        {2036, ObjectClass::EnhancedGameObject}, {2037, ObjectClass::EnhancedGameObject}, {2038, ObjectClass::EnhancedGameObject}, {2039, ObjectClass::EnhancedGameObject}, {2040, ObjectClass::EnhancedGameObject},
        {2041, ObjectClass::EnhancedGameObject}, {2042, ObjectClass::EnhancedGameObject}, {2043, ObjectClass::EnhancedGameObject}, {2044, ObjectClass::EnhancedGameObject}, {2045, ObjectClass::EnhancedGameObject},
        {2048, ObjectClass::EnhancedGameObject}, {2049, ObjectClass::EnhancedGameObject}, {2050, ObjectClass::EnhancedGameObject}, {2051, ObjectClass::EnhancedGameObject}, {2052, ObjectClass::EnhancedGameObject},
        {2053, ObjectClass::EnhancedGameObject}, {2054, ObjectClass::EnhancedGameObject}, {2865, ObjectClass::EnhancedGameObject}, {2867, ObjectClass::EnhancedGameObject}, {2868, ObjectClass::EnhancedGameObject},
        {2869, ObjectClass::EnhancedGameObject}, {2870, ObjectClass::EnhancedGameObject}, {2871, ObjectClass::EnhancedGameObject}, {2872, ObjectClass::EnhancedGameObject}, {2873, ObjectClass::EnhancedGameObject},
        {2874, ObjectClass::EnhancedGameObject}, {2875, ObjectClass::EnhancedGameObject}, {2876, ObjectClass::EnhancedGameObject}, {2877, ObjectClass::EnhancedGameObject}, {2878, ObjectClass::EnhancedGameObject},
        {2879, ObjectClass::EnhancedGameObject}, {2880, ObjectClass::EnhancedGameObject}, {2881, ObjectClass::EnhancedGameObject}, {2882, ObjectClass::EnhancedGameObject}, {2883, ObjectClass::EnhancedGameObject},
        {2884, ObjectClass::EnhancedGameObject}, {2885, ObjectClass::EnhancedGameObject}, {2886, ObjectClass::EnhancedGameObject}, {2887, ObjectClass::EnhancedGameObject}, {2888, ObjectClass::EnhancedGameObject},
        {2889, ObjectClass::EnhancedGameObject}, {2890, ObjectClass::EnhancedGameObject}, {2891, ObjectClass::EnhancedGameObject}, {2892, ObjectClass::EnhancedGameObject}, {2893, ObjectClass::EnhancedGameObject},
        {2894, ObjectClass::EnhancedGameObject}, {3000, ObjectClass::EnhancedGameObject}, {3001, ObjectClass::EnhancedGameObject}, {3002, ObjectClass::EnhancedGameObject}, {3119, ObjectClass::EnhancedGameObject},
        {3120, ObjectClass::EnhancedGameObject}, {3121, ObjectClass::EnhancedGameObject},

        // enter effect
        {  22, ObjectClass::EnterEffectObject}, {  23, ObjectClass::EnterEffectObject}, {  24, ObjectClass::EnterEffectObject}, {  25, ObjectClass::EnterEffectObject}, {  26, ObjectClass::EnterEffectObject},
        {  27, ObjectClass::EnterEffectObject}, {  28, ObjectClass::EnterEffectObject}, {  55, ObjectClass::EnterEffectObject}, {  56, ObjectClass::EnterEffectObject}, {  57, ObjectClass::EnterEffectObject},
        {  58, ObjectClass::EnterEffectObject}, {  59, ObjectClass::EnterEffectObject}, {1915, ObjectClass::EnterEffectObject}, {3006, ObjectClass::EnterEffectObject}, {3007, ObjectClass::EnterEffectObject},
        {3008, ObjectClass::EnterEffectObject}, {3009, ObjectClass::EnterEffectObject}, {3010, ObjectClass::EnterEffectObject}, {3011, ObjectClass::EnterEffectObject}, {3012, ObjectClass::EnterEffectObject},
        {3013, ObjectClass::EnterEffectObject}, {3014, ObjectClass::EnterEffectObject}, {3015, ObjectClass::EnterEffectObject}, {3017, ObjectClass::EnterEffectObject}, {3018, ObjectClass::EnterEffectObject},
        {3019, ObjectClass::EnterEffectObject}, {3020, ObjectClass::EnterEffectObject}, {3021, ObjectClass::EnterEffectObject}, {3023, ObjectClass::EnterEffectObject}, {3024, ObjectClass::EnterEffectObject},

        // shader
        {2904, ObjectClass::ShaderGameObject}, {2905, ObjectClass::ShaderGameObject}, {2907, ObjectClass::ShaderGameObject}, {2909, ObjectClass::ShaderGameObject}, {2910, ObjectClass::ShaderGameObject},
        {2911, ObjectClass::ShaderGameObject}, {2912, ObjectClass::ShaderGameObject}, {2913, ObjectClass::ShaderGameObject}, {2914, ObjectClass::ShaderGameObject}, {2915, ObjectClass::ShaderGameObject},
        {2916, ObjectClass::ShaderGameObject}, {2917, ObjectClass::ShaderGameObject}, {2919, ObjectClass::ShaderGameObject}, {2920, ObjectClass::ShaderGameObject}, {2921, ObjectClass::ShaderGameObject},
        {2922, ObjectClass::ShaderGameObject}, {2923, ObjectClass::ShaderGameObject}, {2924, ObjectClass::ShaderGameObject},

        // ring
        {  36, ObjectClass::RingObject}, {  84, ObjectClass::RingObject}, { 141, ObjectClass::RingObject}, {1022, ObjectClass::RingObject}, {1330, ObjectClass::RingObject},
        {1333, ObjectClass::RingObject}, {3004, ObjectClass::RingObject},

        // camera trigger
        {2015, ObjectClass::CameraTriggerGameObject}, {1914, ObjectClass::CameraTriggerGameObject}, {1916, ObjectClass::CameraTriggerGameObject}, {2016, ObjectClass::CameraTriggerGameObject}, {2062, ObjectClass::CameraTriggerGameObject},
        {2925, ObjectClass::CameraTriggerGameObject},

        // animated
        { 918, ObjectClass::AnimatedGameObject}, { 919, ObjectClass::AnimatedGameObject}, {1327, ObjectClass::AnimatedGameObject}, {1328, ObjectClass::AnimatedGameObject}, {1584, ObjectClass::AnimatedGameObject},
        {2012, ObjectClass::AnimatedGameObject},

        // teleport
        { 747, ObjectClass::TeleportPortalObject}, { 749, ObjectClass::TeleportPortalObject}, {2064, ObjectClass::TeleportPortalObject}, {2902, ObjectClass::TeleportPortalObject}, {3027, ObjectClass::TeleportPortalObject},

        // special anim
        {2046, ObjectClass::SpecialAnimGameObject}, {2047, ObjectClass::SpecialAnimGameObject}, {2055, ObjectClass::SpecialAnimGameObject},

        // count trigger
        {1811, ObjectClass::CountTriggerGameObject}, {1611, ObjectClass::CountTriggerGameObject}, {1817, ObjectClass::CountTriggerGameObject},

        // art trigger
        {3029, ObjectClass::ArtTriggerGameObject}, {3030, ObjectClass::ArtTriggerGameObject}, {3031, ObjectClass::ArtTriggerGameObject},

        // smart
        {2895, ObjectClass::SmartGameObject}, {2896, ObjectClass::SmartGameObject}, {2897, ObjectClass::SmartGameObject},

        // timer trigger
        {3614, ObjectClass::TimerTriggerGameObject}, {3615, ObjectClass::TimerTriggerGameObject}, {3617, ObjectClass::TimerTriggerGameObject},

        // item trigger
        {3619, ObjectClass::ItemTriggerGameObject}, {3620, ObjectClass::ItemTriggerGameObject}, {3641, ObjectClass::ItemTriggerGameObject},

        // dash ring
        {1704, ObjectClass::DashRingObject}, {1751, ObjectClass::DashRingObject},

        // sfx trigger
        {3602, ObjectClass::SFXTriggerGameObject}, {3603, ObjectClass::SFXTriggerGameObject},

        // enhanced trigger
        { 901, ObjectClass::EnhancedTriggerObject}, {1346, ObjectClass::EnhancedTriggerObject},

        // advanced follow edit
        {3660, ObjectClass::AdvancedFollowEditObject}, {3661, ObjectClass::AdvancedFollowEditObject},

        // misc
        {  31, ObjectClass::StartPosObject}, { 914, ObjectClass::TextGameObject}, {1268, ObjectClass::SpawnTriggerGameObject}, {1594, ObjectClass::RingObject1}, {1615, ObjectClass::LabelGameObject},
        {1616, ObjectClass::TriggerControlGameObject}, {1932, ObjectClass::PlayerControlGameObject}, {1934, ObjectClass::SongTriggerGameObject}, {2063, ObjectClass::CheckpointGameObject}, {2065, ObjectClass::ParticleGameObject},
        {2067, ObjectClass::TransformTriggerGameObject}, {2068, ObjectClass::RandTriggerGameObject}, {2069, ObjectClass::ForceBlockGameObject}, {2899, ObjectClass::GameOptionsTrigger}, {2900, ObjectClass::RotateGameplayGameObject},
        {2903, ObjectClass::GradientTriggerObject}, {3016, ObjectClass::AdvancedFollowTriggerObject}, {3022, ObjectClass::TeleportTrigger}, {3032, ObjectClass::KeyframeGameObject}, {3033, ObjectClass::KeyframeAnimTriggerObject},
        {3600, ObjectClass::EndTriggerGameObject}, {3604, ObjectClass::EventLinkTrigger}, {3605, ObjectClass::SongTriggerGameObject}, {3607, ObjectClass::SequenceTriggerGameObject}, {3608, ObjectClass::SpawnParticleGameObject},
        {3613, ObjectClass::UISettingsGameObject}, {3642, ObjectClass::AudioLineGuideGameObject}, {3643, ObjectClass::RingObject1}, {3645, ObjectClass::ForceBlockGameObject}, {3655, ObjectClass::ObjectControlGameObject},
        {3663, ObjectClass::ProgressGameObject},
    };

    auto it = kinds.find(id);
    if (it == kinds.end()) return ObjectClass::GameObject;

    return (*it).second;
}

int OptimizedLoading::clampColorChannel(int channel) {
    if (channel > 1101) return 1101;
    if (channel < 0) return 1011;
    return channel;
}

cocos2d::ccHSVValue OptimizedLoading::hsvFromString(std::string_view str, char delim) {
    auto hsv = cocos2d::ccHSVValue{0.f, 1.f, 1.f, false, false};
    if (str.empty()) return hsv;

    int start = 0;
    std::string_view parts[5];

    for (int i = 0; i < 5; i++) {
        auto pos = str.find(delim, start);

        if (pos == ZStringView::npos) {
            if (i < 4) return hsv;
            pos = str.size();
        }

        parts[i] = str.substr(start, pos - start);
        start = pos + 1;
    }

    hsv.h = numFromString<float>(parts[0]).unwrapOrDefault();
    hsv.s = numFromString<float>(parts[1]).unwrapOrDefault();
    hsv.v = numFromString<float>(parts[2]).unwrapOrDefault();
    hsv.absoluteSaturation = numFromString<int>(parts[3]).unwrapOrDefault() != 0;
    hsv.absoluteBrightness = numFromString<int>(parts[4]).unwrapOrDefault() != 0;

    return hsv;
}

geode::utils::StringMap<std::string> OptimizedLoading::splitStringToMap(std::string_view str, char delim) {
    StringMap<std::string> map;
    map.reserve(64);

    int start = 0;
    std::string_view key;

    while (start < str.size()) {
        auto end = str.find(delim, start);
        auto part = str.substr(start, end == std::string_view::npos ? end : end - start);

        if (key.empty()) {
            key = part;
        }
        else {
            map.emplace(key, part);
            key = {};
        }

        if (end == std::string_view::npos) break;
        start = end + 1;
    }

    return map;
}

void OptimizedLoading::forEachTypeGroup(geode::ZStringView text, geode::Function<void(int type, std::string_view group)> handler) {
    int start = 0;

    while (start < text.size()) {
        auto end = text.find('|', start);
        if (end == std::string::npos) {
            end = text.size();
        }

        auto colon = text.find(':', start);
        if (colon != std::string::npos && colon < end) {
            int type = numFromString<int>(text.substr(start, colon - start)).unwrapOrDefault();
            handler(type, text.substr(colon + 1, end - colon - 1));
        }
        start = end + 1;
    }
}

std::string OptimizedLoading::sanitizeIDName(std::string_view name) {
    StringBuffer<> buffer;
    bool hasLetter = false;
    size_t lastNonSpace = 0;

    for (char c : name) {
        if (buffer.size() >= 24) break;
        if (c == ' ' && buffer.size() == 0) continue;

        if (('0' <= c && c <= '9') || ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z') || c == ' ' || c == '_' || c == '.') {
            buffer.append(c);

            if (c != ' ') {
                lastNonSpace = buffer.size();
            }
            if (('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z')) {
                hasLetter = true;
            }
        }
    }

    if (!hasLetter) return "";
    return buffer.str();
}

void OptimizedLoading::parseIDNames(geode::ZStringView text, std::unordered_map<int, std::unordered_map<int, std::string>>& out) {
    out.clear();
    forEachTypeGroup(text, [&] (int type, std::string_view group) {
        auto& names = out[type];
        int start = 0;

        while (start < group.size()) {
            auto end = group.find('^', start);
            if (end == std::string::npos) {
                end = group.size();
            }

            auto tilde = group.find('~', start);
            if (tilde != std::string::npos && tilde < end) {
                int id = numFromString<int>(group.substr(start, tilde - start)).unwrapOrDefault();

                auto name = sanitizeIDName(group.substr(tilde + 1, end - tilde - 1));
                if (id > 0 && !name.empty()) {
                    names[id] = std::move(name);
                }
            }
            start = end + 1;
        }
    });
}

void OptimizedLoading::parseIDNameOrder(geode::ZStringView text, std::unordered_map<int, std::vector<int>>& out) {
    out.clear();
    forEachTypeGroup(text, [&] (int type, std::string_view group) {
        auto& ids = out[type];
        ids.clear();

        std::unordered_set<int> seen{};
        int start = 0;

        while (start < group.size() && ids.size() < 500) {
            auto end = group.find('^', start);
            if (end == std::string::npos) {
                end = group.size();
            }
            int id = numFromString<int>(group.substr(start, end - start)).unwrapOrDefault();
            if (id > 0 && seen.insert(id).second) {
                ids.push_back(id);
            }
            start = end + 1;
        }
    });
}

void OptimizedLoading::parseTextPairs(geode::ZStringView text, std::map<std::pair<int, int>, std::string>& out) {
    out.clear();
    if (text.empty()) return;

    auto bar = text.find('|');
    if (bar == std::string::npos || 2 <= numFromString<int>(text.substr(0, bar)).unwrapOrDefault()) return;

    for (const auto& entry : utils::string::splitView(text.substr(bar + 1), "|")) {
        if (static_cast<int>(out.size()) > 999) break;

        auto parts = utils::string::splitView(entry, ":");
        if (parts.size() < 3) continue;

        int a = numFromString<int>(parts[0]).unwrapOrDefault();
        int b = numFromString<int>(parts[1]).unwrapOrDefault();

        if (a < 1 || b < 1 || parts[2].empty()) continue;
        out[std::make_pair(a, b)] = parts[2];
    }
}

void OptimizedLoading::setupColorAction(ColorAction* action, std::string_view value) {
    auto map = splitStringToMap(value, '_');

    action->m_fromColor = ColorSetting(1, 2, 3);
    action->m_toColor = ColorSetting(11, 12, 13);
    action->m_playerColor = IntSetting(4);
    action->m_duration = FloatSetting(16);

    if (action->m_colorID == 0) {
        action->m_colorID = IntSetting(6);
    }

    action->m_blending = FloatSetting(5) != 0.0;
    action->m_copyOpacity = IntSetting(17) != 0;
    action->m_fromOpacity = 1.f;

    if (0 < IntSetting(8)) {
        action->m_fromOpacity = FloatSetting(7);
    }

    action->m_toOpacity = FloatSetting(15);
    action->m_copyID = IntSetting(9);
    action->m_copyHSV = HSVSetting(10);
    action->m_deltaTime = FloatSetting(14);
    action->m_paused = IntSetting(19) != 0;
}

void OptimizedLoading::setupEffectManagerFromString(GJEffectManager* manager, geode::ZStringView str) {
    auto parts = utils::string::splitView(str, "|");

    for (auto& part : parts) {
        if (part.empty()) continue;

        auto action = ColorAction::create();
        setupColorAction(action, part);

        if (action->m_colorID < 1102) {
            manager->setColorAction(action, action->m_colorID);
        }
    }
}

LevelSettingsObject* OptimizedLoading::createSettings(const geode::utils::StringMap<std::string>& map) {
    auto settings = new LevelSettingsObject(ZeroConstructor);
    tinker::utils::tools::construct(static_cast<CCNode*>(settings));

    settings->init();
    settings->autorelease();

    settings->m_songOffset = FloatSetting(kA13);
    settings->m_guidelineString = StringSetting(kA14);
    settings->m_fadeIn = BoolSetting(kA15);
    settings->m_fadeOut = BoolSetting(kA16);
    settings->m_startMode = IntSetting(kA2);
    settings->m_startMini = BoolSetting(kA3);
    settings->m_startDual = BoolSetting(kA8);
    settings->m_twoPlayerMode = BoolSetting(kA10);
    settings->m_platformerMode = BoolSetting(kA22);
    settings->m_isFlipped = BoolSetting(kA11);
    settings->m_propertykA23 = BoolSetting(kA23);
    settings->m_propertykA24 = BoolSetting(kA24);
    settings->m_startSpeed = EnumSetting(Speed, kA4);
    settings->m_backgroundIndex = IntSetting(kA6);
    settings->m_middleGroundIndex = IntSetting(kA25);
    settings->m_groundIndex = IntSetting(kA7);
    settings->m_groundLineIndex = IntSetting(kA17);
    settings->m_fontIndex = IntSetting(kA18);
    settings->m_startsWithStartPos = BoolSetting(kA9);
    settings->m_colorPage = IntSetting(kS39);
    settings->m_targetOrder = IntSetting(kA19);
    settings->m_targetChannel = IntSetting(kA26);
    settings->m_reverseGameplay = BoolSetting(kA20);
    settings->m_disableStartPos = BoolSetting(kA21);
    settings->m_allowMultiRotation = BoolSetting(kA27);
    settings->m_enable22Changes = BoolSetting(kA40);
    settings->m_enableImpulseFix = BoolSetting(kA48);
    settings->m_allowStaticRotate = BoolSetting(kA41);
    settings->m_reverseSync = BoolSetting(kA42);
    settings->m_mirrorMode = BoolSetting(kA63);
    settings->m_showEditorTime = BoolSetting(kA57);
    settings->m_showEditorTimeCopies = BoolSetting(kA58);
    settings->m_rotateGameplay = BoolSetting(kA29);
    settings->m_enablePlayerSqueeze = BoolSetting(kA31);
    settings->m_fixGravityBug = BoolSetting(kA32);
    settings->m_fixNegativeScale = BoolSetting(kA33);
    settings->m_fixRobotJump = BoolSetting(kA34);
    settings->m_dynamicLevelHeight = BoolSetting(kA37);
    settings->m_sortGroups = BoolSetting(kA38);
    settings->m_fixRadiusCollision = BoolSetting(kA39);
    settings->m_resetCamera = BoolSetting(kA35);
    settings->m_spawnGroup = IntSetting(kA36);
    settings->m_noTimePenalty = BoolSetting(kA43);
    settings->m_propertykA44 = IntSetting(kA44);
    settings->m_decreaseBoostSlide = BoolSetting(kA45);
    settings->m_dontReset = BoolSetting(kA46);
    settings->m_nextFreeID = IntSetting(kA47);
    settings->m_freeMode = BoolSetting(kA49);
    settings->m_online = BoolSetting(kA50);
    settings->m_player2SpawnGroup = IntSetting(kA51);
    settings->m_yVelocity = FloatSetting(kA52);
    settings->m_startPosName = StringSetting(kA53);
    settings->m_spawnGroupID = IntSetting(kA54);

    if (map.contains("kA55")) {
        parseIDNames(StringSetting(kA55), settings->m_namedGroups);
    }
    if (map.contains("kA56")) {
        parseIDNameOrder(StringSetting(kA56), settings->m_namedGroupsOrder);
    }

    for (auto& entry : settings->m_namedGroupsOrder) {
        const auto& names = settings->getIDNames(entry.first);
        std::vector<int> kept;
        for (int id : entry.second) {
            if (names.count(id)) {
                kept.push_back(id);
            }
        }
        entry.second = std::move(kept);
    }

    if (map.contains("kA59")) {
        parseTextPairs(StringSetting(kA59), settings->m_customSFXNames);
    }

    if (map.contains("kA61")) {
        settings->m_sharedSFXPlayerID = IntSetting(kA61);
    }

    if (map.contains("kA62")) {
        settings->m_sharedSFXFolderIDs.clear();
        for (const auto& part : utils::string::splitView(StringSetting(kA62), "|")) {
            settings->m_sharedSFXFolderIDs.insert(numFromString<int>(part).unwrapOrDefault());
        }
    }

    if (map.contains("kA60")) {
        settings->m_sharedSFXData = utils::base64::decodeString(StringSetting(kA60)).unwrapOrDefault();
    }

    if (settings->m_startsWithStartPos) {
        return settings;
    }

    if (map.contains("kS38")) {
        setupEffectManagerFromString(settings->m_effectManager, StringSetting(kS38));
        return settings;
    }

    if (!map.contains("kS29")) {
        if (map.contains("kS1")) {
            static const auto white = ccColor3B{255, 255, 255};
            auto line = white;
            auto object = white;
            auto color1 = white;
            auto color2 = white;
            auto color3 = white;
            auto color4 = white;

            auto bg = ColorSetting(kS1, kS2, kS3);
            auto ground = ColorSetting(kS4, kS5, kS6);

            if (map.contains("kS7")) {
                line = ColorSetting(kS7, kS8, kS9);
                object = ColorSetting(kS10, kS11, kS12);
                color1 = ColorSetting(kS13, kS14, kS15);
                color2 = ColorSetting(kS21, kS22, kS23);
                color3 = ColorSetting(kS24, kS25, kS26);
            }

            int bgPlayer = IntSetting(kS16);
            int groundPlayer = IntSetting(kS17);
            int linePlayer = IntSetting(kS18);
            int objectPlayer = IntSetting(kS19);
            int player1 = IntSetting(kS20);
            int player2 = IntSetting(kS28);
            bool blend1 = BoolSetting(kA5);
            bool blend3 = BoolSetting(kA12);

            auto set = [&] (int id, ccColor3B color, int playerColor) {
                auto action = settings->m_effectManager->getColorAction(id);
                action->m_fromColor = color;
                action->m_playerColor = playerColor;
                return action;
            };

            set(1000, bg, bgPlayer);
            set(1001, ground, groundPlayer);
            set(1002, line, linePlayer)->m_blending = true;
            set(1004, object, objectPlayer);
            set(1, color1, player1)->m_blending = blend1;
            set(2, color2, player2);

            auto action3 = settings->m_effectManager->getColorAction(3);
            action3->m_fromColor = color3;
            action3->m_blending = blend3;
            settings->m_effectManager->getColorAction(4)->m_fromColor = color4;
        }
        return settings;
    }

    auto manager = settings->m_effectManager;
    setupColorAction(manager->getColorAction(1000), StringSetting(kS29));
    setupColorAction(manager->getColorAction(1001), StringSetting(kS30));

    auto line = manager->getColorAction(1002);
    setupColorAction(line, StringSetting(kS31));
    line->m_blending = true;

    setupColorAction(manager->getColorAction(1004), StringSetting(kS32));
    setupColorAction(manager->getColorAction(1), StringSetting(kS33));
    setupColorAction(manager->getColorAction(2), StringSetting(kS34));
    setupColorAction(manager->getColorAction(3), StringSetting(kS35));
    setupColorAction(manager->getColorAction(4), StringSetting(kS36));
    setupColorAction(manager->getColorAction(1003), StringSetting(kS37));
    return settings;
}

void OptimizedLoading::preCustomSetup(GameObject* object) {
    auto& data = OptimizedLoading::s_baseObjectData[object->m_objectID];
    object->m_zFixedZLayer = data.fixedZLayer;
    object->m_isInvisible = data.isInvisible;
    object->m_isInvisibleBlock = data.isInvisibleBlock;
    object->m_particleUseObjectColor = data.particleUseObjectColor;
    object->m_objectType = data.objectType;
    
    if (object->m_zFixedZLayer) {
        object->m_zLayer = ZLayer::Default;
    }
}

GameObject* OptimizedLoading::objectFromVector(std::vector<std::string>& values, std::vector<void*>& exists, bool lowDetail) {
    bool highDetail = BoolProperty(103);
    if (lowDetail && highDetail) return nullptr;

    int legacyID = -1;
    int id = 0;

    if (exists[1]) {
        int key = IntProperty(1);
        switch (key) {
            case 677: {
                id = 1736;
                break;
            }
            case 104: {
                id = 915;
                legacyID = key;
                break;
            }
            case 221: case 717: case 718: case 743: {
                id = 899;
                legacyID = key;
                break;
            }
            case 675: {
                id = 1734;
                break;
            }
            case 676: {
                id = 1735;
                break;
            }
            case 1008: {
                id = 1292;
                break;
            }
            default: {
                id = key;
                if (key >= 1964 && key <= 2011) {
                    id = 1964;
                }
                break;
            }
        }
    }

    auto object = OptimizedLoading::createWithKey(id);
    if (!object) return nullptr;

    float x = FloatProperty(2);
    float y = FloatProperty(3) + 90.f;
    int editorLayer = IntProperty(20);
    int editorLayer2 = IntProperty(61);

    object->m_objectID = id;

    if (id == 9 || id == 1715) {
        object->m_defaultZOrder = 2;
    }
    if (id == 1704 || id == 1751) {
        static_cast<EffectGameObject*>(object)->m_isTouchTriggered = true;
    }
    if (id == 2063 || id == 2065) {
        static_cast<EnhancedGameObject*>(object)->m_hasCustomAnimation = true;
    }

    // teleport portal objects
    if (id == 747 || id == 749 || id == 2064 || id == 2902 || id == 3027) {
        static_cast<EffectGameObject*>(object)->m_isTouchTriggered = true;
    }

    // teleport trigger
    if (id == 3022) {
        static_cast<EffectGameObject*>(object)->m_isTouchTriggered = false;
    }

    // gradient trigger
    if (id == 2903) {
        static_cast<GradientTriggerObject*>(object)->m_blendingLayer = 1;
    }

    preCustomSetup(object);

    if (id == 3032) {
        auto keyframeTrigger = static_cast<KeyframeGameObject*>(object);
        keyframeTrigger->m_shadowObjects = CCArray::create();
        keyframeTrigger->m_shadowObjects->retain();
    }

    if (!object->m_zFixedZLayer) {
        object->m_zLayer = EnumProperty(ZLayer, 24);
    }

    object->m_zOrder = IntProperty(25);
    object->m_isHighDetail = highDetail;
    object->addToGroup(IntProperty(26));
    object->addToGroup(IntProperty(33));
    object->m_linkedGroup = IntProperty(108);
    object->m_isNoTouch = BoolProperty(121);
    object->m_enterChannel = std::clamp(IntProperty(343), 0, 100);
    object->m_objectMaterial = IntProperty(446);

    if (exists[57]) {
        const auto& groupList = values[57];

        if (!object->m_groups) {
            object->createGroupContainer(10);
        }

        auto groups = utils::string::splitView(values[57], ".");
        for (auto& group : groups) {
            if (object->m_groupCount >= 10) break;

            (*object->m_groups)[object->m_groupCount++] = numFromString<short>(group).unwrapOrDefault();
        }
    }

    object->m_hasGroupParent = BoolProperty(34);
    object->m_hasAreaParent = BoolProperty(279);

    object->m_isDontFade = BoolProperty(64);
    object->m_isDontEnter = BoolProperty(67);
    object->m_hasNoEffects = BoolProperty(116);
    object->m_hasNoParticles = BoolProperty(507);
    object->m_mainColorKeyIndex = IntProperty(155);
    object->m_detailColorKeyIndex = IntProperty(156);
    object->m_isPassable = BoolProperty(134);
    object->m_isHide = BoolProperty(135);
    object->m_isNonStickX = BoolProperty(136);
    object->m_isNonStickY = BoolProperty(289);
    object->m_isExtraSticky = BoolProperty(495);
    object->m_isDontBoostY = BoolProperty(496);
    object->m_isDontBoostX = BoolProperty(509);
    object->m_isScaleStick = BoolProperty(356);
    object->m_isIceBlock = BoolProperty(137);
    object->m_isGripSlope = BoolProperty(193);
    object->m_hasNoAudioScale = BoolProperty(372);
    object->m_customColorType = IntProperty(497);
    object->m_hasExtendedCollision = BoolProperty(511);

    // temporary LabelGameObject and TextGameObject block
    if (object->m_objectID != 1615 || object->m_objectID == 914) {
        object->customObjectSetup(values, exists);
    }

    object->m_startFlipX = BoolProperty(4);
    object->m_startFlipY = BoolProperty(5);
    object->m_editorLayer = editorLayer;
    object->m_editorLayer2 = editorLayer2;
    object->m_hasNoGlow = BoolProperty(96);

    if (legacyID != -1) {
        if (legacyID == 104) {
            static_cast<EffectGameObject*>(object)->m_usesBlending = true;
        }
        else if (legacyID == 221) {
            object->m_targetColor = 1;
        }
        else if (legacyID == 717) {
            object->m_targetColor = 2;
        }
        else if (legacyID == 718) {
            object->m_targetColor = 3;
        }
        else if (legacyID == 743) {
            object->m_targetColor = 4;
        }
    }

    return object;
}

#define ObjCase(className, enumName) \
case ObjectClass :: enumName: { \
    object = new className(); \
    break; \
}

#define Obj(className) \
    ObjCase(className, className)

GameObject* OptimizedLoading::createWithKey(int id) {
    GameObject* object = nullptr;
    switch (ObjectClassForKey(id)) {
        Obj(GameObject);
        Obj(EffectGameObject);
        Obj(EnhancedGameObject);
        Obj(EnterEffectObject);
        Obj(StartPosObject);
        Obj(RingObject);
        ObjCase(RingObject, RingObject1);
        Obj(TeleportPortalObject);
        ObjCase(TeleportPortalObject, TeleportTrigger);
        Obj(EnhancedTriggerObject);
        Obj(TextGameObject);
        Obj(AnimatedGameObject);
        Obj(SpawnTriggerGameObject);
        Obj(CountTriggerGameObject);
        Obj(LabelGameObject);
        Obj(TriggerControlGameObject);
        Obj(DashRingObject);
        Obj(PlayerControlGameObject);
        Obj(SongTriggerGameObject);
        Obj(CameraTriggerGameObject);
        Obj(SpecialAnimGameObject);
        Obj(CheckpointGameObject);
        Obj(ParticleGameObject);
        Obj(TransformTriggerGameObject);
        Obj(RandTriggerGameObject);
        Obj(ForceBlockGameObject);
        Obj(SmartGameObject);
        Obj(GameOptionsTrigger);
        Obj(RotateGameplayGameObject);
        Obj(GradientTriggerObject);
        Obj(ShaderGameObject);
        Obj(AdvancedFollowTriggerObject);
        Obj(ArtTriggerGameObject);
        Obj(KeyframeGameObject);
        Obj(KeyframeAnimTriggerObject);
        Obj(EndTriggerGameObject);
        Obj(SFXTriggerGameObject);
        Obj(EventLinkTrigger);
        Obj(SequenceTriggerGameObject);
        Obj(SpawnParticleGameObject);
        Obj(UISettingsGameObject);
        Obj(TimerTriggerGameObject);
        Obj(ItemTriggerGameObject);
        Obj(AudioLineGuideGameObject);
        Obj(ObjectControlGameObject);
        Obj(AdvancedFollowEditObject);
        case ObjectClass::ProgressGameObject: {
            object = new ProgressGameObject(ZeroConstructor);
            tinker::utils::tools::construct(object);
            break;
        }
    }
    if (object) {
        object->m_objectID = id;
    }

    initObject(object);

    return object;
}

void OptimizedLoading::initObject(GameObject* object) {
    auto& data = s_baseObjectData[object->m_objectID];

    auto spriteInit = [] (CCSprite* sprite, CCSpriteFrame* frame) {
        if (!sprite->CCNodeRGBA::init()) return false;
        sprite->m_pobBatchNode = nullptr;
        
        sprite->m_bRecursiveDirty = false;
        sprite->setDirty(false);

        sprite->m_bOpacityModifyRGB = true;
        
        sprite->m_sBlendFunc.src = CC_BLEND_SRC;
        sprite->m_sBlendFunc.dst = CC_BLEND_DST;

        sprite->m_bFlipX = false;
        sprite->m_bFlipY = false;
        
        sprite->m_obAnchorPoint = CCPoint{0.5f, 0.5f};

        sprite->m_bHasChildren = false;
        
        memset(&sprite->m_sQuad, 0, sizeof(sprite->m_sQuad));
        
        auto tmpColor = ccColor4B{255, 255, 255, 255};
        sprite->m_sQuad.bl.colors = tmpColor;
        sprite->m_sQuad.br.colors = tmpColor;
        sprite->m_sQuad.tl.colors = tmpColor;
        sprite->m_sQuad.tr.colors = tmpColor;

        sprite->m_pShaderProgram = CCShaderCache::sharedShaderCache()->programForKey(kCCShader_PositionTextureColor);
        sprite->m_pShaderProgram->retain();
        
        sprite->m_pobTexture = frame->getTexture();
        sprite->m_pobTexture->retain();

        struct _CCSprite : public CCSprite {
            void updateBlendFunc() {
                CCSprite::updateBlendFunc();
            }
        };

        static_cast<_CCSprite*>(static_cast<CCSprite*>(sprite))->updateBlendFunc();

        sprite->setTextureRect(frame->getRect(), frame->isRotated(), frame->getRect().size);
        sprite->setBatchNode(nullptr);
        return true;
    };

    auto gm = GameManager::get();

    auto commonSetup = [&] {
        object->m_editorEnabled = gm->m_editorEnabled;
        if (!object->m_editorEnabled && gm->m_playLayer) {
            object->m_goEffectManager = gm->m_playLayer->m_effectManager;
        }
        if (!object->m_baseColor) {
            object->m_baseColor = new GJSpriteColor();
            object->m_baseColor->m_opacity = 1.f;
            object->m_baseColor->m_baseOpacity = 1.f;
            object->m_baseColor->m_hsv = ccHSVValue{0.f, 1.f, 1.f, false, false};
            object->m_baseColor->m_customColor = ccColor3B{255, 255, 255};
        }
        object->m_baseColor->m_defaultColorID = 1004;
        object->m_baseColor->m_colorID = 0;
        object->m_opacityMod = 1.f;
        object->m_defaultZOrder = 2;
        object->m_enterType = -1;
        object->m_exitType = -1;
        object->m_unk3E8 = true;
        //object->m_varianceIndex = object->nextVarianceIndex();

        object->m_width = object->getTextureRect().size.width;
        object->m_height = object->getTextureRect().size.height;
        object->m_spriteWidthScale = 1.f;
        object->m_spriteHeightScale = 1.f;
        object->assignUniqueID();
        object->m_startScaleX = 1.f;
        object->m_startScaleY = 1.f;
        object->m_startRotationX = 0.f;
        object->m_startRotationY = 0.f;
        object->m_isActivated = false;
        object->m_isDirty = true;
        object->m_isObjectRectDirty = true;
    };

    auto effectInit = [&] {
        auto obj = static_cast<EffectGameObject*>(object);
        obj->setObjType(CCObjectType::GameObject);
        if (spriteInit(object, data.frame)) {
            commonSetup();
            obj->m_bDisableScheduling = false;
            obj->m_classType = static_cast<GameObjectClassType>(1);
            return true;
        }
        return false;
    };

    switch (ObjectClassForKey(object->m_objectID)) {
        case ObjectClass::GameObject: {
            object->setObjType(CCObjectType::GameObject);
            if (spriteInit(object, data.frame)) {
                commonSetup();
                object->m_bDisableScheduling = true;
            }
            break;
        }
        case ObjectClass::EffectGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::EnhancedGameObject: {
            auto obj = static_cast<EnhancedGameObject*>(object);
            obj->setObjType(CCObjectType::GameObject);
            if (spriteInit(object, data.frame)) {
                commonSetup();
                obj->m_classType = static_cast<GameObjectClassType>(4);
                obj->m_bDisableScheduling = false;
            }
            break;
        }
        case ObjectClass::EnterEffectObject: {
            auto obj = static_cast<EnterEffectObject*>(object);
            if (effectInit()) {
                obj->m_objectType = GameObjectType::EnterEffectObject;
                obj->m_unk390 = 45;
            }
            break;
        }
        case ObjectClass::StartPosObject: {
            auto obj = static_cast<StartPosObject*>(object);
            if (effectInit()) {
                obj->m_startSettings->m_startsWithStartPos = true;
            }
            break;
        }
        case ObjectClass::RingObject: {
            effectInit();
            break;
        }
        case ObjectClass::RingObject1: {
            auto obj = static_cast<RingObject*>(object);
            if (effectInit()) {
                obj->m_classType = GameObjectClassType::Effect;
            }
            break;
        }
        case ObjectClass::TeleportPortalObject: {
            auto obj = static_cast<TeleportPortalObject*>(object);
            effectInit();
            break;
        }
        case ObjectClass::TeleportTrigger: {
            auto obj = static_cast<TeleportPortalObject*>(object);
            effectInit();
            break;
        }
        case ObjectClass::EnhancedTriggerObject: {
            effectInit();
            break;
        }
        case ObjectClass::TextGameObject: {
            /*auto obj = static_cast<TextGameObject*>(object);
            int font = std::min(gm->m_loadedFont, 59);
            std::string fontFile;
            if (font < 1) {
                gm->loadFont(0);
                fontFile = "bigFont.png";
            }
            else {
                gm->loadFont(font);
                fontFile = fmt::format("gjFont{:02}.png", font).c_str();
            }

            obj->m_eObjType = static_cast<CCObjectType>(13);
            if (obj->initWithTexture(CCTextureCache::get()->addImage(fontFile.c_str(), false))) {
                commonSetup();
            }
            break;*/
        }
        case ObjectClass::AnimatedGameObject: {
            auto obj = static_cast<AnimatedGameObject*>(object);
            // todo scary init, very thread unsafe
            //obj->init(object->m_objectID);
            break;
        }
        case ObjectClass::SpawnTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::CountTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::LabelGameObject: {
            auto obj = static_cast<LabelGameObject*>(object);
            obj->setObjType(CCObjectType::GameObject);
            if (spriteInit(object, data.frame)) {
                commonSetup();
                obj->m_bDisableScheduling = false;
            }
            break;
        }
        case ObjectClass::TriggerControlGameObject: {
            auto obj = static_cast<TriggerControlGameObject*>(object);
            obj->m_triggerControlFrame = data.frameName;
            effectInit();
            break;
        }
        case ObjectClass::DashRingObject: {
            effectInit();
            break;
        }
        case ObjectClass::PlayerControlGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::SongTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::CameraTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::SpecialAnimGameObject: {
            auto obj = static_cast<SpecialAnimGameObject*>(object);
            obj->m_eObjType = static_cast<CCObjectType>(13);
            if (spriteInit(object, data.frame)) {
                commonSetup();
                obj->m_classType = static_cast<GameObjectClassType>(4);
            }
            break;
        }
        case ObjectClass::CheckpointGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::ParticleGameObject: {
            auto obj = static_cast<ParticleGameObject*>(object);
            obj->setObjType(CCObjectType::GameObject);
            if (spriteInit(object, data.frame)) {
                commonSetup();
                obj->m_classType = static_cast<GameObjectClassType>(4);
                obj->m_bDisableScheduling = false;
            }
            break;
        }
        case ObjectClass::TransformTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::RandTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::ForceBlockGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::SmartGameObject: {
            auto obj = static_cast<SmartGameObject*>(object);
            obj->m_eObjType = static_cast<CCObjectType>(13);
            if (spriteInit(object, data.frame)) {
                commonSetup();
                obj->m_smartFrame = data.frameName;
                obj->m_classType = GameObjectClassType::Smart;
                obj->m_bDisableScheduling = false;
            }
            break;
        }
        case ObjectClass::GameOptionsTrigger: {
            effectInit();
            break;
        }
        case ObjectClass::RotateGameplayGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::GradientTriggerObject: {
            effectInit();
            break;
        }
        case ObjectClass::ShaderGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::AdvancedFollowTriggerObject: {
            effectInit();
            break;
        }
        case ObjectClass::ArtTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::KeyframeGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::KeyframeAnimTriggerObject: {
            effectInit();
            break;
        }
        case ObjectClass::EndTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::SFXTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::EventLinkTrigger: {
            effectInit();
            break;
        }
        case ObjectClass::SequenceTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::SpawnParticleGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::UISettingsGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::TimerTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::ItemTriggerGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::AudioLineGuideGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::ObjectControlGameObject: {
            effectInit();
            break;
        }
        case ObjectClass::AdvancedFollowEditObject: {
            effectInit();
            break;
        }
        case ObjectClass::ProgressGameObject: {
            effectInit();
            break;
        }
    }
    
    if (object->m_unk390 == 7) {
        object->m_unk390 = static_cast<int>(object->m_objectType);
    }

    object->customSetup();

    if (data.colorSpriteFrame) {
        object->m_colorSprite = new CCSprite();
        spriteInit(object->m_colorSprite, data.colorSpriteFrame);

        object->m_colorSprite->retain();
        if (!object->m_detailColor) {
            object->m_detailColor = new GJSpriteColor();
            object->m_detailColor->m_defaultColorID = 1;
            object->m_detailColor->m_colorID = 0;
        }
        if (data.dontDraw) object->m_colorSprite->setDontDraw(true);
        if (data.defaultColorChannel >= 0) {
            object->m_detailColor->m_defaultColorID = data.defaultColorChannel;
            object->m_detailColor->m_colorID = 0;
        }
    }
}

void OptimizedLoading::finishObjectSetup(GameObject* object, const RemainingObjectData& data, GJBaseGameLayer* gameLayer) {
    object->autorelease();
    if (object->m_colorSprite) {
        object->m_colorSprite->autorelease();
        object->m_colorSprite->setPosition(object->getPosition());
    }

    if (data.groupParentString) {
        auto parents = data.groupParentString.value();

        if (parents.empty()) {
            object->m_hasGroupParentsString = false;
        }
        else {
            auto groups = utils::string::splitView(parents, ".");
            for (auto group : groups) {
                bool active = group.starts_with("+");
                if (active) {
                    group = group.substr(1);
                }
                int groupID = numFromString<int>(group).unwrapOrDefault();

                gameLayer->promoteGroupParent(object, groupID);
                if (active && !gameLayer->m_groupParents.contains(groupID)) {
                    gameLayer->setGroupParent(object, groupID);
                }
            }
        }
    }

    if (data.scaleX != 0.f) {
        object->updateCustomScaleX(data.scaleX);
    }

    if (data.scaleY != 0.f) {
        object->updateCustomScaleY(data.scaleY);
    }

    if (data.scaleX == 0.f && data.scaleY == 0.f) {
        if (data.scale != 0.f) {
            object->updateCustomScaleX(data.scale);
            object->updateCustomScaleY(data.scale);
        }
    }

    object->m_startScaleX = object->m_scaleX;
    object->m_startScaleY = object->m_scaleY;

    switch (ObjectClassForKey(object->m_objectID)) {
        case ObjectClass::EnhancedGameObject: {
            auto obj = static_cast<EnhancedGameObject*>(object);

            if (obj->m_hasCustomRotation) {
                obj->createRotateAction(obj->m_rotationAngle, 0);
            }
            if (obj->m_hasCustomAnimation && obj->m_animateOnTrigger) {
                obj->setOpacity(0);
            }

            break;
        }
        case ObjectClass::SmartGameObject: {
            auto obj = static_cast<SmartGameObject*>(object);
            obj->updateSmartFrame();
            break;
        }
        case ObjectClass::TextGameObject: {
            auto obj = static_cast<TextGameObject*>(object);

            obj->updateTextKerning(data.kerning);
            if (data.textObjectStr.empty()) {
                obj->updateTextObject(utils::base64::decodeString(data.textObjectStr).unwrapOrDefault(), false);
            }
            break;
        }
        case ObjectClass::TriggerControlGameObject: {
            auto obj = static_cast<TriggerControlGameObject*>(object);
            obj->updateTriggerControlFrame();
            break;
        }
        default: break;
    }

    auto& objData = s_baseObjectData[object->m_objectID];

    // double check if anything uses what is set here in customObjectSetup
    //object->customSetup();

    // not in the editor we don't
    //object->addGlow(objData.frameName);

    object->setupCustomSprites(objData.frameName);

    bool snaps = object->m_objectType == GameObjectType::Solid || object->m_objectType == GameObjectType::Breakable || object->m_objectType == GameObjectType::Slope;

    if (data.rotationX != data.rotationY && (!snaps || object->m_isNoTouch)) {
        object->setRotationX(data.rotationX);
        object->m_startRotationX = object->getRotationX();
        object->setRotationY(data.rotationY);
        object->m_startRotationY = object->getRotationY();
    }
    else {
        float rotation = data.rotation;
        int whole = static_cast<int>(rotation);

        if (snaps && !object->m_isNoTouch && whole != (whole / 90) * 90) {
            rotation = 0.f;
        }

        object->setRotation(rotation);
        object->m_startRotationX = rotation;
        object->m_startRotationY = rotation;
    }

    object->setFlipX(object->m_startFlipX);
    object->setFlipY(object->m_startFlipY);

    object->setStartPos({data.posX, data.posY});
    object->getObjectTextureRect();

    if (object->m_objectID == 142) {
        static_cast<EnhancedGameObject*>(object)->updateUserCoin();
    }

    auto isDefaultHSV = [&] (const ccHSVValue& hsv) {
        return hsv.h == 0.f && hsv.s == 1.f && hsv.v == 1.f &&
            hsv.absoluteSaturation == false && hsv.absoluteBrightness == false;
    };

    if (data.property41) {
        auto& hsv = data.baseHSV;

        if (!isDefaultHSV(hsv)) {
            object->m_baseColor->m_usesHSV = true;
            object->m_baseColor->m_hsv = hsv;
        }
    }
    if (data.property42 && object->m_detailColor) {
        auto& hsv = data.detailHSV;

        if (!isDefaultHSV(hsv)) {
            object->m_detailColor->m_usesHSV = true;
            object->m_detailColor->m_hsv = hsv;
        }
    }

    if (data.legacyColorID != 0 && data.legacyColorID >= 1 && data.legacyColorID <= 8) {
        static const int channels[] = {0, 1005, 1006, 1, 2, 1007, 3, 4, 1003};
        if (!object->m_detailColor) {
            object->m_baseColor->m_colorID = channels[data.legacyColorID];
        }
        else {
            object->m_detailColor->m_colorID = channels[data.legacyColorID];
        }
    }
    else if (data.legacyColorID == 0) {
        if (data.mainColorID != 0) {
            object->m_baseColor->m_colorID = clampColorChannel(data.mainColorID);
        }

        if (data.detailColorID != 0 && object->m_detailColor) {
            object->m_detailColor->m_colorID = clampColorChannel(data.detailColorID);
        }
    }

    object->saveActiveColors();

    object->m_fScaleX = 0.f;
    object->m_fScaleY = 0.f;
    object->setRScaleX(1.f);
    object->setRScaleY(1.f);
}

bool OLLaunchObjectToolbox::init() {
    if (!ObjectToolbox::init()) return false;

    int maxKey = 0;
    for (const auto& [k, v] : m_allKeys) {
        maxKey = std::max(maxKey, k);
    }

    auto& data = OptimizedLoading::s_baseObjectData;

    data[1] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_01_001.png", "", nullptr, nullptr};
    data[2] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_02_001.png", "", nullptr, nullptr};
    data[3] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_03_001.png", "", nullptr, nullptr};
    data[4] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_04_001.png", "", nullptr, nullptr};
    data[5] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_05_001.png", "", nullptr, nullptr};
    data[6] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_06_001.png", "", nullptr, nullptr};
    data[7] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_07_001.png", "", nullptr, nullptr};
    data[8] = {GameObjectType::Hazard, false, false, false, false, false, -1, "spike_01_001.png", "", nullptr, nullptr};
    data[9] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_01_001.png", "", nullptr, nullptr};
    data[10] = {GameObjectType::NormalGravityPortal, true, false, false, false, false, -1, "portal_01_front_001.png", "", nullptr, nullptr};
    data[11] = {GameObjectType::InverseGravityPortal, true, false, false, false, false, -1, "portal_02_front_001.png", "", nullptr, nullptr};
    data[12] = {GameObjectType::CubePortal, true, false, false, false, false, -1, "portal_03_front_001.png", "", nullptr, nullptr};
    data[13] = {GameObjectType::ShipPortal, true, false, false, false, false, -1, "portal_04_front_001.png", "", nullptr, nullptr};
    data[15] = {GameObjectType::Decoration, false, false, false, false, false, -1, "rod_01_001.png", "", nullptr, nullptr};
    data[16] = {GameObjectType::Decoration, false, false, false, false, false, -1, "rod_02_001.png", "", nullptr, nullptr};
    data[17] = {GameObjectType::Decoration, false, false, false, false, false, -1, "rod_03_001.png", "", nullptr, nullptr};
    data[18] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikes_01_001.png", "", nullptr, nullptr};
    data[19] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikes_02_001.png", "", nullptr, nullptr};
    data[20] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikes_03_001.png", "", nullptr, nullptr};
    data[21] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikes_04_001.png", "", nullptr, nullptr};
    data[22] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeNoneBtn_001.png", "", nullptr, nullptr};
    data[23] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFBBtn_001.png", "", nullptr, nullptr};
    data[24] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFTBtn_001.png", "", nullptr, nullptr};
    data[25] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFLBtn_001.png", "", nullptr, nullptr};
    data[26] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFRBtn_001.png", "", nullptr, nullptr};
    data[27] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeSUBtn_001.png", "", nullptr, nullptr};
    data[28] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeSDBtn_001.png", "", nullptr, nullptr};
    data[29] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTintCol01Btn_001.png", "", nullptr, nullptr};
    data[30] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTintCol01Btn_001.png", "", nullptr, nullptr};
    data[31] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eStartPosBtn_001.png", "", nullptr, nullptr};
    data[32] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eGhostEBtn_001.png", "", nullptr, nullptr};
    data[33] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eGhostDBtn_001.png", "", nullptr, nullptr};
    data[34] = {GameObjectType::Solid, false, false, false, false, false, -1, "edit_eStartPosBtn_001.png", "", nullptr, nullptr};
    data[35] = {GameObjectType::YellowJumpPad, false, false, false, false, false, -1, "bump_01_001.png", "", nullptr, nullptr};
    data[36] = {GameObjectType::YellowJumpRing, false, false, false, false, false, -1, "ring_01_001.png", "", nullptr, nullptr};
    data[39] = {GameObjectType::Hazard, false, false, false, false, false, -1, "spike_02_001.png", "", nullptr, nullptr};
    data[40] = {GameObjectType::Solid, false, false, false, false, false, -1, "plank_01_001.png", "", nullptr, nullptr};
    data[41] = {GameObjectType::Decoration, false, false, false, false, false, -1, "chain_01_001.png", "", nullptr, nullptr};
    data[45] = {GameObjectType::InverseMirrorPortal, true, false, false, false, false, -1, "portal_05_front_001.png", "", nullptr, nullptr};
    data[46] = {GameObjectType::NormalMirrorPortal, true, false, false, false, false, -1, "portal_06_front_001.png", "", nullptr, nullptr};
    data[47] = {GameObjectType::BallPortal, true, false, false, false, false, -1, "portal_07_front_001.png", "", nullptr, nullptr};
    data[48] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cloud_01_001.png", "", nullptr, nullptr};
    data[49] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cloud_02_001.png", "", nullptr, nullptr};
    data[50] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_01_001.png", "", nullptr, nullptr};
    data[51] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_02_001.png", "", nullptr, nullptr};
    data[52] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_03_001.png", "", nullptr, nullptr};
    data[53] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_04_001.png", "", nullptr, nullptr};
    data[54] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_05_001.png", "", nullptr, nullptr};
    data[55] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFABtn_001.png", "", nullptr, nullptr};
    data[56] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFALBtn_001.png", "", nullptr, nullptr};
    data[57] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFARBtn_001.png", "", nullptr, nullptr};
    data[58] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFRHBtn_001.png", "", nullptr, nullptr};
    data[59] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeFRHInvBtn_001.png", "", nullptr, nullptr};
    data[60] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_06_001.png", "", nullptr, nullptr};
    data[61] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_04_001.png", "", nullptr, nullptr};
    data[62] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_b_01_001.png", "", nullptr, nullptr};
    data[63] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_b_02_001.png", "", nullptr, nullptr};
    data[64] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_b_03_001.png", "", nullptr, nullptr};
    data[65] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_b_04_001.png", "", nullptr, nullptr};
    data[66] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_b_05_001.png", "", nullptr, nullptr};
    data[67] = {GameObjectType::GravityPad, false, false, false, false, false, -1, "gravbump_01_001.png", "", nullptr, nullptr};
    data[68] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_b_06_001.png", "", nullptr, nullptr};
    data[69] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[70] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_02_001.png", "", nullptr, nullptr};
    data[71] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_03_001.png", "", nullptr, nullptr};
    data[72] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_06_001.png", "", nullptr, nullptr};
    data[73] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_c_05_001.png", "", nullptr, nullptr};
    data[74] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_04_001.png", "", nullptr, nullptr};
    data[75] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_05_001.png", "", nullptr, nullptr};
    data[76] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_02_001.png", "", nullptr, nullptr};
    data[77] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_02_001.png", "", nullptr, nullptr};
    data[78] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_02_001.png", "", nullptr, nullptr};
    data[80] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_d_05_001.png", "", nullptr, nullptr};
    data[81] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_02_001.png", "", nullptr, nullptr};
    data[82] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_sideLine_001.png", "", nullptr, nullptr};
    data[83] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_08_001.png", "", nullptr, nullptr};
    data[84] = {GameObjectType::GravityRing, false, false, false, false, false, -1, "gravring_01_001.png", "", nullptr, nullptr};
    data[85] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cogwheel_01_001.png", "", nullptr, nullptr};
    data[86] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cogwheel_02_001.png", "", nullptr, nullptr};
    data[87] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cogwheel_03_001.png", "", nullptr, nullptr};
    data[88] = {GameObjectType::Hazard, false, false, false, false, false, -1, "sawblade_01_001.png", "", nullptr, nullptr};
    data[89] = {GameObjectType::Hazard, false, false, false, false, false, -1, "sawblade_02_001.png", "", nullptr, nullptr};
    data[90] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[91] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_02_001.png", "", nullptr, nullptr};
    data[92] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_03_001.png", "", nullptr, nullptr};
    data[93] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_06_001.png", "", nullptr, nullptr};
    data[94] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_05_color_001.png", "", nullptr, nullptr};
    data[95] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_04_001.png", "", nullptr, nullptr};
    data[96] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_05_001.png", "", nullptr, nullptr};
    data[97] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cogwheel_04_001.png", "", nullptr, nullptr};
    data[98] = {GameObjectType::Hazard, false, false, false, false, false, -1, "sawblade_03_001.png", "", nullptr, nullptr};
    data[99] = {GameObjectType::RegularSizePortal, true, false, false, false, false, -1, "portal_08_front_001.png", "", nullptr, nullptr};
    data[101] = {GameObjectType::MiniSizePortal, true, false, false, false, false, -1, "portal_09_front_001.png", "", nullptr, nullptr};
    data[103] = {GameObjectType::Hazard, false, false, false, false, false, -1, "spike_03_001.png", "", nullptr, nullptr};
    data[105] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTintCol01Btn_001.png", "", nullptr, nullptr};
    data[106] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_02_chain_01_001.png", "", nullptr, nullptr};
    data[107] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_02_chain_02_001.png", "", nullptr, nullptr};
    data[110] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_chain_02_001.png", "", nullptr, nullptr};
    data[111] = {GameObjectType::UfoPortal, true, false, false, false, false, -1, "portal_10_front_001.png", "", nullptr, nullptr};
    data[113] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_brick_01_001.png", "", nullptr, nullptr};
    data[114] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_brick_02_001.png", "", nullptr, nullptr};
    data[115] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_brick_03_001.png", "", nullptr, nullptr};
    data[116] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_f_01_001.png", "", nullptr, nullptr};
    data[117] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_f_02_001.png", "", nullptr, nullptr};
    data[118] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_f_03_001.png", "", nullptr, nullptr};
    data[119] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_06_001.png", "", nullptr, nullptr};
    data[120] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_f_05_001.png", "", nullptr, nullptr};
    data[121] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_f_06_001.png", "", nullptr, nullptr};
    data[122] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_f_07_001.png", "", nullptr, nullptr};
    data[123] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_01_001.png", "", nullptr, nullptr};
    data[124] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_02_001.png", "", nullptr, nullptr};
    data[125] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_03_001.png", "", nullptr, nullptr};
    data[126] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_04_001.png", "", nullptr, nullptr};
    data[127] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_05_001.png", "", nullptr, nullptr};
    data[128] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_06_001.png", "", nullptr, nullptr};
    data[129] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cloud_03_001.png", "", nullptr, nullptr};
    data[130] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cloud_04_001.png", "", nullptr, nullptr};
    data[131] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cloud_05_001.png", "", nullptr, nullptr};
    data[132] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_arrow_01_001.png", "", nullptr, nullptr};
    data[133] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_exmark_01_001.png", "", nullptr, nullptr};
    data[134] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_art_01_001.png", "", nullptr, nullptr};
    data[135] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_b_01_001.png", "", nullptr, nullptr};
    data[136] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_qmark_01_001.png", "", nullptr, nullptr};
    data[137] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_wheel_01_001.png", "", nullptr, nullptr};
    data[138] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_wheel_02_001.png", "", nullptr, nullptr};
    data[139] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_wheel_03_001.png", "", nullptr, nullptr};
    data[140] = {GameObjectType::PinkJumpPad, false, false, false, false, false, -1, "bump_03_001.png", "", nullptr, nullptr};
    data[141] = {GameObjectType::PinkJumpRing, false, false, false, false, false, -1, "ring_03_001.png", "", nullptr, nullptr};
    data[142] = {GameObjectType::Solid, false, false, false, false, false, -1, "secretCoin_01_001.png", "", nullptr, nullptr};
    data[143] = {GameObjectType::Breakable, false, false, false, false, false, -1, "brick_02_001.png", "", nullptr, nullptr};
    data[144] = {GameObjectType::Hazard, false, false, true, false, false, -1, "invis_spike_01_001.png", "", nullptr, nullptr};
    data[145] = {GameObjectType::Hazard, false, false, true, false, false, -1, "invis_spike_03_001.png", "", nullptr, nullptr};
    data[146] = {GameObjectType::Solid, false, false, true, false, false, -1, "invis_square_01_001.png", "", nullptr, nullptr};
    data[147] = {GameObjectType::Solid, false, false, true, false, false, -1, "invis_plank_01_001.png", "", nullptr, nullptr};
    data[148] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_07_001.png", "", nullptr, nullptr};
    data[149] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_08_001.png", "", nullptr, nullptr};
    data[150] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cross_01_001.png", "", nullptr, nullptr};
    data[151] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikeart_01_001.png", "", nullptr, nullptr};
    data[152] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikeart_02_001.png", "", nullptr, nullptr};
    data[153] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikeart_03_001.png", "", nullptr, nullptr};
    data[154] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikewheel_01_001.png", "", nullptr, nullptr};
    data[155] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikewheel_02_001.png", "", nullptr, nullptr};
    data[156] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikewheel_03_001.png", "", nullptr, nullptr};
    data[157] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_wave_01_001.png", "", nullptr, nullptr};
    data[158] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_wave_02_001.png", "", nullptr, nullptr};
    data[159] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_wave_03_001.png", "", nullptr, nullptr};
    data[160] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[161] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_02_001.png", "", nullptr, nullptr};
    data[162] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_03_001.png", "", nullptr, nullptr};
    data[163] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_06_001.png", "", nullptr, nullptr};
    data[164] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_05_001.png", "", nullptr, nullptr};
    data[165] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_04_001.png", "", nullptr, nullptr};
    data[166] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_05_001.png", "", nullptr, nullptr};
    data[167] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_06_001.png", "", nullptr, nullptr};
    data[168] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[169] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[170] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_01_001.png", "", nullptr, nullptr};
    data[171] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_02_001.png", "", nullptr, nullptr};
    data[172] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_03_001.png", "", nullptr, nullptr};
    data[173] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_04_001.png", "", nullptr, nullptr};
    data[174] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_05_001.png", "", nullptr, nullptr};
    data[175] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_06_001.png", "", nullptr, nullptr};
    data[176] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_07_001.png", "", nullptr, nullptr};
    data[177] = {GameObjectType::Hazard, false, false, false, false, false, -1, "iceSpike_01_001.png", "", nullptr, nullptr};
    data[178] = {GameObjectType::Hazard, false, false, false, false, false, -1, "iceSpike_02_001.png", "", nullptr, nullptr};
    data[179] = {GameObjectType::Hazard, false, false, false, false, false, -1, "iceSpike_03_001.png", "", nullptr, nullptr};
    data[180] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cartwheel_01_001.png", "", nullptr, nullptr};
    data[181] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cartwheel_02_001.png", "", nullptr, nullptr};
    data[182] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cartwheel_03_001.png", "", nullptr, nullptr};
    data[183] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blade_b_01_001.png", "", nullptr, nullptr};
    data[184] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blade_b_02_001.png", "", nullptr, nullptr};
    data[185] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blade_b_03_001.png", "", nullptr, nullptr};
    data[186] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blade_01_001.png", "", nullptr, nullptr};
    data[187] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blade_02_001.png", "", nullptr, nullptr};
    data[188] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blade_03_001.png", "", nullptr, nullptr};
    data[190] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_art_02_001.png", "", nullptr, nullptr};
    data[191] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fakeSpike_01_001.png", "", nullptr, nullptr};
    data[192] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_08_001.png", "", nullptr, nullptr};
    data[193] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_11_001.png", "", nullptr, nullptr};
    data[194] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_09_001.png", "", nullptr, nullptr};
    data[195] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_01_small_001.png", "", nullptr, nullptr};
    data[196] = {GameObjectType::Solid, false, false, false, false, false, -1, "plank_01_small_001.png", "", nullptr, nullptr};
    data[197] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_h_10_001.png", "", nullptr, nullptr};
    data[198] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fakeSpike_02_001.png", "", nullptr, nullptr};
    data[199] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fakeSpike_03_001.png", "", nullptr, nullptr};
    data[200] = {GameObjectType::Modifier, true, false, false, false, false, -1, "boost_01_001.png", "", nullptr, nullptr};
    data[201] = {GameObjectType::Modifier, true, false, false, false, false, -1, "boost_02_001.png", "", nullptr, nullptr};
    data[202] = {GameObjectType::Modifier, true, false, false, false, false, -1, "boost_03_001.png", "", nullptr, nullptr};
    data[203] = {GameObjectType::Modifier, true, false, false, false, false, -1, "boost_04_001.png", "", nullptr, nullptr};
    data[204] = {GameObjectType::Solid, false, false, true, false, false, -1, "invis_plank_01_small_001.png", "", nullptr, nullptr};
    data[205] = {GameObjectType::Hazard, false, false, true, false, false, -1, "invis_spike_02_001.png", "", nullptr, nullptr};
    data[206] = {GameObjectType::Solid, false, false, true, false, false, -1, "invis_square_01_small_001.png", "", nullptr, nullptr};
    data[207] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_01_001.png", "lightsquare_01_01_color_001.png", nullptr, nullptr};
    data[208] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_02_001.png", "lightsquare_01_02_color_001.png", nullptr, nullptr};
    data[209] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_03_001.png", "lightsquare_01_03_color_001.png", nullptr, nullptr};
    data[210] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_04_001.png", "lightsquare_01_04_color_001.png", nullptr, nullptr};
    data[211] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_01_05_color_001.png", "", nullptr, nullptr};
    data[212] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_06_001.png", "lightsquare_01_06_color_001.png", nullptr, nullptr};
    data[213] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_01_07_001.png", "lightsquare_01_07_color_001.png", nullptr, nullptr};
    data[215] = {GameObjectType::Solid, false, false, false, false, false, -1, "colorPlank_01_001.png", "colorPlank_01_color_001.png", nullptr, nullptr};
    data[216] = {GameObjectType::Hazard, false, false, false, false, false, -1, "colorSpike_01_001.png", "colorSpike_01_color_001.png", nullptr, nullptr};
    data[217] = {GameObjectType::Hazard, false, false, false, false, false, -1, "colorSpike_02_001.png", "colorSpike_02_color_001.png", nullptr, nullptr};
    data[218] = {GameObjectType::Hazard, false, false, false, false, false, -1, "colorSpike_03_001.png", "colorSpike_03_color_001.png", nullptr, nullptr};
    data[219] = {GameObjectType::Solid, false, false, false, false, false, -1, "colorPlank_01_small_001.png", "colorPlank_01_small_color_001.png", nullptr, nullptr};
    data[220] = {GameObjectType::Solid, false, false, false, false, false, -1, "colorSquare_01_small_001.png", "colorSquare_01_small_color_001.png", nullptr, nullptr};
    data[222] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_roundCloud_01_001.png", "", nullptr, nullptr};
    data[223] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_roundCloud_02_001.png", "", nullptr, nullptr};
    data[224] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_roundCloud_03_001.png", "", nullptr, nullptr};
    data[225] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_swirve_01_001.png", "", nullptr, nullptr};
    data[226] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_swirve_02_001.png", "", nullptr, nullptr};
    data[227] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_bar_01_001.png", "", nullptr, nullptr};
    data[228] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_bar_02_001.png", "", nullptr, nullptr};
    data[229] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_bar_03_001.png", "", nullptr, nullptr};
    data[230] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_bar_04_001.png", "", nullptr, nullptr};
    data[231] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_smallbar_01_001.png", "", nullptr, nullptr};
    data[232] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_smallbar_02_001.png", "", nullptr, nullptr};
    data[233] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_square_03_01_001.png", "", nullptr, nullptr};
    data[234] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_square_03_02_001.png", "", nullptr, nullptr};
    data[235] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_square_03_03_001.png", "", nullptr, nullptr};
    data[236] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_circle_01_001.png", "", nullptr, nullptr};
    data[237] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_01_001.png", "", nullptr, nullptr};
    data[238] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_02_001.png", "", nullptr, nullptr};
    data[239] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_03_001.png", "", nullptr, nullptr};
    data[240] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_04_001.png", "", nullptr, nullptr};
    data[241] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_05_001.png", "", nullptr, nullptr};
    data[242] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_bar_07_001.png", "", nullptr, nullptr};
    data[243] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_04_02_001.png", "", nullptr, nullptr};
    data[244] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_04_03_001.png", "", nullptr, nullptr};
    data[245] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_f_brick01_001.png", "", nullptr, nullptr};
    data[246] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_f_brick02_001.png", "", nullptr, nullptr};
    data[247] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_02_01_001.png", "lightsquare_02_01_color_001.png", nullptr, nullptr};
    data[248] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_02_02_001.png", "lightsquare_02_02_color_001.png", nullptr, nullptr};
    data[249] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_02_03_001.png", "lightsquare_02_03_color_001.png", nullptr, nullptr};
    data[250] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_02_04_001.png", "lightsquare_02_04_color_001.png", nullptr, nullptr};
    data[251] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_05_color_001.png", "", nullptr, nullptr};
    data[252] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_02_06_001.png", "lightsquare_02_06_color_001.png", nullptr, nullptr};
    data[253] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_02_07_001.png", "lightsquare_02_07_color_001.png", nullptr, nullptr};
    data[254] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_02_08_001.png", "lightsquare_02_08_color_001.png", nullptr, nullptr};
    data[255] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_03_01_001.png", "lightsquare_03_01_color_001.png", nullptr, nullptr};
    data[256] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_03_02_001.png", "lightsquare_03_02_color_001.png", nullptr, nullptr};
    data[257] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_03_03_001.png", "lightsquare_03_03_color_001.png", nullptr, nullptr};
    data[258] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_03_04_001.png", "lightsquare_03_04_color_001.png", nullptr, nullptr};
    data[259] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_03_05_color_001.png", "", nullptr, nullptr};
    data[260] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_03_06_001.png", "lightsquare_03_06_color_001.png", nullptr, nullptr};
    data[261] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_03_07_001.png", "lightsquare_03_07_color_001.png", nullptr, nullptr};
    data[263] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_02_001.png", "lightsquare_04_05_color_001.png", nullptr, nullptr};
    data[264] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_02_001.png", "lightsquare_04_05_color_001.png", nullptr, nullptr};
    data[265] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_02_001.png", "lightsquare_04_05_color_001.png", nullptr, nullptr};
    data[266] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_04_05_color_001.png", "", nullptr, nullptr};
    data[267] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_02_001.png", "lightsquare_04_05_color_001.png", nullptr, nullptr};
    data[268] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_04_sideLine_001.png", "lightsquare_04_05_color_001.png", nullptr, nullptr};
    data[269] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_05_01_001.png", "lightsquare_05_01_color_001.png", nullptr, nullptr};
    data[270] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_05_02_001.png", "lightsquare_05_02_color_001.png", nullptr, nullptr};
    data[271] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_05_03_001.png", "lightsquare_05_03_color_001.png", nullptr, nullptr};
    data[272] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_05_04_001.png", "lightsquare_05_04_color_001.png", nullptr, nullptr};
    data[273] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_05_05_color_001.png", "", nullptr, nullptr};
    data[274] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_05_06_001.png", "lightsquare_05_06_color_001.png", nullptr, nullptr};
    data[275] = {GameObjectType::Solid, false, false, false, false, false, -1, "lightsquare_05_07_001.png", "lightsquare_05_07_color_001.png", nullptr, nullptr};
    data[277] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_05_brick02_001.png", "", nullptr, nullptr};
    data[278] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_05_brick03_001.png", "", nullptr, nullptr};
    data[279] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_square_01_001.png", "", nullptr, nullptr};
    data[280] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_square_02_001.png", "", nullptr, nullptr};
    data[281] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_square_04_001.png", "", nullptr, nullptr};
    data[282] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_square_05_001.png", "", nullptr, nullptr};
    data[283] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_smallbar_03_001.png", "", nullptr, nullptr};
    data[284] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_smallbar_04_001.png", "", nullptr, nullptr};
    data[285] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_smallbar_05_001.png", "", nullptr, nullptr};
    data[286] = {GameObjectType::DualPortal, true, false, false, false, false, -1, "portal_11_front_001.png", "", nullptr, nullptr};
    data[287] = {GameObjectType::SoloPortal, true, false, false, false, false, -1, "portal_12_front_001.png", "", nullptr, nullptr};
    data[289] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[291] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[294] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[295] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[296] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_b_square_01_001.png", "", nullptr, nullptr};
    data[297] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_b_square_02_001.png", "", nullptr, nullptr};
    data[299] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[301] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[305] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_16_001.png", "", nullptr, nullptr};
    data[307] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_17_001.png", "", nullptr, nullptr};
    data[309] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[311] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[315] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[317] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[321] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[323] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[324] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_g_square_01_001.png", "", nullptr, nullptr};
    data[325] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_g_square_02_001.png", "", nullptr, nullptr};
    data[326] = {GameObjectType::Slope, false, false, false, false, false, -1, "triangle_h_01_001.png", "", nullptr, nullptr};
    data[327] = {GameObjectType::Slope, false, false, false, false, false, -1, "triangle_h_02_001.png", "", nullptr, nullptr};
    data[328] = {GameObjectType::Solid, false, false, false, false, false, -1, "triangle_h_square_01_001.png", "", nullptr, nullptr};
    data[329] = {GameObjectType::Solid, false, false, false, false, false, -1, "triangle_h_square_02_001.png", "", nullptr, nullptr};
    data[331] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[333] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[337] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[339] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[343] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[345] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[349] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_16_001.png", "", nullptr, nullptr};
    data[351] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_17_001.png", "", nullptr, nullptr};
    data[353] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[355] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[358] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_g_square_03_001.png", "", nullptr, nullptr};
    data[363] = {GameObjectType::Slope, false, false, false, false, false, -1, "pit_01_slope_01_001.png", "", nullptr, nullptr};
    data[364] = {GameObjectType::Slope, false, false, false, false, false, -1, "pit_01_slope_02_001.png", "", nullptr, nullptr};
    data[365] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_01_low_001.png", "", nullptr, nullptr};
    data[366] = {GameObjectType::Slope, false, false, false, false, false, -1, "pit_04_slope_01_001.png", "", nullptr, nullptr};
    data[367] = {GameObjectType::Slope, false, false, false, false, false, -1, "pit_04_slope_02_001.png", "", nullptr, nullptr};
    data[368] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_04_low_001.png", "", nullptr, nullptr};
    data[369] = {GameObjectType::Solid, false, false, false, false, false, -1, "plank_01_02_001.png", "", nullptr, nullptr};
    data[370] = {GameObjectType::Solid, false, false, false, false, false, -1, "plank_01_03_001.png", "", nullptr, nullptr};
    data[371] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[372] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[373] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank_01_square_01_001.png", "", nullptr, nullptr};
    data[374] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank_01_square_02_001.png", "", nullptr, nullptr};
    data[375] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingBall_01_001.png", "", nullptr, nullptr};
    data[376] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingBall_02_001.png", "", nullptr, nullptr};
    data[377] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingBall_03_001.png", "", nullptr, nullptr};
    data[378] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingBall_04_001.png", "", nullptr, nullptr};
    data[392] = {GameObjectType::Hazard, false, false, false, false, false, -1, "spike_04_001.png", "", nullptr, nullptr};
    data[393] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fakeSpike_04_001.png", "", nullptr, nullptr};
    data[394] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_geometric_01_001.png", "", nullptr, nullptr};
    data[395] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_geometric_02_001.png", "", nullptr, nullptr};
    data[396] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_geometric_03_001.png", "", nullptr, nullptr};
    data[397] = {GameObjectType::Hazard, false, false, false, false, false, -1, "darkblade_01_001.png", "darkblade_01_color_001.png", nullptr, nullptr};
    data[398] = {GameObjectType::Hazard, false, false, false, false, false, -1, "darkblade_02_001.png", "darkblade_02_color_001.png", nullptr, nullptr};
    data[399] = {GameObjectType::Hazard, false, false, false, false, false, -1, "darkblade_03_001.png", "darkblade_03_color_001.png", nullptr, nullptr};
    data[405] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_09_001.png", "", nullptr, nullptr};
    data[406] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grass_01_001.png", "", nullptr, nullptr};
    data[407] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grass_02_001.png", "", nullptr, nullptr};
    data[408] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grass_03_001.png", "", nullptr, nullptr};
    data[409] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_b_01_001.png", "", nullptr, nullptr};
    data[410] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_b_02_001.png", "", nullptr, nullptr};
    data[411] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_b_03_001.png", "", nullptr, nullptr};
    data[412] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_b_04_001.png", "", nullptr, nullptr};
    data[413] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_b_05_001.png", "", nullptr, nullptr};
    data[414] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grass_04_001.png", "", nullptr, nullptr};
    data[419] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikeWave_01_001.png", "", nullptr, nullptr};
    data[420] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikeWave_02_001.png", "", nullptr, nullptr};
    data[421] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_05_001.png", "", nullptr, nullptr};
    data[422] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_05_02_001.png", "", nullptr, nullptr};
    data[446] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_06_001.png", "", nullptr, nullptr};
    data[447] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_06_2_001.png", "", nullptr, nullptr};
    data[448] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pit06wave_01_001.png", "", nullptr, nullptr};
    data[449] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pit06wave_02_001.png", "", nullptr, nullptr};
    data[450] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pillar_01_001.png", "", nullptr, nullptr};
    data[451] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pillar_02_001.png", "", nullptr, nullptr};
    data[452] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pillar_03_001.png", "", nullptr, nullptr};
    data[453] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_c_01_001.png", "d_link_c_01_color_001.png", nullptr, nullptr};
    data[454] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_c_02_001.png", "d_link_c_02_color_001.png", nullptr, nullptr};
    data[455] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_c_03_001.png", "d_link_c_03_color_001.png", nullptr, nullptr};
    data[456] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_c_04_001.png", "d_link_c_04_color_001.png", nullptr, nullptr};
    data[457] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_c_05_001.png", "d_link_c_05_color_001.png", nullptr, nullptr};
    data[458] = {GameObjectType::Hazard, false, false, false, false, false, -1, "colorSpike_04_001.png", "colorSpike_04_color_001.png", nullptr, nullptr};
    data[459] = {GameObjectType::Hazard, false, false, true, false, false, -1, "invis_spike_04_001.png", "", nullptr, nullptr};
    data[460] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_arrow_02_001.png", "", nullptr, nullptr};
    data[461] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_01_001.png", "", nullptr, nullptr};
    data[462] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_02_001.png", "", nullptr, nullptr};
    data[463] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_03_001.png", "", nullptr, nullptr};
    data[464] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_04_001.png", "", nullptr, nullptr};
    data[465] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_05_001.png", "", nullptr, nullptr};
    data[466] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_thorn_06_001.png", "", nullptr, nullptr};
    data[467] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[468] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_02_001.png", "", nullptr, nullptr};
    data[469] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_03_001.png", "", nullptr, nullptr};
    data[470] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_04_001.png", "", nullptr, nullptr};
    data[471] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_05_001.png", "", nullptr, nullptr};
    data[472] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_06_001.png", "", nullptr, nullptr};
    data[473] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_07_001.png", "", nullptr, nullptr};
    data[474] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_08_001.png", "", nullptr, nullptr};
    data[475] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_09_001.png", "", nullptr, nullptr};
    data[476] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_01_001.png", "", nullptr, nullptr};
    data[477] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_02_001.png", "block001_02_color_001.png", nullptr, nullptr};
    data[478] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_03_001.png", "block001_03_color_001.png", nullptr, nullptr};
    data[479] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_04_001.png", "block001_04_color_001.png", nullptr, nullptr};
    data[480] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_05_001.png", "block001_05_color_001.png", nullptr, nullptr};
    data[481] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_06_001.png", "block001_06_color_001.png", nullptr, nullptr};
    data[482] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_07_001.png", "block001_07_color_001.png", nullptr, nullptr};
    data[483] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[484] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[485] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_01_001.png", "block002_01_color_001.png", nullptr, nullptr};
    data[486] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_02_001.png", "block002_02_color_001.png", nullptr, nullptr};
    data[487] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_03_001.png", "block002_03_color_001.png", nullptr, nullptr};
    data[488] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_04_001.png", "block002_04_color_001.png", nullptr, nullptr};
    data[489] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_05_001.png", "block002_05_color_001.png", nullptr, nullptr};
    data[490] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_06_001.png", "block002_06_color_001.png", nullptr, nullptr};
    data[491] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_07_001.png", "block002_07_color_001.png", nullptr, nullptr};
    data[492] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[493] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[494] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_arrow_03_001.png", "", nullptr, nullptr};
    data[495] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_largeSquare_01_001.png", "", nullptr, nullptr};
    data[496] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_largeSquare_02_001.png", "", nullptr, nullptr};
    data[497] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_circle_02_001.png", "", nullptr, nullptr};
    data[498] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_03_chain_01_001.png", "", nullptr, nullptr};
    data[499] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_03_chain_02_001.png", "", nullptr, nullptr};
    data[500] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_swirve_03_001.png", "", nullptr, nullptr};
    data[501] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_swirve_04_001.png", "", nullptr, nullptr};
    data[502] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_09_001.png", "", nullptr, nullptr};
    data[503] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_01_001.png", "", nullptr, nullptr};
    data[504] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_02_001.png", "", nullptr, nullptr};
    data[505] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_03_001.png", "", nullptr, nullptr};
    data[506] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[507] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[508] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[509] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[510] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[511] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[512] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[513] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[514] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[515] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[516] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[517] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[518] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[519] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[520] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[521] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[522] = {GameObjectType::Slope, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[523] = {GameObjectType::Slope, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[524] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[525] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[526] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[527] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[528] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[529] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[530] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[531] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[532] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[533] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[534] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[535] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[536] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[537] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[538] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[539] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[540] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[541] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[542] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[543] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[544] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[545] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[546] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[547] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[548] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[549] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[550] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[551] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[552] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[553] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[554] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[555] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[556] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[557] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[558] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[559] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[560] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[561] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[562] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[563] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[564] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[565] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[566] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[567] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[568] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[569] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[570] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[571] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[572] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[573] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[574] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[575] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[576] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[577] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[578] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[579] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[580] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[581] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[582] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[583] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[584] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[585] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[586] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[587] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[588] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[589] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[590] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[591] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[592] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[593] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[594] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[595] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[596] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[597] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[598] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[599] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[600] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[601] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[602] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[603] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[604] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[605] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[606] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[607] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[608] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[609] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[610] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[611] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[612] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[613] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[614] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[615] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[616] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[617] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[618] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[619] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[620] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[621] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[622] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[623] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[624] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[625] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[626] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[627] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[628] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[629] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[630] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[631] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[632] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[633] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[634] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[635] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[636] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[637] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[638] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[639] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[640] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[641] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part03_001.png", "", nullptr, nullptr};
    data[642] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part04_001.png", "", nullptr, nullptr};
    data[643] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part06_001.png", "", nullptr, nullptr};
    data[644] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part05_001.png", "", nullptr, nullptr};
    data[645] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part01_001.png", "", nullptr, nullptr};
    data[646] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part01_001.png", "", nullptr, nullptr};
    data[647] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part02_001.png", "", nullptr, nullptr};
    data[648] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part01_001.png", "", nullptr, nullptr};
    data[649] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part01_001.png", "", nullptr, nullptr};
    data[650] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part05_001.png", "", nullptr, nullptr};
    data[651] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[652] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[653] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece01_001.png", "", nullptr, nullptr};
    data[654] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece02_001.png", "", nullptr, nullptr};
    data[655] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece03_001.png", "", nullptr, nullptr};
    data[656] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece04_001.png", "", nullptr, nullptr};
    data[657] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece05_001.png", "", nullptr, nullptr};
    data[658] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece06_001.png", "", nullptr, nullptr};
    data[659] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece07_001.png", "", nullptr, nullptr};
    data[660] = {GameObjectType::WavePortal, true, false, false, false, false, -1, "portal_13_front_001.png", "", nullptr, nullptr};
    data[661] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_10_001.png", "", nullptr, nullptr};
    data[662] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_11_001.png", "", nullptr, nullptr};
    data[663] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_12_001.png", "", nullptr, nullptr};
    data[664] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_13_001.png", "", nullptr, nullptr};
    data[665] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[666] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[667] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_07_001.png", "", nullptr, nullptr};
    data[668] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_001_001.png", "", nullptr, nullptr};
    data[669] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_002_001.png", "", nullptr, nullptr};
    data[670] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_003_001.png", "", nullptr, nullptr};
    data[671] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_004_001.png", "", nullptr, nullptr};
    data[672] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_005_001.png", "", nullptr, nullptr};
    data[673] = {GameObjectType::Slope, false, false, true, false, false, -1, "invis_triangle_02_001.png", "", nullptr, nullptr};
    data[674] = {GameObjectType::Slope, false, false, true, false, false, -1, "invis_triangle_04_001.png", "", nullptr, nullptr};
    data[675] = {GameObjectType::Solid, false, false, false, false, false, -1, "blackCogwheel_01_001.png", "", nullptr, nullptr};
    data[676] = {GameObjectType::Solid, false, false, false, false, false, -1, "blackCogwheel_02_001.png", "", nullptr, nullptr};
    data[677] = {GameObjectType::Solid, false, false, false, false, false, -1, "blackCogwheel_03_001.png", "", nullptr, nullptr};
    data[678] = {GameObjectType::Hazard, false, false, false, false, false, -1, "lightBlade_01_001.png", "lightBlade_01_color_001.png", nullptr, nullptr};
    data[679] = {GameObjectType::Hazard, false, false, false, false, false, -1, "lightBlade_02_001.png", "lightBlade_02_color_001.png", nullptr, nullptr};
    data[680] = {GameObjectType::Hazard, false, false, false, false, false, -1, "lightBlade_03_001.png", "lightBlade_03_color_001.png", nullptr, nullptr};
    data[681] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_a_02_001.png", "", nullptr, nullptr};
    data[682] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_a_04_001.png", "", nullptr, nullptr};
    data[683] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_c_02_001.png", "", nullptr, nullptr};
    data[684] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_c_04_001.png", "", nullptr, nullptr};
    data[685] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_d_02_001.png", "", nullptr, nullptr};
    data[686] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_d_04_001.png", "", nullptr, nullptr};
    data[687] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_01_02_color_001.png", "", nullptr, nullptr};
    data[688] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_01_04_color_001.png", "", nullptr, nullptr};
    data[689] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_f_02_001.png", "", nullptr, nullptr};
    data[690] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_f_04_001.png", "", nullptr, nullptr};
    data[691] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_g_02_001.png", "", nullptr, nullptr};
    data[692] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_g_04_001.png", "", nullptr, nullptr};
    data[693] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_01_02_color_001.png", "", nullptr, nullptr};
    data[694] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_01_04_color_001.png", "", nullptr, nullptr};
    data[695] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_02_02_color_001.png", "", nullptr, nullptr};
    data[696] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_02_04_color_001.png", "", nullptr, nullptr};
    data[697] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_03_02_color_001.png", "", nullptr, nullptr};
    data[698] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_03_04_color_001.png", "", nullptr, nullptr};
    data[699] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_04_02_color_001.png", "", nullptr, nullptr};
    data[700] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_04_04_color_001.png", "", nullptr, nullptr};
    data[701] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_05_02_color_001.png", "", nullptr, nullptr};
    data[702] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lighttriangle_05_04_color_001.png", "", nullptr, nullptr};
    data[703] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_slope_01_001.png", "block001_slope_01_color_001.png", nullptr, nullptr};
    data[704] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block001_slope_02_001.png", "block001_slope_02_color_001.png", nullptr, nullptr};
    data[705] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_slope_01_001.png", "block002_slope_01_color_001.png", nullptr, nullptr};
    data[706] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block002_slope_02_001.png", "block002_slope_02_color_001.png", nullptr, nullptr};
    data[707] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_slope_01_001.png", "block003_slope_01_color_001.png", nullptr, nullptr};
    data[708] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_slope_02_001.png", "block003_slope_02_color_001.png", nullptr, nullptr};
    data[709] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[710] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[711] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[712] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[713] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block004_slope_01_001.png", "", nullptr, nullptr};
    data[714] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block004_slope_02_001.png", "", nullptr, nullptr};
    data[715] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block004_slope_01b_001.png", "", nullptr, nullptr};
    data[716] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block004_slope_02b_001.png", "", nullptr, nullptr};
    data[719] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pit_07_shine_001.png", "", nullptr, nullptr};
    data[720] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_07_2_001.png", "", nullptr, nullptr};
    data[721] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pit_07_2_shine_001.png", "", nullptr, nullptr};
    data[722] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece08_001.png", "", nullptr, nullptr};
    data[723] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece09_001.png", "", nullptr, nullptr};
    data[724] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece10_001.png", "", nullptr, nullptr};
    data[725] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_b_01_color_001.png", "", nullptr, nullptr};
    data[726] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[727] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[728] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[729] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[730] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block004_slope_01c_001.png", "", nullptr, nullptr};
    data[731] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block004_slope_02c_001.png", "", nullptr, nullptr};
    data[732] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block004_slope_01d_001.png", "", nullptr, nullptr};
    data[733] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block004_slope_02d_001.png", "", nullptr, nullptr};
    data[734] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece11_001.png", "", nullptr, nullptr};
    data[735] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece12_001.png", "", nullptr, nullptr};
    data[736] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_block04_piece13_001.png", "", nullptr, nullptr};
    data[737] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_12_001.png", "", nullptr, nullptr};
    data[738] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_006_001.png", "", nullptr, nullptr};
    data[739] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part04_001.png", "", nullptr, nullptr};
    data[740] = {GameObjectType::Hazard, false, false, true, false, false, -1, "blade_01_001.png", "", nullptr, nullptr};
    data[741] = {GameObjectType::Hazard, false, false, true, false, false, -1, "blade_02_001.png", "", nullptr, nullptr};
    data[742] = {GameObjectType::Hazard, false, false, true, false, false, -1, "blade_03_001.png", "", nullptr, nullptr};
    data[744] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTintCol01Btn_001.png", "", nullptr, nullptr};
    data[745] = {GameObjectType::RobotPortal, true, false, false, false, false, -1, "portal_14_front_001.png", "", nullptr, nullptr};
    data[747] = {GameObjectType::TeleportPortal, true, false, false, false, false, -1, "portal_15_front_001.png", "", nullptr, nullptr};
    data[749] = {GameObjectType::Decoration, true, false, false, false, false, -1, "portal_16_front_001.png", "", nullptr, nullptr};
    data[752] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_02_001.png", "block005_02_color_001.png", nullptr, nullptr};
    data[753] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_03_001.png", "block005_03_color_001.png", nullptr, nullptr};
    data[754] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_04_001.png", "block005_04_color_001.png", nullptr, nullptr};
    data[755] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_05_001.png", "", nullptr, nullptr};
    data[756] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_06_001.png", "block005_06_color_001.png", nullptr, nullptr};
    data[757] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_07_001.png", "block005_07_color_001.png", nullptr, nullptr};
    data[758] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_08_001.png", "", nullptr, nullptr};
    data[759] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_09_001.png", "block005_09_color_001.png", nullptr, nullptr};
    data[762] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_01_001.png", "block005_slope_01_color_001.png", nullptr, nullptr};
    data[763] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_02_001.png", "block005_slope_02_color_001.png", nullptr, nullptr};
    data[764] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_square_01_001.png", "block005_slope_square_01_color_001.png", nullptr, nullptr};
    data[765] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_square_02_001.png", "block005_slope_square_02_color_001.png", nullptr, nullptr};
    data[766] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_square_03_001.png", "", nullptr, nullptr};
    data[767] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spikeWave_03_001.png", "", nullptr, nullptr};
    data[768] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_05_03_001.png", "", nullptr, nullptr};
    data[769] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005_01_001.png", "plank005_01_color_001.png", nullptr, nullptr};
    data[770] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005_02_001.png", "plank005_02_color_001.png", nullptr, nullptr};
    data[771] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005_slope_01_001.png", "plank005_slope_01_color_001.png", nullptr, nullptr};
    data[772] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005_slope_02_001.png", "plank005_slope_02_color_001.png", nullptr, nullptr};
    data[773] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005_slope_square_01_001.png", "plank005_slope_square_01_color_001.png", nullptr, nullptr};
    data[774] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005_slope_square_02_001.png", "plank005_slope_square_02_color_001.png", nullptr, nullptr};
    data[775] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005_slope_square_03_001.png", "", nullptr, nullptr};
    data[807] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_01_001.png", "", nullptr, nullptr};
    data[808] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_01_001.png", "", nullptr, nullptr};
    data[809] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_02_001.png", "", nullptr, nullptr};
    data[810] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_02_001.png", "", nullptr, nullptr};
    data[811] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_03_001.png", "", nullptr, nullptr};
    data[812] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_03_001.png", "", nullptr, nullptr};
    data[813] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_04_001.png", "", nullptr, nullptr};
    data[814] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_04_001.png", "", nullptr, nullptr};
    data[815] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_05_001.png", "", nullptr, nullptr};
    data[816] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_05_001.png", "", nullptr, nullptr};
    data[817] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_06_001.png", "", nullptr, nullptr};
    data[818] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_06_001.png", "", nullptr, nullptr};
    data[819] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_07_001.png", "", nullptr, nullptr};
    data[820] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_07_001.png", "", nullptr, nullptr};
    data[821] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_08_001.png", "", nullptr, nullptr};
    data[822] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_08_001.png", "", nullptr, nullptr};
    data[823] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_09_001.png", "", nullptr, nullptr};
    data[824] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_09_001.png", "", nullptr, nullptr};
    data[825] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_09_001.png", "", nullptr, nullptr};
    data[826] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_01_001.png", "", nullptr, nullptr};
    data[827] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_01_001.png", "", nullptr, nullptr};
    data[828] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_02_001.png", "", nullptr, nullptr};
    data[829] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_02_001.png", "", nullptr, nullptr};
    data[830] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_square_01_001.png", "", nullptr, nullptr};
    data[831] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_square_01_001.png", "", nullptr, nullptr};
    data[832] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_square_02_001.png", "", nullptr, nullptr};
    data[833] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_square_02_001.png", "", nullptr, nullptr};
    data[841] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_01_001.png", "block007b_01_color_001.png", nullptr, nullptr};
    data[842] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_05_001.png", "", nullptr, nullptr};
    data[843] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_03_001.png", "block007b_03_color_001.png", nullptr, nullptr};
    data[844] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_03_001.png", "", nullptr, nullptr};
    data[845] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_05_001.png", "block007b_05_color_001.png", nullptr, nullptr};
    data[846] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_06_001.png", "block007b_06_color_001.png", nullptr, nullptr};
    data[847] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_07_001.png", "block007b_07_color_001.png", nullptr, nullptr};
    data[848] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_08_001.png", "block007b_08_color_001.png", nullptr, nullptr};
    data[850] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block008_02_001.png", "block008_02_color_001.png", nullptr, nullptr};
    data[853] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block008_03_001.png", "block008_03_color_001.png", nullptr, nullptr};
    data[854] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block008_04_001.png", "block008_04_color_001.png", nullptr, nullptr};
    data[855] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block008_05_001.png", "block008_05_color_001.png", nullptr, nullptr};
    data[856] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block008_06_001.png", "block008_06_color_001.png", nullptr, nullptr};
    data[857] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block008_07_001.png", "block008_07_color_001.png", nullptr, nullptr};
    data[859] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block008_08_001.png", "block008_08_color_001.png", nullptr, nullptr};
    data[861] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_09_001.png", "", nullptr, nullptr};
    data[862] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_10_001.png", "", nullptr, nullptr};
    data[863] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_11_001.png", "", nullptr, nullptr};
    data[867] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_01_001.png", "block009_01_color_001.png", nullptr, nullptr};
    data[868] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_02_001.png", "block009_02_color_001.png", nullptr, nullptr};
    data[869] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_03_001.png", "block009_03_color_001.png", nullptr, nullptr};
    data[870] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_04_001.png", "block009_04_color_001.png", nullptr, nullptr};
    data[871] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_05_001.png", "block009_05_color_001.png", nullptr, nullptr};
    data[872] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_06_001.png", "block009_06_color_001.png", nullptr, nullptr};
    data[873] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_part_01_001.png", "block009_part_01_color_001.png", nullptr, nullptr};
    data[874] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_part_02_001.png", "block009_part_02_color_001.png", nullptr, nullptr};
    data[877] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_slope_01_001.png", "block009_slope_01_color_001.png", nullptr, nullptr};
    data[878] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_slope_02_001.png", "block009_slope_02_color_001.png", nullptr, nullptr};
    data[880] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_01_001.png", "block009b_01_color_001.png", nullptr, nullptr};
    data[881] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_02_001.png", "block009b_02_color_001.png", nullptr, nullptr};
    data[882] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_03_001.png", "block009b_03_color_001.png", nullptr, nullptr};
    data[883] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_04_001.png", "block009b_04_color_001.png", nullptr, nullptr};
    data[884] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_05_001.png", "block009b_05_color_001.png", nullptr, nullptr};
    data[885] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_06_001.png", "block009b_06_color_001.png", nullptr, nullptr};
    data[886] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[887] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[888] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_slope_01_001.png", "block009b_slope_01_color_001.png", nullptr, nullptr};
    data[889] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_slope_02_001.png", "block009b_slope_02_color_001.png", nullptr, nullptr};
    data[890] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_01_001.png", "", nullptr, nullptr};
    data[891] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_02_001.png", "block009c_02_color_001.png", nullptr, nullptr};
    data[893] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_04_001.png", "block009c_04_color_001.png", nullptr, nullptr};
    data[894] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_05_001.png", "block009c_05_color_001.png", nullptr, nullptr};
    data[895] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_slope_01_001.png", "", nullptr, nullptr};
    data[896] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_slope_02_001.png", "", nullptr, nullptr};
    data[899] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTintCol01Btn_001.png", "", nullptr, nullptr};
    data[900] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTintCol01Btn_001.png", "", nullptr, nullptr};
    data[901] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eMoveComBtn_001.png", "", nullptr, nullptr};
    data[902] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[903] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_10_001.png", "block005_10_color_001.png", nullptr, nullptr};
    data[904] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_11_001.png", "block005_11_color_001.png", nullptr, nullptr};
    data[905] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_12_001.png", "", nullptr, nullptr};
    data[906] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grass_05_001.png", "", nullptr, nullptr};
    data[907] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grassArt_01_001.png", "", nullptr, nullptr};
    data[908] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grassArt_02_001.png", "", nullptr, nullptr};
    data[909] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grassArt_03_001.png", "", nullptr, nullptr};
    data[910] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grassArt_04_001.png", "", nullptr, nullptr};
    data[911] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_13_001.png", "", nullptr, nullptr};
    data[914] = {GameObjectType::Decoration, false, false, false, false, false, -1, "edit_eStartPosBtn_001.png", "", nullptr, nullptr};
    data[915] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTintCol01Btn_001.png", "", nullptr, nullptr};
    data[916] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_whiteBlock_01_001.png", "", nullptr, nullptr};
    data[917] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_whiteBlock_02_001.png", "", nullptr, nullptr};
    data[918] = {GameObjectType::AnimatedHazard, false, false, false, false, false, -1, "GJBeast01_01_001.png", "", nullptr, nullptr};
    data[919] = {GameObjectType::Hazard, false, false, false, false, false, -1, "dA_blackSludge_01_001.png", "", nullptr, nullptr};
    data[920] = {GameObjectType::Decoration, false, false, false, false, false, -1, "Fire_03_looped_001.png", "", nullptr, nullptr};
    data[921] = {GameObjectType::Decoration, false, false, false, false, false, -1, "Fire_04_looped_004.png", "", nullptr, nullptr};
    data[923] = {GameObjectType::Decoration, false, false, false, false, false, -1, "Fire_01_looped_001.png", "", nullptr, nullptr};
    data[924] = {GameObjectType::Decoration, false, false, false, false, false, -1, "Fire_02_looped_001.png", "", nullptr, nullptr};
    data[925] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rainbow_01_001.png", "", nullptr, nullptr};
    data[926] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rainbow_02_001.png", "", nullptr, nullptr};
    data[927] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_01_001.png", "", nullptr, nullptr};
    data[928] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_02_001.png", "", nullptr, nullptr};
    data[929] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_03_001.png", "", nullptr, nullptr};
    data[930] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_04_001.png", "", nullptr, nullptr};
    data[931] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_01_001.png", "", nullptr, nullptr};
    data[932] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_06_001.png", "", nullptr, nullptr};
    data[933] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_07_001.png", "", nullptr, nullptr};
    data[934] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_08_001.png", "", nullptr, nullptr};
    data[935] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_01_001.png", "", nullptr, nullptr};
    data[936] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_artCloud_01_001.png", "", nullptr, nullptr};
    data[937] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_artCloud_02_001.png", "", nullptr, nullptr};
    data[938] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_artCloud_03_001.png", "", nullptr, nullptr};
    data[939] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_flower01_01_001.png", "d_flower01_01_color_001.png", nullptr, nullptr};
    data[940] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grassDetail_01_001.png", "", nullptr, nullptr};
    data[941] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grassDetail_02_001.png", "", nullptr, nullptr};
    data[942] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_grassDetail_03_001.png", "", nullptr, nullptr};
    data[943] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[944] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[945] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[946] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[947] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[948] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[949] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[950] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[951] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[952] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_02_001.png", "block005b_02_color_001.png", nullptr, nullptr};
    data[953] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_03_001.png", "block005b_03_color_001.png", nullptr, nullptr};
    data[954] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_04_001.png", "block005b_04_color_001.png", nullptr, nullptr};
    data[955] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_05_001.png", "", nullptr, nullptr};
    data[956] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_06_001.png", "block005b_06_color_001.png", nullptr, nullptr};
    data[957] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_07_001.png", "block005b_07_color_001.png", nullptr, nullptr};
    data[958] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_08_001.png", "", nullptr, nullptr};
    data[959] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_09_001.png", "block005b_09_color_001.png", nullptr, nullptr};
    data[960] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_01_001.png", "block005b_slope_01_color_001.png", nullptr, nullptr};
    data[961] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_02_001.png", "block005b_slope_02_color_001.png", nullptr, nullptr};
    data[964] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_square_01_001.png", "block005b_slope_square_01_color_001.png", nullptr, nullptr};
    data[965] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_square_02_001.png", "block005b_slope_square_02_color_001.png", nullptr, nullptr};
    data[966] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_square_03_001.png", "", nullptr, nullptr};
    data[967] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005b_01_001.png", "plank005b_01_color_001.png", nullptr, nullptr};
    data[968] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005b_02_001.png", "plank005b_02_color_001.png", nullptr, nullptr};
    data[969] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005b_slope_01_001.png", "plank005b_slope_01_color_001.png", nullptr, nullptr};
    data[970] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005b_slope_02_001.png", "plank005b_slope_02_color_001.png", nullptr, nullptr};
    data[971] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005b_slope_square_01_001.png", "plank005b_slope_square_01_color_001.png", nullptr, nullptr};
    data[972] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005b_slope_square_02_001.png", "plank005b_slope_square_02_color_001.png", nullptr, nullptr};
    data[973] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank005b_slope_square_03_001.png", "", nullptr, nullptr};
    data[974] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_10_001.png", "block005b_10_color_001.png", nullptr, nullptr};
    data[975] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_11_001.png", "block005b_11_color_001.png", nullptr, nullptr};
    data[976] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_12_001.png", "", nullptr, nullptr};
    data[977] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_13_001.png", "", nullptr, nullptr};
    data[980] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_01_001.png", "persp_outline_01_001.png", nullptr, nullptr};
    data[981] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_02_001.png", "persp_outline_02_001.png", nullptr, nullptr};
    data[982] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_03_001.png", "persp_outline_03_001.png", nullptr, nullptr};
    data[983] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_04_001.png", "persp_outline_04_001.png", nullptr, nullptr};
    data[984] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_05_001.png", "persp_outline_05_001.png", nullptr, nullptr};
    data[985] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_06_001.png", "persp_outline_06_001.png", nullptr, nullptr};
    data[986] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_07_001.png", "persp_outline_07_001.png", nullptr, nullptr};
    data[987] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_08_001.png", "persp_outline_08_001.png", nullptr, nullptr};
    data[988] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_09_001.png", "persp_outline_09_001.png", nullptr, nullptr};
    data[989] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_07_3_001.png", "", nullptr, nullptr};
    data[990] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pit_07_3_shine_001.png", "", nullptr, nullptr};
    data[991] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_07_4_001.png", "", nullptr, nullptr};
    data[992] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pit_07_4_shine_001.png", "", nullptr, nullptr};
    data[997] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ringSeg_01_001.png", "", nullptr, nullptr};
    data[998] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ringSeg_02_001.png", "", nullptr, nullptr};
    data[999] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ringSeg_03_001.png", "", nullptr, nullptr};
    data[1000] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ringSeg_04_001.png", "", nullptr, nullptr};
    data[1001] = {GameObjectType::Decoration, false, false, false, false, false, 1006, "d_link_d_01_001.png", "d_link_d_01_color_001.png", nullptr, nullptr};
    data[1002] = {GameObjectType::Decoration, false, false, false, false, false, 1006, "d_link_d_02_001.png", "d_link_d_02_color_001.png", nullptr, nullptr};
    data[1003] = {GameObjectType::Decoration, false, false, false, false, false, 1006, "d_link_d_03_001.png", "d_link_d_03_color_001.png", nullptr, nullptr};
    data[1004] = {GameObjectType::Decoration, false, false, false, false, false, 1006, "d_link_d_04_001.png", "d_link_d_04_color_001.png", nullptr, nullptr};
    data[1005] = {GameObjectType::Decoration, false, false, false, false, false, 1006, "d_link_d_05_001.png", "d_link_d_05_color_001.png", nullptr, nullptr};
    data[1006] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_ePulseBtn_001.png", "", nullptr, nullptr};
    data[1007] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eAlphaBtn_001.png", "", nullptr, nullptr};
    data[1009] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_b_02_001.png", "", nullptr, nullptr};
    data[1010] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_b_03_001.png", "", nullptr, nullptr};
    data[1011] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_c_01_001.png", "", nullptr, nullptr};
    data[1012] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_c_02_001.png", "", nullptr, nullptr};
    data[1013] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_c_03_001.png", "", nullptr, nullptr};
    data[1014] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_slope_01_001.png", "", nullptr, nullptr};
    data[1015] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_slope_02_001.png", "", nullptr, nullptr};
    data[1016] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_slope_square_01_001.png", "", nullptr, nullptr};
    data[1017] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_slope_square_02_001.png", "", nullptr, nullptr};
    data[1018] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_slope_square_03_001.png", "", nullptr, nullptr};
    data[1019] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_flashRing_01_001.png", "", nullptr, nullptr};
    data[1020] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_flashRing_02_001.png", "", nullptr, nullptr};
    data[1021] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_flashRing_03_001.png", "", nullptr, nullptr};
    data[1022] = {GameObjectType::GreenRing, false, false, false, false, false, -1, "gravJumpRing_01_001.png", "", nullptr, nullptr};
    data[1024] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[1025] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[1026] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[1027] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[1028] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[1029] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[1030] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[1031] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[1032] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[1033] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_03_001.png", "block005_slope_03_color_001.png", nullptr, nullptr};
    data[1034] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_04_001.png", "block005_slope_04_color_001.png", nullptr, nullptr};
    data[1035] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_square_04_001.png", "block005_slope_square_04_color_001.png", nullptr, nullptr};
    data[1036] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_square_05_001.png", "block005_slope_square_05_color_001.png", nullptr, nullptr};
    data[1037] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_03_001.png", "block005b_slope_03_color_001.png", nullptr, nullptr};
    data[1038] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_04_001.png", "block005b_slope_04_color_001.png", nullptr, nullptr};
    data[1039] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_square_04_001.png", "block005b_slope_square_04_color_001.png", nullptr, nullptr};
    data[1040] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_square_05_001.png", "block005b_slope_square_05_color_001.png", nullptr, nullptr};
    data[1041] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_05_001.png", "", nullptr, nullptr};
    data[1042] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_slope_06_001.png", "", nullptr, nullptr};
    data[1043] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_05_001.png", "", nullptr, nullptr};
    data[1044] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_slope_06_001.png", "", nullptr, nullptr};
    data[1045] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_16_001.png", "", nullptr, nullptr};
    data[1046] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_17_001.png", "", nullptr, nullptr};
    data[1047] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_16_001.png", "", nullptr, nullptr};
    data[1048] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_17_001.png", "", nullptr, nullptr};
    data[1049] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eToggleBtn_001.png", "", nullptr, nullptr};
    data[1050] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_animWave_01_base_001.png", "", nullptr, nullptr};
    data[1051] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_animWave_02_base_001.png", "", nullptr, nullptr};
    data[1052] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_animWave_03_base_001.png", "", nullptr, nullptr};
    data[1053] = {GameObjectType::Decoration, false, false, false, false, false, 1010, "d_animLoading_01_001.png", "d_animLoading_01_color_001.png", nullptr, nullptr};
    data[1054] = {GameObjectType::Decoration, false, false, false, false, false, 1010, "d_animLoading_02_001.png", "d_animLoading_02_color_001.png", nullptr, nullptr};
    data[1055] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pickupCircle_01_001.png", "", nullptr, nullptr};
    data[1056] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pickupCircle_01_001.png", "", nullptr, nullptr};
    data[1057] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pickupCircle_01_001.png", "", nullptr, nullptr};
    data[1058] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spiral_01_001.png", "", nullptr, nullptr};
    data[1059] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spiral_02_001.png", "", nullptr, nullptr};
    data[1060] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spiral_03_001.png", "", nullptr, nullptr};
    data[1061] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_spiral_04_001.png", "", nullptr, nullptr};
    data[1062] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_07_001.png", "block009b_07_color_001.png", nullptr, nullptr};
    data[1063] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[1064] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[1065] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[1066] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[1067] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[1068] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[1069] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[1070] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[1071] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[1075] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part03_001.png", "", nullptr, nullptr};
    data[1076] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part01_001.png", "", nullptr, nullptr};
    data[1077] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part01_001.png", "", nullptr, nullptr};
    data[1078] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_01_small_001.png", "", nullptr, nullptr};
    data[1079] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank007_01_001.png", "", nullptr, nullptr};
    data[1080] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank007_02_001.png", "", nullptr, nullptr};
    data[1081] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank007_03_001.png", "", nullptr, nullptr};
    data[1082] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_01_001.png", "", nullptr, nullptr};
    data[1083] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_02_001.png", "", nullptr, nullptr};
    data[1084] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_03_001.png", "", nullptr, nullptr};
    data[1085] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_04_001.png", "", nullptr, nullptr};
    data[1086] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_05_001.png", "", nullptr, nullptr};
    data[1087] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_06_001.png", "", nullptr, nullptr};
    data[1088] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_07_001.png", "", nullptr, nullptr};
    data[1089] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_08_001.png", "", nullptr, nullptr};
    data[1090] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_09_001.png", "", nullptr, nullptr};
    data[1091] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_01_001.png", "", nullptr, nullptr};
    data[1092] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_02_001.png", "", nullptr, nullptr};
    data[1093] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_square_01_001.png", "", nullptr, nullptr};
    data[1094] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_square_02_001.png", "", nullptr, nullptr};
    data[1095] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_01_small_001.png", "", nullptr, nullptr};
    data[1096] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank007_01_001.png", "", nullptr, nullptr};
    data[1097] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank007_02_001.png", "", nullptr, nullptr};
    data[1098] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank007_03_001.png", "", nullptr, nullptr};
    data[1099] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_001_001.png", "", nullptr, nullptr};
    data[1100] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_002_001.png", "", nullptr, nullptr};
    data[1101] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_003_001.png", "", nullptr, nullptr};
    data[1102] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_004_001.png", "", nullptr, nullptr};
    data[1103] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_005_001.png", "", nullptr, nullptr};
    data[1104] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_006_001.png", "", nullptr, nullptr};
    data[1105] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_007_001.png", "", nullptr, nullptr};
    data[1106] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_008_001.png", "", nullptr, nullptr};
    data[1107] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_009_001.png", "", nullptr, nullptr};
    data[1108] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_slope_02_001.png", "", nullptr, nullptr};
    data[1109] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_001_001.png", "", nullptr, nullptr};
    data[1110] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_012_001.png", "", nullptr, nullptr};
    data[1111] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007_bgcolor_013_001.png", "", nullptr, nullptr};
    data[1112] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_bgcolor_01_001.png", "", nullptr, nullptr};
    data[1113] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_bgcolor_02_001.png", "", nullptr, nullptr};
    data[1114] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_bgcolor_03_001.png", "", nullptr, nullptr};
    data[1115] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_bgcolor_05_001.png", "", nullptr, nullptr};
    data[1116] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_bgcolor_06_001.png", "", nullptr, nullptr};
    data[1117] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_bgcolor_07_001.png", "", nullptr, nullptr};
    data[1118] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block007b_bgcolor_08_001.png", "", nullptr, nullptr};
    data[1120] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_01_001.png", "", nullptr, nullptr};
    data[1122] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_29_001.png", "", nullptr, nullptr};
    data[1123] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_15_001.png", "", nullptr, nullptr};
    data[1124] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_16_001.png", "", nullptr, nullptr};
    data[1125] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_18_001.png", "", nullptr, nullptr};
    data[1126] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_24b_001.png", "", nullptr, nullptr};
    data[1127] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_24b_001.png", "", nullptr, nullptr};
    data[1132] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_22_001.png", "", nullptr, nullptr};
    data[1133] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_23_001.png", "", nullptr, nullptr};
    data[1134] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_25_001.png", "", nullptr, nullptr};
    data[1135] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_26_001.png", "", nullptr, nullptr};
    data[1136] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_27_001.png", "", nullptr, nullptr};
    data[1137] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_28_001.png", "", nullptr, nullptr};
    data[1138] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_12_001.png", "", nullptr, nullptr};
    data[1139] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_13_001.png", "", nullptr, nullptr};
    data[1140] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_03_001.png", "", nullptr, nullptr};
    data[1141] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_04_001.png", "", nullptr, nullptr};
    data[1142] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_05_001.png", "", nullptr, nullptr};
    data[1143] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_06_001.png", "", nullptr, nullptr};
    data[1144] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_07_001.png", "", nullptr, nullptr};
    data[1145] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_08_001.png", "", nullptr, nullptr};
    data[1146] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_09_001.png", "", nullptr, nullptr};
    data[1147] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_10_001.png", "", nullptr, nullptr};
    data[1148] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_11_001.png", "", nullptr, nullptr};
    data[1149] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_12_001.png", "", nullptr, nullptr};
    data[1150] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_13_001.png", "", nullptr, nullptr};
    data[1151] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_14_001.png", "", nullptr, nullptr};
    data[1152] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_15_001.png", "", nullptr, nullptr};
    data[1153] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_g_16_001.png", "", nullptr, nullptr};
    data[1154] = {GameObjectType::Solid, false, false, false, false, false, -1, "smallOutline_01_001.png", "", nullptr, nullptr};
    data[1155] = {GameObjectType::Solid, false, false, false, false, false, -1, "smallOutline_02_001.png", "", nullptr, nullptr};
    data[1156] = {GameObjectType::Solid, false, false, false, false, false, -1, "smallOutline_03_001.png", "", nullptr, nullptr};
    data[1157] = {GameObjectType::Solid, false, false, false, false, false, -1, "smallOutline_04_001.png", "", nullptr, nullptr};
    data[1158] = {GameObjectType::Decoration, false, false, false, false, false, -1, "smallOutline_05_001.png", "", nullptr, nullptr};
    data[1159] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_08_001.png", "block009b_08_color_001.png", nullptr, nullptr};
    data[1160] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_09_001.png", "block009b_09_color_001.png", nullptr, nullptr};
    data[1161] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009b_10_001.png", "block009b_10_color_001.png", nullptr, nullptr};
    data[1162] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_01_001.png", "", nullptr, nullptr};
    data[1163] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_02_001.png", "", nullptr, nullptr};
    data[1164] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_03_001.png", "", nullptr, nullptr};
    data[1165] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_04_001.png", "", nullptr, nullptr};
    data[1166] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_05_001.png", "", nullptr, nullptr};
    data[1167] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_06_001.png", "", nullptr, nullptr};
    data[1168] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_07_001.png", "", nullptr, nullptr};
    data[1169] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_08_001.png", "", nullptr, nullptr};
    data[1170] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_09_001.png", "", nullptr, nullptr};
    data[1171] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_10_001.png", "", nullptr, nullptr};
    data[1172] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_11_001.png", "", nullptr, nullptr};
    data[1173] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_12_001.png", "", nullptr, nullptr};
    data[1174] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_13_001.png", "", nullptr, nullptr};
    data[1175] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_14_001.png", "", nullptr, nullptr};
    data[1176] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_15_001.png", "", nullptr, nullptr};
    data[1177] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_16_001.png", "", nullptr, nullptr};
    data[1178] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_17_001.png", "", nullptr, nullptr};
    data[1179] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_18_001.png", "", nullptr, nullptr};
    data[1180] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_19_001.png", "", nullptr, nullptr};
    data[1181] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_20_001.png", "", nullptr, nullptr};
    data[1182] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_21_001.png", "", nullptr, nullptr};
    data[1183] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_22_001.png", "", nullptr, nullptr};
    data[1184] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_23_001.png", "", nullptr, nullptr};
    data[1185] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_24_001.png", "", nullptr, nullptr};
    data[1186] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_25_001.png", "", nullptr, nullptr};
    data[1187] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_01_001.png", "", nullptr, nullptr};
    data[1188] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_02_001.png", "", nullptr, nullptr};
    data[1189] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_square_01_001.png", "", nullptr, nullptr};
    data[1190] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_square_02_001.png", "", nullptr, nullptr};
    data[1191] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_color_01_001.png", "", nullptr, nullptr};
    data[1192] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_color_02_001.png", "", nullptr, nullptr};
    data[1193] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_color_03_001.png", "", nullptr, nullptr};
    data[1194] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_color_04_001.png", "", nullptr, nullptr};
    data[1195] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_color_05_001.png", "", nullptr, nullptr};
    data[1196] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_color_06_001.png", "", nullptr, nullptr};
    data[1197] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_color_01_001.png", "", nullptr, nullptr};
    data[1198] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_01_color_001.png", "", nullptr, nullptr};
    data[1199] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_02_color_001.png", "", nullptr, nullptr};
    data[1200] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_square_01_color_001.png", "", nullptr, nullptr};
    data[1201] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_square_02_color_001.png", "", nullptr, nullptr};
    data[1202] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThick_01_001.png", "", nullptr, nullptr};
    data[1203] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThick_02_001.png", "", nullptr, nullptr};
    data[1204] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThick_03_001.png", "", nullptr, nullptr};
    data[1205] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineThick_04_001.png", "", nullptr, nullptr};
    data[1206] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineThick_05_001.png", "", nullptr, nullptr};
    data[1207] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineThick_06_001.png", "", nullptr, nullptr};
    data[1208] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThick_07_001.png", "", nullptr, nullptr};
    data[1209] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThick_08_001.png", "", nullptr, nullptr};
    data[1210] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThick_03_001.png", "", nullptr, nullptr};
    data[1220] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThickb_01_001.png", "", nullptr, nullptr};
    data[1221] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThickb_02_001.png", "", nullptr, nullptr};
    data[1222] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThickb_03_001.png", "", nullptr, nullptr};
    data[1223] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineThickb_04_001.png", "", nullptr, nullptr};
    data[1224] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineThickb_05_001.png", "", nullptr, nullptr};
    data[1225] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineThickb_06_001.png", "", nullptr, nullptr};
    data[1226] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThickb_08_001.png", "", nullptr, nullptr};
    data[1227] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThickb_03_001.png", "", nullptr, nullptr};
    data[1228] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_waveBG_001.png", "", nullptr, nullptr};
    data[1229] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_01_001.png", "", nullptr, nullptr};
    data[1230] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_01_001.png", "", nullptr, nullptr};
    data[1231] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_01_001.png", "", nullptr, nullptr};
    data[1232] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_02_001.png", "", nullptr, nullptr};
    data[1233] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_02_001.png", "", nullptr, nullptr};
    data[1234] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_02_001.png", "", nullptr, nullptr};
    data[1235] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_02_001.png", "", nullptr, nullptr};
    data[1236] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_02_001.png", "", nullptr, nullptr};
    data[1237] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_02_001.png", "", nullptr, nullptr};
    data[1238] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_piece_01_001.png", "", nullptr, nullptr};
    data[1239] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_02_001.png", "", nullptr, nullptr};
    data[1240] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block010_06_001.png", "", nullptr, nullptr};
    data[1241] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_02_001.png", "", nullptr, nullptr};
    data[1242] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_06_001.png", "", nullptr, nullptr};
    data[1243] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_07_001.png", "", nullptr, nullptr};
    data[1244] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_08_001.png", "", nullptr, nullptr};
    data[1245] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_10_001.png", "", nullptr, nullptr};
    data[1246] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block008_topcolor_11_001.png", "", nullptr, nullptr};
    data[1247] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1248] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1249] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1250] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1251] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_10_001.png", "", nullptr, nullptr};
    data[1252] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_11_001.png", "", nullptr, nullptr};
    data[1253] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1254] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1255] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1256] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_slope_03_001.png", "", nullptr, nullptr};
    data[1257] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_slope_04_001.png", "", nullptr, nullptr};
    data[1258] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_slope_03_001.png", "", nullptr, nullptr};
    data[1259] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_slope_04_001.png", "", nullptr, nullptr};
    data[1260] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutline_02_001.png", "", nullptr, nullptr};
    data[1261] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineOuter1_01_001.png", "", nullptr, nullptr};
    data[1262] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThick_01_001.png", "", nullptr, nullptr};
    data[1263] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineOuter2_01_001.png", "", nullptr, nullptr};
    data[1264] = {GameObjectType::Solid, false, false, false, false, false, -1, "blockOutlineThickb_01_001.png", "", nullptr, nullptr};
    data[1265] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutlineOuter3_01_001.png", "", nullptr, nullptr};
    data[1266] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_07_001.png", "block009_07_color_001.png", nullptr, nullptr};
    data[1267] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009_08_001.png", "block009_08_color_001.png", nullptr, nullptr};
    data[1268] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSpawnBtn_001.png", "", nullptr, nullptr};
    data[1269] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_c_04_001.png", "", nullptr, nullptr};
    data[1270] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_c_05_001.png", "", nullptr, nullptr};
    data[1271] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_b_04_001.png", "", nullptr, nullptr};
    data[1272] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_b_05_001.png", "", nullptr, nullptr};
    data[1273] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_04_001.png", "", nullptr, nullptr};
    data[1274] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_05_001.png", "", nullptr, nullptr};
    data[1275] = {GameObjectType::Collectible, false, false, false, true, false, -1, "d_key01_001.png", "", nullptr, nullptr};
    data[1276] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "d_keyHole01_001.png", "d_keyHole01_color_001.png", nullptr, nullptr};
    data[1277] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1278] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1279] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1280] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1281] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1282] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1283] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1284] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1285] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1286] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1287] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1288] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1289] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1290] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block009c_base_001.png", "", nullptr, nullptr};
    data[1291] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_06_001.png", "", nullptr, nullptr};
    data[1292] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_b_06_001.png", "", nullptr, nullptr};
    data[1293] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_gradient_c_06_001.png", "", nullptr, nullptr};
    data[1294] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_02b_001.png", "", nullptr, nullptr};
    data[1295] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005_04b_001.png", "", nullptr, nullptr};
    data[1296] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_02b_001.png", "", nullptr, nullptr};
    data[1297] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005b_04b_001.png", "", nullptr, nullptr};
    data[1298] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block003_part01_001.png", "", nullptr, nullptr};
    data[1299] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_02_001.png", "", nullptr, nullptr};
    data[1300] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_03_001.png", "", nullptr, nullptr};
    data[1301] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_04_001.png", "", nullptr, nullptr};
    data[1302] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_10_001.png", "", nullptr, nullptr};
    data[1303] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_11_001.png", "", nullptr, nullptr};
    data[1304] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_06_001.png", "", nullptr, nullptr};
    data[1305] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_01_001.png", "", nullptr, nullptr};
    data[1306] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_02_001.png", "", nullptr, nullptr};
    data[1307] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_square_01_001.png", "", nullptr, nullptr};
    data[1308] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_square_02_001.png", "", nullptr, nullptr};
    data[1309] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_square_03_001.png", "", nullptr, nullptr};
    data[1310] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_02_001.png", "", nullptr, nullptr};
    data[1311] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_03_001.png", "", nullptr, nullptr};
    data[1312] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_04_001.png", "", nullptr, nullptr};
    data[1313] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_10_001.png", "", nullptr, nullptr};
    data[1314] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_11_001.png", "", nullptr, nullptr};
    data[1315] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_06_001.png", "", nullptr, nullptr};
    data[1316] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_01_001.png", "", nullptr, nullptr};
    data[1317] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_02_001.png", "", nullptr, nullptr};
    data[1318] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_square_01_001.png", "", nullptr, nullptr};
    data[1319] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_square_02_001.png", "", nullptr, nullptr};
    data[1320] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block005c_slope_square_03_001.png", "", nullptr, nullptr};
    data[1322] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_26_001.png", "", nullptr, nullptr};
    data[1325] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_square_03_001.png", "", nullptr, nullptr};
    data[1326] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block006_slope_square_04_001.png", "", nullptr, nullptr};
    data[1327] = {GameObjectType::AnimatedHazard, false, false, false, false, false, -1, "GJBeast02_01_001.png", "", nullptr, nullptr};
    data[1328] = {GameObjectType::AnimatedHazard, false, false, false, false, false, -1, "GJBeast03_01_001.png", "", nullptr, nullptr};
    data[1329] = {GameObjectType::Solid, false, false, false, false, false, -1, "secretCoin_2_01_001.png", "", nullptr, nullptr};
    data[1330] = {GameObjectType::DropRing, false, false, false, false, false, -1, "dropRing_01_001.png", "", nullptr, nullptr};
    data[1331] = {GameObjectType::SpiderPortal, true, false, false, false, false, -1, "portal_17_front_001.png", "", nullptr, nullptr};
    data[1332] = {GameObjectType::RedJumpPad, false, false, false, false, false, -1, "bump_02_001.png", "", nullptr, nullptr};
    data[1333] = {GameObjectType::RedJumpRing, false, false, false, false, false, -1, "ring_02_001.png", "", nullptr, nullptr};
    data[1334] = {GameObjectType::Modifier, true, false, false, false, false, -1, "boost_05_001.png", "", nullptr, nullptr};
    data[1338] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[1339] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1340] = {GameObjectType::Solid, false, false, true, false, false, -1, "invisibleOutline_01_001.png", "", nullptr, nullptr};
    data[1341] = {GameObjectType::Slope, false, false, true, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[1342] = {GameObjectType::Slope, false, false, true, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1343] = {GameObjectType::Solid, false, false, true, false, false, -1, "invisibleOutline_b_01_001.png", "", nullptr, nullptr};
    data[1344] = {GameObjectType::Slope, false, false, true, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[1345] = {GameObjectType::Slope, false, false, true, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1346] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eRotateComBtn_001.png", "", nullptr, nullptr};
    data[1347] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eFollowComBtn_001.png", "", nullptr, nullptr};
    data[1348] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_01_001.png", "block011_01_color_001.png", nullptr, nullptr};
    data[1349] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_02_001.png", "block011_02_color_001.png", nullptr, nullptr};
    data[1350] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_03_001.png", "block011_03_color_001.png", nullptr, nullptr};
    data[1351] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_04_001.png", "block011_04_color_001.png", nullptr, nullptr};
    data[1352] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_01_001.png", "block011b_01_color_001.png", nullptr, nullptr};
    data[1353] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_02_001.png", "block011b_02_color_001.png", nullptr, nullptr};
    data[1354] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_03_001.png", "block011b_03_color_001.png", nullptr, nullptr};
    data[1355] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_04_001.png", "block011b_04_color_001.png", nullptr, nullptr};
    data[1356] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_02_001.png", "block011_edge_02_color_001.png", nullptr, nullptr};
    data[1357] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_03_001.png", "block011_edge_03_color_001.png", nullptr, nullptr};
    data[1358] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_04_001.png", "block011_edge_04_color_001.png", nullptr, nullptr};
    data[1359] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_05_001.png", "block011_edge_05_color_001.png", nullptr, nullptr};
    data[1360] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_06_001.png", "block011_edge_06_color_001.png", nullptr, nullptr};
    data[1361] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_07_001.png", "block011_edge_07_color_001.png", nullptr, nullptr};
    data[1362] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_08_001.png", "block011_edge_08_color_001.png", nullptr, nullptr};
    data[1363] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_09_001.png", "block011_edge_09_color_001.png", nullptr, nullptr};
    data[1364] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_10_001.png", "block011_edge_10_color_001.png", nullptr, nullptr};
    data[1365] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_11_001.png", "block011_edge_11_color_001.png", nullptr, nullptr};
    data[1366] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_12_001.png", "", nullptr, nullptr};
    data[1367] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_01_001.png", "", nullptr, nullptr};
    data[1368] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_02_001.png", "", nullptr, nullptr};
    data[1369] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_03_001.png", "", nullptr, nullptr};
    data[1370] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_04_001.png", "", nullptr, nullptr};
    data[1371] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_05_001.png", "", nullptr, nullptr};
    data[1372] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_06_001.png", "", nullptr, nullptr};
    data[1373] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_07_001.png", "", nullptr, nullptr};
    data[1374] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_08_001.png", "", nullptr, nullptr};
    data[1375] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_09_001.png", "", nullptr, nullptr};
    data[1376] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_10_001.png", "", nullptr, nullptr};
    data[1377] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_11_001.png", "", nullptr, nullptr};
    data[1378] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_12_001.png", "", nullptr, nullptr};
    data[1379] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_13_001.png", "", nullptr, nullptr};
    data[1380] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_14_001.png", "", nullptr, nullptr};
    data[1381] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_15_001.png", "", nullptr, nullptr};
    data[1382] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_16_001.png", "", nullptr, nullptr};
    data[1383] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_17_001.png", "", nullptr, nullptr};
    data[1384] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_18_001.png", "", nullptr, nullptr};
    data[1385] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_19_001.png", "", nullptr, nullptr};
    data[1386] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_light_20_001.png", "", nullptr, nullptr};
    data[1387] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_piece_01_001.png", "block011b_piece_01_color_001.png", nullptr, nullptr};
    data[1388] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_piece_02_001.png", "block011b_piece_02_color_001.png", nullptr, nullptr};
    data[1389] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_piece_03_001.png", "block011b_piece_03_color_001.png", nullptr, nullptr};
    data[1390] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_piece_04_001.png", "block011b_piece_04_color_001.png", nullptr, nullptr};
    data[1391] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_piece_05_001.png", "block011b_piece_05_color_001.png", nullptr, nullptr};
    data[1392] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_piece_06_001.png", "block011b_piece_06_color_001.png", nullptr, nullptr};
    data[1393] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_piece_07_001.png", "block011b_piece_07_color_001.png", nullptr, nullptr};
    data[1394] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_piece_08_001.png", "block011b_piece_08_color_001.png", nullptr, nullptr};
    data[1395] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_edge_01_001.png", "block011_edge_01_color_001.png", nullptr, nullptr};
    data[1431] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_01_001.png", "block012_01_color_001.png", nullptr, nullptr};
    data[1432] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_02_001.png", "block012_02_color_001.png", nullptr, nullptr};
    data[1433] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_03_001.png", "block012_03_color_001.png", nullptr, nullptr};
    data[1434] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_04_001.png", "block012_04_color_001.png", nullptr, nullptr};
    data[1435] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_05_001.png", "block012_05_color_001.png", nullptr, nullptr};
    data[1436] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_06_001.png", "block012_06_color_001.png", nullptr, nullptr};
    data[1437] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_07_001.png", "block012_07_color_001.png", nullptr, nullptr};
    data[1438] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_08_001.png", "block012_08_color_001.png", nullptr, nullptr};
    data[1439] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_09_001.png", "block012_09_color_001.png", nullptr, nullptr};
    data[1440] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_10_001.png", "block012_10_color_001.png", nullptr, nullptr};
    data[1441] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_11_001.png", "", nullptr, nullptr};
    data[1442] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_01_001.png", "block012b_01_color_001.png", nullptr, nullptr};
    data[1443] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_02_001.png", "block012b_02_color_001.png", nullptr, nullptr};
    data[1444] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_03_001.png", "block012b_03_color_001.png", nullptr, nullptr};
    data[1445] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_04_001.png", "block012b_04_color_001.png", nullptr, nullptr};
    data[1446] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_05_001.png", "block012b_05_color_001.png", nullptr, nullptr};
    data[1447] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_06_001.png", "block012b_06_color_001.png", nullptr, nullptr};
    data[1448] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_07_001.png", "block012b_07_color_001.png", nullptr, nullptr};
    data[1449] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_08_001.png", "", nullptr, nullptr};
    data[1450] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_09_001.png", "", nullptr, nullptr};
    data[1451] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_10_001.png", "", nullptr, nullptr};
    data[1452] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_11_001.png", "", nullptr, nullptr};
    data[1453] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_light_01_001.png", "", nullptr, nullptr};
    data[1454] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_light_02_001.png", "", nullptr, nullptr};
    data[1455] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_light_03_001.png", "", nullptr, nullptr};
    data[1456] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_light_04_001.png", "", nullptr, nullptr};
    data[1457] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_light_05_001.png", "", nullptr, nullptr};
    data[1458] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_light_06_001.png", "", nullptr, nullptr};
    data[1459] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_light_07_001.png", "", nullptr, nullptr};
    data[1460] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_light_08_001.png", "", nullptr, nullptr};
    data[1461] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_01c_001.png", "block013_01c_color_001.png", nullptr, nullptr};
    data[1462] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_02c_001.png", "block013_02c_color_001.png", nullptr, nullptr};
    data[1463] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_03c_001.png", "block013_03c_color_001.png", nullptr, nullptr};
    data[1464] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_04c_001.png", "block013_04c_color_001.png", nullptr, nullptr};
    data[1471] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block013_detail_01_001.png", "block013_detail_01_color_001.png", nullptr, nullptr};
    data[1472] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block013_detail_02_001.png", "block013_detail_02_color_001.png", nullptr, nullptr};
    data[1473] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_detail_03_001.png", "block013_detail_03_color_001.png", nullptr, nullptr};
    data[1496] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_detail_04_001.png", "block013_detail_04_color_001.png", nullptr, nullptr};
    data[1507] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block013_detail_05_001.png", "block013_detail_05_color_001.png", nullptr, nullptr};
    data[1510] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_12_001.png", "block012_12_color_001.png", nullptr, nullptr};
    data[1511] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_13_001.png", "block012_13_color_001.png", nullptr, nullptr};
    data[1512] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_14_001.png", "block012_14_color_001.png", nullptr, nullptr};
    data[1513] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_12_001.png", "block012b_12_color_001.png", nullptr, nullptr};
    data[1514] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_13_001.png", "block012b_13_color_001.png", nullptr, nullptr};
    data[1515] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_14_001.png", "block012b_14_color_001.png", nullptr, nullptr};
    data[1516] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "waterfallAnim_001.png", "waterfallAnim_color_001.png", nullptr, nullptr};
    data[1517] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "waterfallAnim_007.png", "waterfallAnim_color_007.png", nullptr, nullptr};
    data[1518] = {GameObjectType::Decoration, false, false, false, false, false, -1, "waterSplash_001.png", "", nullptr, nullptr};
    data[1519] = {GameObjectType::Decoration, false, false, false, false, false, -1, "starAnim_004.png", "", nullptr, nullptr};
    data[1520] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eShakeBtn_001.png", "", nullptr, nullptr};
    data[1521] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingLine_01_001.png", "", nullptr, nullptr};
    data[1522] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingLine_02_001.png", "", nullptr, nullptr};
    data[1523] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingLine_03_001.png", "", nullptr, nullptr};
    data[1524] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingLine_04_001.png", "", nullptr, nullptr};
    data[1525] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingSquare_01_001.png", "", nullptr, nullptr};
    data[1526] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingSquare_02_001.png", "", nullptr, nullptr};
    data[1527] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingSquare_03_001.png", "", nullptr, nullptr};
    data[1528] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_rotatingSquare_04_001.png", "", nullptr, nullptr};
    data[1529] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[1530] = {GameObjectType::Decoration, false, false, false, false, false, -1, "persp_block013_09_001.png", "", nullptr, nullptr};
    data[1531] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[1532] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[1533] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[1534] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[1535] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[1536] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[1537] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[1538] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[1539] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[1540] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[1552] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_01_001.png", "persp_outline_01_001.png", nullptr, nullptr};
    data[1553] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_02_001.png", "persp_outline_02_001.png", nullptr, nullptr};
    data[1554] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_03_001.png", "persp_outline_03_001.png", nullptr, nullptr};
    data[1555] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_04_001.png", "persp_outline_04_001.png", nullptr, nullptr};
    data[1556] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_05_001.png", "persp_outline_05_001.png", nullptr, nullptr};
    data[1557] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_06_001.png", "persp_outline_06_001.png", nullptr, nullptr};
    data[1558] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_07_001.png", "persp_outline_07_001.png", nullptr, nullptr};
    data[1559] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_08_001.png", "persp_outline_08_001.png", nullptr, nullptr};
    data[1560] = {GameObjectType::Solid, false, false, false, false, true, -1, "persp_outline_09_001.png", "persp_outline_09_001.png", nullptr, nullptr};
    data[1561] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_01_001.png", "", nullptr, nullptr};
    data[1562] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_02_001.png", "", nullptr, nullptr};
    data[1563] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_03_001.png", "", nullptr, nullptr};
    data[1564] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_04_001.png", "", nullptr, nullptr};
    data[1565] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_05_001.png", "", nullptr, nullptr};
    data[1566] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_06_001.png", "", nullptr, nullptr};
    data[1567] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_07_001.png", "", nullptr, nullptr};
    data[1568] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_08_001.png", "", nullptr, nullptr};
    data[1569] = {GameObjectType::Solid, false, false, false, false, false, -1, "persp_outline_09_001.png", "", nullptr, nullptr};
    data[1582] = {GameObjectType::Hazard, false, false, false, false, false, 1012, "fireball_01_001.png", "fireball_01_color_001.png", nullptr, nullptr};
    data[1583] = {GameObjectType::Hazard, false, false, false, false, false, 1012, "fireball_02_001.png", "fireball_02_color_001.png", nullptr, nullptr};
    data[1584] = {GameObjectType::AnimatedHazard, false, false, false, false, false, -1, "GJBeast04_01_001.png", "", nullptr, nullptr};
    data[1585] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eAnimateBtn_001.png", "", nullptr, nullptr};
    data[1586] = {GameObjectType::Decoration, false, false, false, false, false, -1, "edit_eParticleBtn_001.png", "edit_eParticleBtn_color_001.png", nullptr, nullptr};
    data[1587] = {GameObjectType::Collectible, false, false, false, true, false, -1, "d_heart01_001.png", "", nullptr, nullptr};
    data[1588] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "d_heart01_match_001.png", "d_heart01_match_color_001.png", nullptr, nullptr};
    data[1589] = {GameObjectType::Collectible, false, false, false, true, false, -1, "d_potion01_001.png", "", nullptr, nullptr};
    data[1590] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "d_potion01_match_001.png", "d_potion01_match_color_001.png", nullptr, nullptr};
    data[1591] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lava_top_001.png", "lava_top_color_001.png", nullptr, nullptr};
    data[1592] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_animSquare_01_001.png", "", nullptr, nullptr};
    data[1593] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lava_top_001.png", "lava_top_color_001.png", nullptr, nullptr};
    data[1594] = {GameObjectType::CustomRing, false, false, false, false, false, -1, "ring_custom_01_001.png", "ring_custom_01_color_001.png", nullptr, nullptr};
    data[1595] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTouchBtn_001.png", "", nullptr, nullptr};
    data[1596] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_skull_01_001.png", "", nullptr, nullptr};
    data[1597] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_skull_02_001.png", "", nullptr, nullptr};
    data[1598] = {GameObjectType::Collectible, false, false, false, true, false, -1, "d_skull01_001.png", "", nullptr, nullptr};
    data[1599] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "d_skull01_match_001.png", "d_skull01_match_color_001.png", nullptr, nullptr};
    data[1600] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_01_001.png", "d_sign_01_color_001.png", nullptr, nullptr};
    data[1601] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_pole_001.png", "d_sign_pole_color_001.png", nullptr, nullptr};
    data[1602] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_img_01_001.png", "", nullptr, nullptr};
    data[1603] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_img_02_001.png", "", nullptr, nullptr};
    data[1604] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_img_03_001.png", "", nullptr, nullptr};
    data[1605] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_img_04_001.png", "", nullptr, nullptr};
    data[1606] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_img_05_001.png", "", nullptr, nullptr};
    data[1607] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_img_06_001.png", "", nullptr, nullptr};
    data[1608] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_paint_01_001.png", "", nullptr, nullptr};
    data[1609] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_paint_02_001.png", "", nullptr, nullptr};
    data[1610] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_paint_03_001.png", "", nullptr, nullptr};
    data[1611] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eCountBtn_001.png", "", nullptr, nullptr};
    data[1612] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_ePHideBtn_001.png", "", nullptr, nullptr};
    data[1613] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_ePShowBtn_001.png", "", nullptr, nullptr};
    data[1614] = {GameObjectType::Collectible, false, false, false, true, false, -1, "smallCoin_01_001.png", "", nullptr, nullptr};
    data[1615] = {GameObjectType::Decoration, false, false, false, false, false, -1, "edit_eCounterBtn_001.png", "", nullptr, nullptr};
    data[1616] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eStopMoverBtn_001.png", "", nullptr, nullptr};
    data[1617] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "block013_detail_06_001.png", "block013_detail_06_color_001.png", nullptr, nullptr};
    data[1618] = {GameObjectType::Decoration, false, false, false, false, false, -1, "explosion_01_001.png", "", nullptr, nullptr};
    data[1619] = {GameObjectType::Hazard, false, false, false, false, false, -1, "spinBlade01_001.png", "spinBlade01_color_001.png", nullptr, nullptr};
    data[1620] = {GameObjectType::Hazard, false, false, false, false, false, -1, "spinBlade02_001.png", "spinBlade02_color_001.png", nullptr, nullptr};
    data[1621] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_01_001.png", "block013_edge_01_color_001.png", nullptr, nullptr};
    data[1622] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_02_001.png", "", nullptr, nullptr};
    data[1623] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_03_001.png", "block013_edge_03_color_001.png", nullptr, nullptr};
    data[1624] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_04_001.png", "block013_edge_04_color_001.png", nullptr, nullptr};
    data[1625] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_05_001.png", "", nullptr, nullptr};
    data[1626] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_06_001.png", "", nullptr, nullptr};
    data[1627] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_07_001.png", "block013_edge_07_color_001.png", nullptr, nullptr};
    data[1628] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_08_001.png", "", nullptr, nullptr};
    data[1629] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_09_001.png", "block013_edge_09_color_001.png", nullptr, nullptr};
    data[1630] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_10_001.png", "block013_edge_10_color_001.png", nullptr, nullptr};
    data[1631] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_11_001.png", "block013_edge_11_color_001.png", nullptr, nullptr};
    data[1632] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_12_001.png", "block013_edge_12_color_001.png", nullptr, nullptr};
    data[1633] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_13_001.png", "", nullptr, nullptr};
    data[1634] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_14_001.png", "", nullptr, nullptr};
    data[1635] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_15_001.png", "", nullptr, nullptr};
    data[1636] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_16_001.png", "", nullptr, nullptr};
    data[1637] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_01_001.png", "block013_edge_c_01_color_001.png", nullptr, nullptr};
    data[1638] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_02_001.png", "block013_edge_c_02_color_001.png", nullptr, nullptr};
    data[1639] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_03_001.png", "", nullptr, nullptr};
    data[1640] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_04_001.png", "", nullptr, nullptr};
    data[1641] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_05_001.png", "block013_edge_c_05_color_001.png", nullptr, nullptr};
    data[1642] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_06_001.png", "block013_edge_c_06_color_001.png", nullptr, nullptr};
    data[1643] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_07_001.png", "", nullptr, nullptr};
    data[1644] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_08_001.png", "", nullptr, nullptr};
    data[1645] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_09_001.png", "block013_edge_c_09_color_001.png", nullptr, nullptr};
    data[1646] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_10_001.png", "block013_edge_c_10_color_001.png", nullptr, nullptr};
    data[1647] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_11_001.png", "", nullptr, nullptr};
    data[1648] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_12_001.png", "", nullptr, nullptr};
    data[1649] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_13_001.png", "block013_edge_c_13_color_001.png", nullptr, nullptr};
    data[1650] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_14_001.png", "block013_edge_c_14_color_001.png", nullptr, nullptr};
    data[1651] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_15_001.png", "", nullptr, nullptr};
    data[1652] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_edge_c_16_001.png", "", nullptr, nullptr};
    data[1653] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_01_001.png", "", nullptr, nullptr};
    data[1654] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_02_001.png", "", nullptr, nullptr};
    data[1655] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_03_001.png", "", nullptr, nullptr};
    data[1656] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_04_001.png", "", nullptr, nullptr};
    data[1657] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_05_001.png", "", nullptr, nullptr};
    data[1658] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_06_001.png", "", nullptr, nullptr};
    data[1659] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_07_001.png", "", nullptr, nullptr};
    data[1660] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_08_001.png", "", nullptr, nullptr};
    data[1661] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_09_001.png", "", nullptr, nullptr};
    data[1662] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_10_001.png", "", nullptr, nullptr};
    data[1663] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_11_001.png", "", nullptr, nullptr};
    data[1664] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_12_001.png", "", nullptr, nullptr};
    data[1665] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_13_001.png", "", nullptr, nullptr};
    data[1666] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_14_001.png", "", nullptr, nullptr};
    data[1667] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_15_001.png", "", nullptr, nullptr};
    data[1668] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_16_001.png", "", nullptr, nullptr};
    data[1669] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_01_001.png", "", nullptr, nullptr};
    data[1670] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_02_001.png", "", nullptr, nullptr};
    data[1671] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_03_001.png", "", nullptr, nullptr};
    data[1672] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_04_001.png", "", nullptr, nullptr};
    data[1673] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_05_001.png", "", nullptr, nullptr};
    data[1674] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_06_001.png", "", nullptr, nullptr};
    data[1675] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_07_001.png", "", nullptr, nullptr};
    data[1676] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_08_001.png", "", nullptr, nullptr};
    data[1677] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_09_001.png", "", nullptr, nullptr};
    data[1678] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_10_001.png", "", nullptr, nullptr};
    data[1679] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_11_001.png", "", nullptr, nullptr};
    data[1680] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_12_001.png", "", nullptr, nullptr};
    data[1681] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_13_001.png", "", nullptr, nullptr};
    data[1682] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_14_001.png", "", nullptr, nullptr};
    data[1683] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_15_001.png", "", nullptr, nullptr};
    data[1684] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_light_c_16_001.png", "", nullptr, nullptr};
    data[1685] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1686] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1687] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1688] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1689] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1690] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1691] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1692] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1693] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1694] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1695] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1696] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1697] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_zag_01_001.png", "d_zag_01_color_001.png", nullptr, nullptr};
    data[1698] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_zag_02_001.png", "d_zag_02_color_001.png", nullptr, nullptr};
    data[1699] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_zag_03_001.png", "d_zag_03_color_001.png", nullptr, nullptr};
    data[1700] = {GameObjectType::Decoration, false, false, false, false, false, -1, "edit_eParticleBtn_001.png", "edit_eParticleBtn_color_001.png", nullptr, nullptr};
    data[1701] = {GameObjectType::Hazard, false, false, false, false, false, -1, "bladeTrap01_001.png", "bladeTrap01_color_001.png", nullptr, nullptr};
    data[1702] = {GameObjectType::Hazard, false, false, false, false, false, -1, "bladeTrap02_001.png", "bladeTrap02_color_001.png", nullptr, nullptr};
    data[1703] = {GameObjectType::Hazard, false, false, false, false, false, -1, "bladeTrap03_001.png", "bladeTrap03_color_001.png", nullptr, nullptr};
    data[1704] = {GameObjectType::DashRing, false, false, false, false, false, -1, "dashRing_01_001.png", "", nullptr, nullptr};
    data[1705] = {GameObjectType::Hazard, false, false, false, false, false, -1, "sawblade_01_001.png", "", nullptr, nullptr};
    data[1706] = {GameObjectType::Hazard, false, false, false, false, false, -1, "sawblade_02_001.png", "", nullptr, nullptr};
    data[1707] = {GameObjectType::Hazard, false, false, false, false, false, -1, "sawblade_03_001.png", "", nullptr, nullptr};
    data[1708] = {GameObjectType::Hazard, false, false, false, false, false, -1, "darkblade_01_001.png", "darkblade_01_color_001.png", nullptr, nullptr};
    data[1709] = {GameObjectType::Hazard, false, false, false, false, false, -1, "darkblade_02_001.png", "darkblade_02_color_001.png", nullptr, nullptr};
    data[1710] = {GameObjectType::Hazard, false, false, false, false, false, -1, "darkblade_03_001.png", "darkblade_03_color_001.png", nullptr, nullptr};
    data[1711] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_b_01_001.png", "", nullptr, nullptr};
    data[1712] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_b_02_001.png", "", nullptr, nullptr};
    data[1713] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_b_03_001.png", "", nullptr, nullptr};
    data[1714] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_b_04_001.png", "", nullptr, nullptr};
    data[1715] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_01_001.png", "", nullptr, nullptr};
    data[1716] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_01_low_001.png", "", nullptr, nullptr};
    data[1717] = {GameObjectType::Slope, false, false, false, false, false, -1, "pit_01_slope_01_001.png", "", nullptr, nullptr};
    data[1718] = {GameObjectType::Slope, false, false, false, false, false, -1, "pit_01_slope_02_001.png", "", nullptr, nullptr};
    data[1719] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_04_001.png", "", nullptr, nullptr};
    data[1720] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_04_02_001.png", "", nullptr, nullptr};
    data[1721] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_04_03_001.png", "", nullptr, nullptr};
    data[1722] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_04_low_001.png", "", nullptr, nullptr};
    data[1723] = {GameObjectType::Slope, false, false, false, false, false, -1, "pit_04_slope_01_001.png", "", nullptr, nullptr};
    data[1724] = {GameObjectType::Slope, false, false, false, false, false, -1, "pit_04_slope_02_001.png", "", nullptr, nullptr};
    data[1725] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_05_001.png", "", nullptr, nullptr};
    data[1726] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_05_02_001.png", "", nullptr, nullptr};
    data[1727] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_05_03_001.png", "", nullptr, nullptr};
    data[1728] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_06_001.png", "", nullptr, nullptr};
    data[1729] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_06_2_001.png", "", nullptr, nullptr};
    data[1730] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_07_001.png", "", nullptr, nullptr};
    data[1731] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_07_2_001.png", "", nullptr, nullptr};
    data[1732] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_07_3_001.png", "", nullptr, nullptr};
    data[1733] = {GameObjectType::Hazard, false, false, false, false, false, -1, "pit_07_4_001.png", "", nullptr, nullptr};
    data[1734] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blackCogwheel_01_001.png", "blackCogwheel_01_color_001.png", nullptr, nullptr};
    data[1735] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blackCogwheel_02_001.png", "blackCogwheel_02_color_001.png", nullptr, nullptr};
    data[1736] = {GameObjectType::Hazard, false, false, false, false, false, -1, "blackCogwheel_03_001.png", "blackCogwheel_03_color_001.png", nullptr, nullptr};
    data[1737] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_001_001.png", "", nullptr, nullptr};
    data[1738] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_002_001.png", "", nullptr, nullptr};
    data[1739] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_003_001.png", "", nullptr, nullptr};
    data[1740] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_004_001.png", "", nullptr, nullptr};
    data[1741] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_005_001.png", "", nullptr, nullptr};
    data[1742] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_pixelArt01_006_001.png", "", nullptr, nullptr};
    data[1743] = {GameObjectType::Slope, false, false, false, false, false, -1, "triangle_a_02_001.png", "", nullptr, nullptr};
    data[1744] = {GameObjectType::Slope, false, false, false, false, false, -1, "triangle_a_04_001.png", "", nullptr, nullptr};
    data[1745] = {GameObjectType::Slope, false, false, false, false, false, -1, "triangle_c_02_001.png", "", nullptr, nullptr};
    data[1746] = {GameObjectType::Slope, false, false, false, false, false, -1, "triangle_c_04_001.png", "", nullptr, nullptr};
    data[1747] = {GameObjectType::Slope, false, false, false, false, false, -1, "lighttriangle_01_02_color_001.png", "", nullptr, nullptr};
    data[1748] = {GameObjectType::Slope, false, false, false, false, false, -1, "lighttriangle_01_04_color_001.png", "", nullptr, nullptr};
    data[1749] = {GameObjectType::Slope, false, false, false, false, false, -1, "triangle_f_02_001.png", "", nullptr, nullptr};
    data[1750] = {GameObjectType::Slope, false, false, false, false, false, -1, "triangle_f_04_001.png", "", nullptr, nullptr};
    data[1751] = {GameObjectType::GravityDashRing, false, false, false, false, false, -1, "dashRing_02_001.png", "", nullptr, nullptr};
    data[1752] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ringSpiral_01_001.png", "", nullptr, nullptr};
    data[1753] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gridLine01_001.png", "", nullptr, nullptr};
    data[1754] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gridLine02_001.png", "", nullptr, nullptr};
    data[1755] = {GameObjectType::Special, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[1756] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_link_b_06_001.png", "", nullptr, nullptr};
    data[1757] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gridLine03_001.png", "", nullptr, nullptr};
    data[1758] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[1759] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1760] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[1761] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1762] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[1763] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1764] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_small_ball_01_001.png", "", nullptr, nullptr};
    data[1765] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_small_ball_02_001.png", "", nullptr, nullptr};
    data[1766] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_small_ball_03_001.png", "", nullptr, nullptr};
    data[1767] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_small_ball_04_001.png", "", nullptr, nullptr};
    data[1768] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_small_ball_05_001.png", "", nullptr, nullptr};
    data[1769] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_01c_001.png", "", nullptr, nullptr};
    data[1770] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_03c_001.png", "", nullptr, nullptr};
    data[1771] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_02c_001.png", "", nullptr, nullptr};
    data[1772] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block013_04c_001.png", "", nullptr, nullptr};
    data[1773] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1774] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1775] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1776] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1777] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_01_001.png", "", nullptr, nullptr};
    data[1778] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_02_001.png", "", nullptr, nullptr};
    data[1779] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_03_001.png", "", nullptr, nullptr};
    data[1780] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011_04_001.png", "", nullptr, nullptr};
    data[1781] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_01_001.png", "block011b_01_color_001.png", nullptr, nullptr};
    data[1782] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_02_001.png", "block011b_02_color_001.png", nullptr, nullptr};
    data[1783] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_03_001.png", "block011b_03_color_001.png", nullptr, nullptr};
    data[1784] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block011b_04_001.png", "block011b_04_color_001.png", nullptr, nullptr};
    data[1785] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1786] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1787] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1788] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1789] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1790] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1791] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1792] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1793] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_03_001.png", "block012_03_color_001.png", nullptr, nullptr};
    data[1794] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1795] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_12_001.png", "", nullptr, nullptr};
    data[1796] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1797] = {GameObjectType::Decoration, false, false, false, false, false, -1, "puzzle_base_001.png", "puzzle_base_color_001.png", nullptr, nullptr};
    data[1798] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1799] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_03_001.png", "block012b_03_color_001.png", nullptr, nullptr};
    data[1800] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1801] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_12_001.png", "block012b_12_color_001.png", nullptr, nullptr};
    data[1802] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1803] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_01_001.png", "block012_01_color_001.png", nullptr, nullptr};
    data[1804] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1805] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_01_001.png", "block012b_01_color_001.png", nullptr, nullptr};
    data[1806] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1807] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012_13_001.png", "block012_13_color_001.png", nullptr, nullptr};
    data[1808] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1809] = {GameObjectType::Decoration, false, false, false, false, false, -1, "block012b_13_001.png", "block012b_13_color_001.png", nullptr, nullptr};
    data[1810] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1811] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eInstantCountBtn_001.png", "", nullptr, nullptr};
    data[1812] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eOnDeathBtn_001.png", "", nullptr, nullptr};
    data[1813] = {GameObjectType::Special, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[1814] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eFollowPComBtn_001.png", "", nullptr, nullptr};
    data[1815] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eCollisionBtn_001.png", "", nullptr, nullptr};
    data[1816] = {GameObjectType::CollisionObject, false, false, false, false, false, -1, "edit_eCollisionBlock01_001.png", "", nullptr, nullptr};
    data[1817] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_ePickupBtn_001.png", "", nullptr, nullptr};
    data[1818] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eBGEOn_001.png", "", nullptr, nullptr};
    data[1819] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eBGEOff_001.png", "", nullptr, nullptr};
    data[1820] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_01_color_001.png", "", nullptr, nullptr};
    data[1821] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_02_color_001.png", "", nullptr, nullptr};
    data[1823] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_03_color_001.png", "", nullptr, nullptr};
    data[1824] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_04_color_001.png", "", nullptr, nullptr};
    data[1825] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_05_color_001.png", "", nullptr, nullptr};
    data[1826] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_06_color_001.png", "", nullptr, nullptr};
    data[1827] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_07_color_001.png", "", nullptr, nullptr};
    data[1828] = {GameObjectType::Decoration, false, false, false, false, false, -1, "lightsquare_02_08_color_001.png", "", nullptr, nullptr};
    data[1829] = {GameObjectType::Special, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[1830] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gridLine04_001.png", "", nullptr, nullptr};
    data[1831] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_01_001.png", "", nullptr, nullptr};
    data[1832] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_03_001.png", "", nullptr, nullptr};
    data[1833] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_02_001.png", "", nullptr, nullptr};
    data[1834] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_04_001.png", "", nullptr, nullptr};
    data[1835] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_01_001.png", "", nullptr, nullptr};
    data[1836] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_03_001.png", "", nullptr, nullptr};
    data[1837] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_02_001.png", "", nullptr, nullptr};
    data[1838] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_04_001.png", "", nullptr, nullptr};
    data[1839] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_01_001.png", "", nullptr, nullptr};
    data[1840] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_03_001.png", "", nullptr, nullptr};
    data[1841] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_02_001.png", "", nullptr, nullptr};
    data[1842] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_scaleFadeRing_04_001.png", "", nullptr, nullptr};
    data[1843] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_sign_tile_01_001.png", "d_sign_tile_01_color_001.png", nullptr, nullptr};
    data[1844] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gjHand_01_001.png", "", nullptr, nullptr};
    data[1845] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gjHand_02_001.png", "", nullptr, nullptr};
    data[1846] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gjHand_03_001.png", "", nullptr, nullptr};
    data[1847] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gjHand_04_001.png", "", nullptr, nullptr};
    data[1848] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gjHand_05_001.png", "", nullptr, nullptr};
    data[1849] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_smoke01_001.png", "gj_smoke01_color_001.png", nullptr, nullptr};
    data[1850] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_smoke02_001.png", "gj_smoke02_color_001.png", nullptr, nullptr};
    data[1851] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_drops01_001.png", "gj_drops01_color_001.png", nullptr, nullptr};
    data[1852] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_drops02_005.png", "gj_drops02_color_005.png", nullptr, nullptr};
    data[1853] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_drops03_001.png", "gj_drops03_color_001.png", nullptr, nullptr};
    data[1854] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_drops04_003.png", "gj_drops04_color_003.png", nullptr, nullptr};
    data[1855] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_drops05_001.png", "gj_drops05_color_001.png", nullptr, nullptr};
    data[1856] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_bubble01_005.png", "gj_bubble01_color_005.png", nullptr, nullptr};
    data[1857] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_lightning01_001.png", "gj_lightning01_color_001.png", nullptr, nullptr};
    data[1858] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_drops06_001.png", "", nullptr, nullptr};
    data[1859] = {GameObjectType::Special, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[1860] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj_lightning02_004.png", "gj_lightning02_color_004.png", nullptr, nullptr};
    data[1861] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign01_01_001.png", "blockDesign01_01_color_001.png", nullptr, nullptr};
    data[1862] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign01_02_001.png", "blockDesign01_02_color_001.png", nullptr, nullptr};
    data[1863] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign01_03_001.png", "blockDesign01_03_color_001.png", nullptr, nullptr};
    data[1864] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign01_04_001.png", "blockDesign01_04_color_001.png", nullptr, nullptr};
    data[1865] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign02_01_001.png", "blockDesign02_01_color_001.png", nullptr, nullptr};
    data[1866] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign02_02_001.png", "blockDesign02_02_color_001.png", nullptr, nullptr};
    data[1867] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign02_03_001.png", "blockDesign02_03_color_001.png", nullptr, nullptr};
    data[1868] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign02_04_001.png", "blockDesign02_04_color_001.png", nullptr, nullptr};
    data[1869] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign03_01_001.png", "blockDesign03_01_color_001.png", nullptr, nullptr};
    data[1870] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign03_02_001.png", "blockDesign03_02_color_001.png", nullptr, nullptr};
    data[1871] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign03_03_001.png", "blockDesign03_03_color_001.png", nullptr, nullptr};
    data[1872] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign03_04_001.png", "blockDesign03_04_color_001.png", nullptr, nullptr};
    data[1873] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign04_01_001.png", "blockDesign04_01_color_001.png", nullptr, nullptr};
    data[1874] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign05_01_001.png", "blockDesign05_01_color_001.png", nullptr, nullptr};
    data[1875] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign05_02_001.png", "blockDesign05_02_color_001.png", nullptr, nullptr};
    data[1876] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign05_03_001.png", "blockDesign05_03_color_001.png", nullptr, nullptr};
    data[1877] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign05_04_001.png", "blockDesign05_04_color_001.png", nullptr, nullptr};
    data[1878] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign06_01_001.png", "blockDesign06_01_color_001.png", nullptr, nullptr};
    data[1879] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign06_02_001.png", "blockDesign06_02_color_001.png", nullptr, nullptr};
    data[1880] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign06_03_001.png", "blockDesign06_03_color_001.png", nullptr, nullptr};
    data[1881] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign06_04_001.png", "blockDesign06_04_color_001.png", nullptr, nullptr};
    data[1882] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign07_01_001.png", "blockDesign07_01_color_001.png", nullptr, nullptr};
    data[1883] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign07_02_001.png", "blockDesign07_02_color_001.png", nullptr, nullptr};
    data[1884] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign07_03_001.png", "blockDesign07_03_color_001.png", nullptr, nullptr};
    data[1885] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockDesign07_04_001.png", "blockDesign07_04_color_001.png", nullptr, nullptr};
    data[1886] = {GameObjectType::Decoration, false, false, false, false, false, -1, "emptyFrame.png", "", nullptr, nullptr};
    data[1887] = {GameObjectType::Decoration, false, false, false, false, false, -1, "emptyFrame.png", "", nullptr, nullptr};
    data[1888] = {GameObjectType::Decoration, false, false, false, false, false, -1, "emptyFrame.png", "", nullptr, nullptr};
    data[1889] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fakeSpike_01_001.png", "", nullptr, nullptr};
    data[1890] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fakeSpike_02_001.png", "", nullptr, nullptr};
    data[1891] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fakeSpike_03_001.png", "", nullptr, nullptr};
    data[1892] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fakeSpike_04_001.png", "", nullptr, nullptr};
    data[1893] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_b_01_001.png", "", nullptr, nullptr};
    data[1894] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_b_02_001.png", "", nullptr, nullptr};
    data[1895] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_b_03_001.png", "", nullptr, nullptr};
    data[1896] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_b_04_001.png", "", nullptr, nullptr};
    data[1897] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_b_05_001.png", "", nullptr, nullptr};
    data[1898] = {GameObjectType::Decoration, false, false, false, false, false, -1, "square_b_06_001.png", "", nullptr, nullptr};
    data[1899] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[1900] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1901] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_b_square_01_001.png", "", nullptr, nullptr};
    data[1902] = {GameObjectType::Decoration, false, false, false, false, false, -1, "triangle_b_square_02_001.png", "", nullptr, nullptr};
    data[1903] = {GameObjectType::Solid, false, false, false, false, false, -1, "plank_01_001.png", "", nullptr, nullptr};
    data[1904] = {GameObjectType::Solid, false, false, false, false, false, -1, "plank_01_02_001.png", "", nullptr, nullptr};
    data[1905] = {GameObjectType::Solid, false, false, false, false, false, -1, "plank_01_03_001.png", "", nullptr, nullptr};
    data[1906] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_14_001.png", "", nullptr, nullptr};
    data[1907] = {GameObjectType::Slope, false, false, false, false, false, -1, "blockOutline_15_001.png", "", nullptr, nullptr};
    data[1908] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank_01_square_01_001.png", "", nullptr, nullptr};
    data[1909] = {GameObjectType::Decoration, false, false, false, false, false, -1, "plank_01_square_02_001.png", "", nullptr, nullptr};
    data[1910] = {GameObjectType::Solid, false, false, false, false, false, -1, "square_01_small_001.png", "square_01_small_color_001.png", nullptr, nullptr};
    data[1911] = {GameObjectType::Solid, false, false, false, false, false, -1, "plank_01_small_001.png", "plank_01_small_color_001.png", nullptr, nullptr};
    data[1912] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eRandomBtn_001.png", "", nullptr, nullptr};
    data[1913] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eZoomBtn_001.png", "", nullptr, nullptr};
    data[1914] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eStaticBtn_001.png", "", nullptr, nullptr};
    data[1915] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eeNone2Btn_001.png", "", nullptr, nullptr};
    data[1916] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eOffsetBtn_001.png", "", nullptr, nullptr};
    data[1917] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eReverseBtn_001.png", "", nullptr, nullptr};
    data[1919] = {GameObjectType::Decoration, false, false, false, false, false, -1, "bush_01_001.png", "bush_01_color_001.png", nullptr, nullptr};
    data[1920] = {GameObjectType::Decoration, false, false, false, false, false, -1, "bush_02_001.png", "bush_02_color_001.png", nullptr, nullptr};
    data[1921] = {GameObjectType::Decoration, false, false, false, false, false, -1, "bush_03_001.png", "bush_03_color_001.png", nullptr, nullptr};
    data[1922] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "edge_01_01_001.png", "edge_01_01_color_001.png", nullptr, nullptr};
    data[1923] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "edge_01_02_001.png", "edge_01_02_color_001.png", nullptr, nullptr};
    data[1924] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "edge_01_03_001.png", "edge_01_03_color_001.png", nullptr, nullptr};
    data[1925] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "edge_01_04_001.png", "edge_01_04_color_001.png", nullptr, nullptr};
    data[1926] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "edge_01_05_001.png", "edge_01_05_color_001.png", nullptr, nullptr};
    data[1927] = {GameObjectType::Decoration, false, false, false, false, false, -1, "edge_01_06_001.png", "", nullptr, nullptr};
    data[1928] = {GameObjectType::Decoration, false, false, false, false, false, 1012, "edge_01_07_001.png", "edge_01_07_color_001.png", nullptr, nullptr};
    data[1931] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEndBtn_001.png", "", nullptr, nullptr};
    data[1932] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_ePlayerControlBtn_001.png", "", nullptr, nullptr};
    data[1933] = {GameObjectType::SwingPortal, true, false, false, false, false, -1, "portal_18_front_001.png", "", nullptr, nullptr};
    data[1934] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSongBtn_001.png", "", nullptr, nullptr};
    data[1935] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTimeWarpBtn_001.png", "", nullptr, nullptr};
    data[1936] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fire_b_01_001.png", "", nullptr, nullptr};
    data[1937] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fire_b_02_001.png", "", nullptr, nullptr};
    data[1938] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fire_b_03_001.png", "", nullptr, nullptr};
    data[1939] = {GameObjectType::Decoration, false, false, false, false, false, -1, "fire_b_04_001.png", "", nullptr, nullptr};
    data[1964] = {GameObjectType::Decoration, false, false, false, false, false, -1, "blockPiece_001_001.png", "", nullptr, nullptr};
    data[2012] = {GameObjectType::AnimatedHazard, false, false, false, false, false, -1, "GJBeast05_01_001.png", "", nullptr, nullptr};
    data[2015] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eCamRotBtn_001.png", "", nullptr, nullptr};
    data[2016] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eCamGuideBtn_001.png", "", nullptr, nullptr};
    data[2020] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_01_001.png", "", nullptr, nullptr};
    data[2021] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_02_001.png", "", nullptr, nullptr};
    data[2022] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_03_003.png", "", nullptr, nullptr};
    data[2023] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_04_001.png", "", nullptr, nullptr};
    data[2024] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_05_002.png", "", nullptr, nullptr};
    data[2025] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_06_008.png", "", nullptr, nullptr};
    data[2026] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_07_003.png", "", nullptr, nullptr};
    data[2027] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_08_005.png", "", nullptr, nullptr};
    data[2028] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_09_003.png", "", nullptr, nullptr};
    data[2029] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_10_005.png", "", nullptr, nullptr};
    data[2030] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_11_001.png", "", nullptr, nullptr};
    data[2031] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_12_001.png", "", nullptr, nullptr};
    data[2032] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_13_001.png", "", nullptr, nullptr};
    data[2033] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_14_001.png", "", nullptr, nullptr};
    data[2034] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_15_001.png", "", nullptr, nullptr};
    data[2035] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_16_002.png", "", nullptr, nullptr};
    data[2036] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_17_002.png", "", nullptr, nullptr};
    data[2037] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_18_003.png", "", nullptr, nullptr};
    data[2038] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_19_001.png", "", nullptr, nullptr};
    data[2039] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_20_002.png", "", nullptr, nullptr};
    data[2040] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_21_001.png", "", nullptr, nullptr};
    data[2041] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_22_001.png", "", nullptr, nullptr};
    data[2042] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_23_001.png", "", nullptr, nullptr};
    data[2043] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_24_001.png", "", nullptr, nullptr};
    data[2044] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_25_001.png", "", nullptr, nullptr};
    data[2045] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_26_001.png", "", nullptr, nullptr};
    data[2046] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gj22_anim_27_002.png", "gj22_anim_27_color_002.png", nullptr, nullptr};
    data[2047] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_28_001.png", "", nullptr, nullptr};
    data[2048] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_29_001.png", "", nullptr, nullptr};
    data[2049] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_30_001.png", "", nullptr, nullptr};
    data[2050] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_31_001.png", "", nullptr, nullptr};
    data[2051] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gj22_anim_32_001.png", "gj22_anim_32_color_001.png", nullptr, nullptr};
    data[2052] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gj22_anim_33_001.png", "gj22_anim_33_color_001.png", nullptr, nullptr};
    data[2053] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gj22_anim_34_001.png", "gj22_anim_34_color_001.png", nullptr, nullptr};
    data[2054] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gj22_anim_35_001.png", "gj22_anim_35_color_001.png", nullptr, nullptr};
    data[2055] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_36_002.png", "", nullptr, nullptr};
    data[2062] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEdgeBtn_001.png", "", nullptr, nullptr};
    data[2063] = {GameObjectType::Modifier, false, false, false, false, false, -1, "checkpoint_d_01_001.png", "", nullptr, nullptr};
    data[2064] = {GameObjectType::Decoration, true, false, false, false, false, -1, "portal_16_front_001.png", "", nullptr, nullptr};
    data[2065] = {GameObjectType::Solid, false, false, false, false, false, -1, "edit_eCParticleBtn_001.png", "edit_eCParticleBtn_color_001.png", nullptr, nullptr};
    data[2066] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eGravity_001.png", "", nullptr, nullptr};
    data[2067] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eScaleComBtn_001.png", "", nullptr, nullptr};
    data[2068] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eAdvRandomBtn_001.png", "", nullptr, nullptr};
    data[2069] = {GameObjectType::Special, false, false, false, false, false, -1, "edit_eForceBlock01_001.png", "", nullptr, nullptr};
    data[2070] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_03_01_001.png", "pixelb_03_01_color_001.png", nullptr, nullptr};
    data[2071] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_03_02_001.png", "pixelb_03_02_color_001.png", nullptr, nullptr};
    data[2072] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_03_03_001.png", "pixelb_03_03_color_001.png", nullptr, nullptr};
    data[2073] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_03_04_001.png", "pixelb_03_04_color_001.png", nullptr, nullptr};
    data[2074] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_03_05_001.png", "pixelb_03_05_color_001.png", nullptr, nullptr};
    data[2075] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_03_06_001.png", "pixelb_03_06_color_001.png", nullptr, nullptr};
    data[2076] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_03_07_001.png", "pixelb_03_07_color_001.png", nullptr, nullptr};
    data[2077] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_03_08_001.png", "", nullptr, nullptr};
    data[2078] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_02_01_001.png", "pixelb_02_01_color_001.png", nullptr, nullptr};
    data[2079] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_02_02_001.png", "pixelb_02_02_color_001.png", nullptr, nullptr};
    data[2080] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_02_03_001.png", "pixelb_02_03_color_001.png", nullptr, nullptr};
    data[2081] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_02_04_001.png", "pixelb_02_04_color_001.png", nullptr, nullptr};
    data[2082] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_02_05_001.png", "pixelb_02_05_color_001.png", nullptr, nullptr};
    data[2083] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_01_01_001.png", "pixelb_01_01_color_001.png", nullptr, nullptr};
    data[2084] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_01_02_001.png", "pixelb_01_02_color_001.png", nullptr, nullptr};
    data[2085] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_01_03_001.png", "pixelb_01_03_color_001.png", nullptr, nullptr};
    data[2086] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_01_04_001.png", "pixelb_01_04_color_001.png", nullptr, nullptr};
    data[2087] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_01_05_001.png", "pixelb_01_05_color_001.png", nullptr, nullptr};
    data[2088] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_01_06_001.png", "pixelb_01_06_color_001.png", nullptr, nullptr};
    data[2089] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_01_07_001.png", "", nullptr, nullptr};
    data[2090] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_03_09_001.png", "", nullptr, nullptr};
    data[2091] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_03_10_001.png", "", nullptr, nullptr};
    data[2092] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_03_11_001.png", "", nullptr, nullptr};
    data[2093] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelb_02_06_001.png", "pixelb_02_06_color_001.png", nullptr, nullptr};
    data[2094] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_02_07_001.png", "", nullptr, nullptr};
    data[2095] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_02_08_001.png", "", nullptr, nullptr};
    data[2096] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_02_09_001.png", "", nullptr, nullptr};
    data[2097] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_02_10_001.png", "", nullptr, nullptr};
    data[2098] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_001_001.png", "pixelart_001_color_001.png", nullptr, nullptr};
    data[2099] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_002_001.png", "pixelart_002_color_001.png", nullptr, nullptr};
    data[2100] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_003_001.png", "pixelart_003_color_001.png", nullptr, nullptr};
    data[2101] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_004_001.png", "pixelart_004_color_001.png", nullptr, nullptr};
    data[2102] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_005_001.png", "pixelart_005_color_001.png", nullptr, nullptr};
    data[2103] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_006_001.png", "pixelart_006_color_001.png", nullptr, nullptr};
    data[2104] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_007_001.png", "pixelart_007_color_001.png", nullptr, nullptr};
    data[2105] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_008_001.png", "pixelart_008_color_001.png", nullptr, nullptr};
    data[2106] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_009_001.png", "pixelart_009_color_001.png", nullptr, nullptr};
    data[2107] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_010_001.png", "pixelart_010_color_001.png", nullptr, nullptr};
    data[2108] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_011_001.png", "pixelart_011_color_001.png", nullptr, nullptr};
    data[2109] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_012_001.png", "pixelart_012_color_001.png", nullptr, nullptr};
    data[2110] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_013_001.png", "pixelart_013_color_001.png", nullptr, nullptr};
    data[2111] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_014_001.png", "pixelart_014_color_001.png", nullptr, nullptr};
    data[2112] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_015_001.png", "pixelart_015_color_001.png", nullptr, nullptr};
    data[2113] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_016_001.png", "pixelart_016_color_001.png", nullptr, nullptr};
    data[2114] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_017_001.png", "pixelart_017_color_001.png", nullptr, nullptr};
    data[2115] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_018_001.png", "pixelart_018_color_001.png", nullptr, nullptr};
    data[2116] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_019_001.png", "pixelart_019_color_001.png", nullptr, nullptr};
    data[2117] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_020_001.png", "pixelart_020_color_001.png", nullptr, nullptr};
    data[2118] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_021_001.png", "pixelart_021_color_001.png", nullptr, nullptr};
    data[2119] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_022_001.png", "pixelart_022_color_001.png", nullptr, nullptr};
    data[2120] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_02_11_001.png", "", nullptr, nullptr};
    data[2121] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelb_02_12_001.png", "", nullptr, nullptr};
    data[2122] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_023_001.png", "pixelart_023_color_001.png", nullptr, nullptr};
    data[2123] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_024_001.png", "pixelart_024_color_001.png", nullptr, nullptr};
    data[2124] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_025_001.png", "", nullptr, nullptr};
    data[2125] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_024b_001.png", "pixelart_024b_color_001.png", nullptr, nullptr};
    data[2126] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_026_001.png", "pixelart_026_color_001.png", nullptr, nullptr};
    data[2127] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_027_001.png", "pixelart_027_color_001.png", nullptr, nullptr};
    data[2128] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_028_001.png", "pixelart_028_color_001.png", nullptr, nullptr};
    data[2129] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_029_001.png", "pixelart_029_color_001.png", nullptr, nullptr};
    data[2130] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_030_001.png", "pixelart_030_color_001.png", nullptr, nullptr};
    data[2131] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_031_001.png", "pixelart_031_color_001.png", nullptr, nullptr};
    data[2132] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_032_001.png", "", nullptr, nullptr};
    data[2133] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_033_001.png", "pixelart_033_color_001.png", nullptr, nullptr};
    data[2134] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_034_001.png", "pixelart_034_color_001.png", nullptr, nullptr};
    data[2135] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_035_001.png", "pixelart_035_color_001.png", nullptr, nullptr};
    data[2136] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_036_001.png", "pixelart_036_color_001.png", nullptr, nullptr};
    data[2137] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_037_001.png", "", nullptr, nullptr};
    data[2138] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_038_001.png", "pixelart_038_color_001.png", nullptr, nullptr};
    data[2139] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_039_001.png", "pixelart_039_color_001.png", nullptr, nullptr};
    data[2140] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_040_001.png", "pixelart_040_color_001.png", nullptr, nullptr};
    data[2141] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_041_001.png", "pixelart_041_color_001.png", nullptr, nullptr};
    data[2142] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_042_001.png", "", nullptr, nullptr};
    data[2143] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_043_001.png", "pixelart_043_color_001.png", nullptr, nullptr};
    data[2144] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_044_001.png", "pixelart_044_color_001.png", nullptr, nullptr};
    data[2145] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_045_001.png", "pixelart_045_color_001.png", nullptr, nullptr};
    data[2146] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_046_001.png", "pixelart_046_color_001.png", nullptr, nullptr};
    data[2147] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_047_001.png", "pixelart_047_color_001.png", nullptr, nullptr};
    data[2148] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_048_001.png", "pixelart_048_color_001.png", nullptr, nullptr};
    data[2149] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_049_001.png", "pixelart_049_color_001.png", nullptr, nullptr};
    data[2150] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_050_001.png", "pixelart_050_color_001.png", nullptr, nullptr};
    data[2151] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_051_001.png", "pixelart_051_color_001.png", nullptr, nullptr};
    data[2152] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_052_001.png", "pixelart_052_color_001.png", nullptr, nullptr};
    data[2153] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_053_001.png", "pixelart_053_color_001.png", nullptr, nullptr};
    data[2154] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_054_001.png", "pixelart_054_color_001.png", nullptr, nullptr};
    data[2155] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_055_001.png", "", nullptr, nullptr};
    data[2156] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_056_001.png", "pixelart_056_color_001.png", nullptr, nullptr};
    data[2157] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_057_001.png", "pixelart_057_color_001.png", nullptr, nullptr};
    data[2158] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_058_001.png", "pixelart_058_color_001.png", nullptr, nullptr};
    data[2159] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_059_001.png", "pixelart_059_color_001.png", nullptr, nullptr};
    data[2160] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_060_001.png", "pixelart_060_color_001.png", nullptr, nullptr};
    data[2161] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_061_001.png", "pixelart_061_color_001.png", nullptr, nullptr};
    data[2162] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_062_001.png", "pixelart_062_color_001.png", nullptr, nullptr};
    data[2163] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_063_001.png", "pixelart_063_color_001.png", nullptr, nullptr};
    data[2164] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_064_001.png", "pixelart_064_color_001.png", nullptr, nullptr};
    data[2165] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_065_001.png", "pixelart_065_color_001.png", nullptr, nullptr};
    data[2166] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_066_001.png", "pixelart_066_color_001.png", nullptr, nullptr};
    data[2167] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_067_001.png", "pixelart_067_color_001.png", nullptr, nullptr};
    data[2168] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_068_001.png", "pixelart_068_color_001.png", nullptr, nullptr};
    data[2169] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_069_001.png", "pixelart_069_color_001.png", nullptr, nullptr};
    data[2170] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_070_001.png", "pixelart_070_color_001.png", nullptr, nullptr};
    data[2171] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_071_001.png", "pixelart_071_color_001.png", nullptr, nullptr};
    data[2172] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_072_001.png", "pixelart_072_color_001.png", nullptr, nullptr};
    data[2173] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_073_001.png", "pixelart_073_color_001.png", nullptr, nullptr};
    data[2174] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_074_001.png", "pixelart_074_color_001.png", nullptr, nullptr};
    data[2175] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_075_001.png", "pixelart_075_color_001.png", nullptr, nullptr};
    data[2176] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_076_001.png", "pixelart_076_color_001.png", nullptr, nullptr};
    data[2177] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_077_001.png", "", nullptr, nullptr};
    data[2178] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_078_001.png", "", nullptr, nullptr};
    data[2179] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_079_001.png", "pixelart_079_color_001.png", nullptr, nullptr};
    data[2180] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_080_001.png", "pixelart_080_color_001.png", nullptr, nullptr};
    data[2181] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_081_001.png", "pixelart_081_color_001.png", nullptr, nullptr};
    data[2182] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_082_001.png", "pixelart_082_color_001.png", nullptr, nullptr};
    data[2183] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_083_001.png", "pixelart_083_color_001.png", nullptr, nullptr};
    data[2184] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_084_001.png", "pixelart_084_color_001.png", nullptr, nullptr};
    data[2185] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_085_001.png", "pixelart_085_color_001.png", nullptr, nullptr};
    data[2186] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_086_001.png", "pixelart_086_color_001.png", nullptr, nullptr};
    data[2187] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_087_001.png", "pixelart_087_color_001.png", nullptr, nullptr};
    data[2188] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_088_001.png", "pixelart_088_color_001.png", nullptr, nullptr};
    data[2189] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_089_001.png", "pixelart_089_color_001.png", nullptr, nullptr};
    data[2190] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_090_001.png", "pixelart_090_color_001.png", nullptr, nullptr};
    data[2191] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_091_001.png", "pixelart_091_color_001.png", nullptr, nullptr};
    data[2192] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_092_001.png", "pixelart_092_color_001.png", nullptr, nullptr};
    data[2193] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_093_001.png", "pixelart_093_color_001.png", nullptr, nullptr};
    data[2194] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_094_001.png", "pixelart_094_color_001.png", nullptr, nullptr};
    data[2195] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_095_001.png", "pixelart_095_color_001.png", nullptr, nullptr};
    data[2196] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_096_001.png", "pixelart_096_color_001.png", nullptr, nullptr};
    data[2197] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_097_001.png", "pixelart_097_color_001.png", nullptr, nullptr};
    data[2198] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_098_001.png", "pixelart_098_color_001.png", nullptr, nullptr};
    data[2199] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_099_001.png", "pixelart_099_color_001.png", nullptr, nullptr};
    data[2200] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_100_001.png", "pixelart_100_color_001.png", nullptr, nullptr};
    data[2201] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_101_001.png", "pixelart_101_color_001.png", nullptr, nullptr};
    data[2202] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_102_001.png", "pixelart_102_color_001.png", nullptr, nullptr};
    data[2203] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_103_001.png", "pixelart_103_color_001.png", nullptr, nullptr};
    data[2204] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_104_001.png", "pixelart_104_color_001.png", nullptr, nullptr};
    data[2205] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_105_001.png", "pixelart_105_color_001.png", nullptr, nullptr};
    data[2206] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_106_001.png", "", nullptr, nullptr};
    data[2207] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_107_001.png", "pixelart_107_color_001.png", nullptr, nullptr};
    data[2208] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_108_001.png", "pixelart_108_color_001.png", nullptr, nullptr};
    data[2209] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_109_001.png", "pixelart_109_color_001.png", nullptr, nullptr};
    data[2210] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_110_001.png", "pixelart_110_color_001.png", nullptr, nullptr};
    data[2211] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_111_001.png", "pixelart_111_color_001.png", nullptr, nullptr};
    data[2212] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_112_001.png", "pixelart_112_color_001.png", nullptr, nullptr};
    data[2213] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_113_001.png", "pixelart_113_color_001.png", nullptr, nullptr};
    data[2214] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_114_001.png", "pixelart_114_color_001.png", nullptr, nullptr};
    data[2215] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_115_001.png", "pixelart_115_color_001.png", nullptr, nullptr};
    data[2216] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_116_001.png", "pixelart_116_color_001.png", nullptr, nullptr};
    data[2217] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_117_001.png", "pixelart_117_color_001.png", nullptr, nullptr};
    data[2218] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_118_001.png", "pixelart_118_color_001.png", nullptr, nullptr};
    data[2219] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_119_001.png", "pixelart_119_color_001.png", nullptr, nullptr};
    data[2220] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_120_001.png", "pixelart_120_color_001.png", nullptr, nullptr};
    data[2221] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_121_001.png", "pixelart_121_color_001.png", nullptr, nullptr};
    data[2222] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_122_001.png", "pixelart_122_color_001.png", nullptr, nullptr};
    data[2223] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_123_001.png", "pixelart_123_color_001.png", nullptr, nullptr};
    data[2224] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_124_001.png", "pixelart_124_color_001.png", nullptr, nullptr};
    data[2225] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_125_001.png", "pixelart_125_color_001.png", nullptr, nullptr};
    data[2226] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_126_001.png", "pixelart_126_color_001.png", nullptr, nullptr};
    data[2227] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_127_001.png", "pixelart_127_color_001.png", nullptr, nullptr};
    data[2228] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_128_001.png", "pixelart_128_color_001.png", nullptr, nullptr};
    data[2229] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_129_001.png", "pixelart_129_color_001.png", nullptr, nullptr};
    data[2230] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_130_001.png", "pixelart_130_color_001.png", nullptr, nullptr};
    data[2231] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_131_001.png", "pixelart_131_color_001.png", nullptr, nullptr};
    data[2232] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_132_001.png", "pixelart_132_color_001.png", nullptr, nullptr};
    data[2233] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_133_001.png", "pixelart_133_color_001.png", nullptr, nullptr};
    data[2234] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_134_001.png", "pixelart_134_color_001.png", nullptr, nullptr};
    data[2235] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_135_001.png", "pixelart_135_color_001.png", nullptr, nullptr};
    data[2236] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_136_001.png", "pixelart_136_color_001.png", nullptr, nullptr};
    data[2237] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_137_001.png", "pixelart_137_color_001.png", nullptr, nullptr};
    data[2238] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_138_001.png", "pixelart_138_color_001.png", nullptr, nullptr};
    data[2239] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_139_001.png", "pixelart_139_color_001.png", nullptr, nullptr};
    data[2240] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_140_001.png", "pixelart_140_color_001.png", nullptr, nullptr};
    data[2241] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_141_001.png", "pixelart_141_color_001.png", nullptr, nullptr};
    data[2242] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_142_001.png", "pixelart_142_color_001.png", nullptr, nullptr};
    data[2243] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_143_001.png", "pixelart_143_color_001.png", nullptr, nullptr};
    data[2244] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_144_001.png", "pixelart_144_color_001.png", nullptr, nullptr};
    data[2245] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_145_001.png", "pixelart_145_color_001.png", nullptr, nullptr};
    data[2246] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_146_001.png", "pixelart_146_color_001.png", nullptr, nullptr};
    data[2247] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_147_001.png", "pixelart_147_color_001.png", nullptr, nullptr};
    data[2248] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_148_001.png", "pixelart_148_color_001.png", nullptr, nullptr};
    data[2249] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_149_001.png", "pixelart_149_color_001.png", nullptr, nullptr};
    data[2250] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_150_001.png", "pixelart_150_color_001.png", nullptr, nullptr};
    data[2251] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_151_001.png", "pixelart_151_color_001.png", nullptr, nullptr};
    data[2252] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_152_001.png", "pixelart_152_color_001.png", nullptr, nullptr};
    data[2253] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_153_001.png", "pixelart_153_color_001.png", nullptr, nullptr};
    data[2254] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_154_001.png", "pixelart_154_color_001.png", nullptr, nullptr};
    data[2255] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_155_001.png", "pixelart_155_color_001.png", nullptr, nullptr};
    data[2256] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_156_001.png", "pixelart_156_color_001.png", nullptr, nullptr};
    data[2257] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_157_001.png", "pixelart_157_color_001.png", nullptr, nullptr};
    data[2258] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_158_001.png", "pixelart_158_color_001.png", nullptr, nullptr};
    data[2259] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_159_001.png", "pixelart_159_color_001.png", nullptr, nullptr};
    data[2260] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_160_001.png", "pixelart_160_color_001.png", nullptr, nullptr};
    data[2261] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_161_001.png", "pixelart_161_color_001.png", nullptr, nullptr};
    data[2262] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_162_001.png", "pixelart_162_color_001.png", nullptr, nullptr};
    data[2263] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_163_001.png", "pixelart_163_color_001.png", nullptr, nullptr};
    data[2264] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_164_001.png", "pixelart_164_color_001.png", nullptr, nullptr};
    data[2265] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_165_001.png", "pixelart_165_color_001.png", nullptr, nullptr};
    data[2266] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_166_001.png", "pixelart_166_color_001.png", nullptr, nullptr};
    data[2267] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_167_001.png", "pixelart_167_color_001.png", nullptr, nullptr};
    data[2268] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_168_001.png", "pixelart_168_color_001.png", nullptr, nullptr};
    data[2269] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_169_001.png", "pixelart_169_color_001.png", nullptr, nullptr};
    data[2270] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_170_001.png", "pixelart_170_color_001.png", nullptr, nullptr};
    data[2271] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_171_001.png", "pixelart_171_color_001.png", nullptr, nullptr};
    data[2272] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_172_001.png", "pixelart_172_color_001.png", nullptr, nullptr};
    data[2273] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_173_001.png", "pixelart_173_color_001.png", nullptr, nullptr};
    data[2274] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_174_001.png", "pixelart_174_color_001.png", nullptr, nullptr};
    data[2275] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_175_001.png", "pixelart_175_color_001.png", nullptr, nullptr};
    data[2276] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_176_001.png", "pixelart_176_color_001.png", nullptr, nullptr};
    data[2277] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_177_001.png", "pixelart_177_color_001.png", nullptr, nullptr};
    data[2278] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_178_001.png", "pixelart_178_color_001.png", nullptr, nullptr};
    data[2279] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_179_001.png", "pixelart_179_color_001.png", nullptr, nullptr};
    data[2280] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_180_001.png", "pixelart_180_color_001.png", nullptr, nullptr};
    data[2281] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_181_001.png", "pixelart_181_color_001.png", nullptr, nullptr};
    data[2282] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_182_001.png", "pixelart_182_color_001.png", nullptr, nullptr};
    data[2283] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_183_001.png", "pixelart_183_color_001.png", nullptr, nullptr};
    data[2284] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_184_001.png", "pixelart_184_color_001.png", nullptr, nullptr};
    data[2285] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_185_001.png", "pixelart_185_color_001.png", nullptr, nullptr};
    data[2286] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_186_001.png", "pixelart_186_color_001.png", nullptr, nullptr};
    data[2287] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_187_001.png", "pixelart_187_color_001.png", nullptr, nullptr};
    data[2288] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_188_001.png", "pixelart_188_color_001.png", nullptr, nullptr};
    data[2289] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_189_001.png", "pixelart_189_color_001.png", nullptr, nullptr};
    data[2290] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_190_001.png", "pixelart_190_color_001.png", nullptr, nullptr};
    data[2291] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_191_001.png", "pixelart_191_color_001.png", nullptr, nullptr};
    data[2292] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_192_001.png", "pixelart_192_color_001.png", nullptr, nullptr};
    data[2293] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_193_001.png", "pixelart_193_color_001.png", nullptr, nullptr};
    data[2294] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_194_001.png", "pixelart_194_color_001.png", nullptr, nullptr};
    data[2295] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_195_001.png", "pixelart_195_color_001.png", nullptr, nullptr};
    data[2296] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_196_001.png", "pixelart_196_color_001.png", nullptr, nullptr};
    data[2297] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_197_001.png", "pixelart_197_color_001.png", nullptr, nullptr};
    data[2298] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_198_001.png", "pixelart_198_color_001.png", nullptr, nullptr};
    data[2299] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_199_001.png", "pixelart_199_color_001.png", nullptr, nullptr};
    data[2300] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_200_001.png", "pixelart_200_color_001.png", nullptr, nullptr};
    data[2301] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_201_001.png", "pixelart_201_color_001.png", nullptr, nullptr};
    data[2302] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_202_001.png", "pixelart_202_color_001.png", nullptr, nullptr};
    data[2303] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_203_001.png", "pixelart_203_color_001.png", nullptr, nullptr};
    data[2304] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_204_001.png", "pixelart_204_color_001.png", nullptr, nullptr};
    data[2305] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_205_001.png", "pixelart_205_color_001.png", nullptr, nullptr};
    data[2306] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_206_001.png", "pixelart_206_color_001.png", nullptr, nullptr};
    data[2307] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_207_001.png", "pixelart_207_color_001.png", nullptr, nullptr};
    data[2308] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_208_001.png", "pixelart_208_color_001.png", nullptr, nullptr};
    data[2309] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_209_001.png", "pixelart_209_color_001.png", nullptr, nullptr};
    data[2310] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_210_001.png", "pixelart_210_color_001.png", nullptr, nullptr};
    data[2311] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_211_001.png", "pixelart_211_color_001.png", nullptr, nullptr};
    data[2312] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_212_001.png", "pixelart_212_color_001.png", nullptr, nullptr};
    data[2313] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_213_001.png", "pixelart_213_color_001.png", nullptr, nullptr};
    data[2314] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_214_001.png", "", nullptr, nullptr};
    data[2315] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_215_001.png", "pixelart_215_color_001.png", nullptr, nullptr};
    data[2316] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_216_001.png", "pixelart_216_color_001.png", nullptr, nullptr};
    data[2317] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_217_001.png", "pixelart_217_color_001.png", nullptr, nullptr};
    data[2318] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_218_001.png", "pixelart_218_color_001.png", nullptr, nullptr};
    data[2319] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_219_001.png", "pixelart_219_color_001.png", nullptr, nullptr};
    data[2320] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_220_001.png", "pixelart_220_color_001.png", nullptr, nullptr};
    data[2321] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_221_001.png", "pixelart_221_color_001.png", nullptr, nullptr};
    data[2322] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_222_001.png", "pixelart_222_color_001.png", nullptr, nullptr};
    data[2323] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_223_001.png", "pixelart_223_color_001.png", nullptr, nullptr};
    data[2324] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_224_001.png", "pixelart_224_color_001.png", nullptr, nullptr};
    data[2325] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_225_001.png", "pixelart_225_color_001.png", nullptr, nullptr};
    data[2326] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_226_001.png", "pixelart_226_color_001.png", nullptr, nullptr};
    data[2327] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_227_001.png", "pixelart_227_color_001.png", nullptr, nullptr};
    data[2328] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_228_001.png", "pixelart_228_color_001.png", nullptr, nullptr};
    data[2329] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_229_001.png", "pixelart_229_color_001.png", nullptr, nullptr};
    data[2330] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_230_001.png", "pixelart_230_color_001.png", nullptr, nullptr};
    data[2331] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_231_001.png", "pixelart_231_color_001.png", nullptr, nullptr};
    data[2332] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_232_001.png", "pixelart_232_color_001.png", nullptr, nullptr};
    data[2333] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_233_001.png", "pixelart_233_color_001.png", nullptr, nullptr};
    data[2334] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_234_001.png", "pixelart_234_color_001.png", nullptr, nullptr};
    data[2335] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_235_001.png", "pixelart_235_color_001.png", nullptr, nullptr};
    data[2336] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_236_001.png", "", nullptr, nullptr};
    data[2337] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_237_001.png", "", nullptr, nullptr};
    data[2338] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_238_001.png", "", nullptr, nullptr};
    data[2339] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_239_001.png", "", nullptr, nullptr};
    data[2340] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_240_001.png", "pixelart_240_color_001.png", nullptr, nullptr};
    data[2341] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_241_001.png", "pixelart_241_color_001.png", nullptr, nullptr};
    data[2342] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_242_001.png", "pixelart_242_color_001.png", nullptr, nullptr};
    data[2343] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_243_001.png", "pixelart_243_color_001.png", nullptr, nullptr};
    data[2344] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_244_001.png", "pixelart_244_color_001.png", nullptr, nullptr};
    data[2345] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_245_001.png", "pixelart_245_color_001.png", nullptr, nullptr};
    data[2346] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_246_001.png", "pixelart_246_color_001.png", nullptr, nullptr};
    data[2347] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_247_001.png", "pixelart_247_color_001.png", nullptr, nullptr};
    data[2348] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_248_001.png", "", nullptr, nullptr};
    data[2349] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_249_001.png", "", nullptr, nullptr};
    data[2350] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_250_001.png", "", nullptr, nullptr};
    data[2351] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_251_001.png", "", nullptr, nullptr};
    data[2352] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_252_001.png", "", nullptr, nullptr};
    data[2353] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_253_001.png", "pixelart_253_color_001.png", nullptr, nullptr};
    data[2354] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_254_001.png", "pixelart_254_color_001.png", nullptr, nullptr};
    data[2355] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_255_001.png", "pixelart_255_color_001.png", nullptr, nullptr};
    data[2356] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_256_001.png", "", nullptr, nullptr};
    data[2357] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_257_001.png", "", nullptr, nullptr};
    data[2358] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_258_001.png", "", nullptr, nullptr};
    data[2359] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_259_001.png", "pixelart_259_color_001.png", nullptr, nullptr};
    data[2360] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_260_001.png", "pixelart_260_color_001.png", nullptr, nullptr};
    data[2361] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_261_001.png", "pixelart_261_color_001.png", nullptr, nullptr};
    data[2362] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_262_001.png", "pixelart_262_color_001.png", nullptr, nullptr};
    data[2363] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_263_001.png", "pixelart_263_color_001.png", nullptr, nullptr};
    data[2364] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_264_001.png", "pixelart_264_color_001.png", nullptr, nullptr};
    data[2365] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_265_001.png", "pixelart_265_color_001.png", nullptr, nullptr};
    data[2366] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_266_001.png", "pixelart_266_color_001.png", nullptr, nullptr};
    data[2367] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_267_001.png", "pixelart_267_color_001.png", nullptr, nullptr};
    data[2368] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_268_001.png", "pixelart_268_color_001.png", nullptr, nullptr};
    data[2369] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_269_001.png", "pixelart_269_color_001.png", nullptr, nullptr};
    data[2370] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_270_001.png", "pixelart_270_color_001.png", nullptr, nullptr};
    data[2371] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_271_001.png", "pixelart_271_color_001.png", nullptr, nullptr};
    data[2372] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_272_001.png", "pixelart_272_color_001.png", nullptr, nullptr};
    data[2373] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_273_001.png", "pixelart_273_color_001.png", nullptr, nullptr};
    data[2374] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_274_001.png", "pixelart_274_color_001.png", nullptr, nullptr};
    data[2375] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_275_001.png", "pixelart_275_color_001.png", nullptr, nullptr};
    data[2376] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_276_001.png", "pixelart_276_color_001.png", nullptr, nullptr};
    data[2377] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_277_001.png", "pixelart_277_color_001.png", nullptr, nullptr};
    data[2378] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_278_001.png", "pixelart_278_color_001.png", nullptr, nullptr};
    data[2379] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_279_001.png", "pixelart_279_color_001.png", nullptr, nullptr};
    data[2380] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_280_001.png", "pixelart_280_color_001.png", nullptr, nullptr};
    data[2381] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_281_001.png", "pixelart_281_color_001.png", nullptr, nullptr};
    data[2382] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_282_001.png", "pixelart_282_color_001.png", nullptr, nullptr};
    data[2383] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_283_001.png", "pixelart_283_color_001.png", nullptr, nullptr};
    data[2384] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_284_001.png", "pixelart_284_color_001.png", nullptr, nullptr};
    data[2385] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_285_001.png", "pixelart_285_color_001.png", nullptr, nullptr};
    data[2386] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_286_001.png", "pixelart_286_color_001.png", nullptr, nullptr};
    data[2387] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_287_001.png", "pixelart_287_color_001.png", nullptr, nullptr};
    data[2388] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_288_001.png", "pixelart_288_color_001.png", nullptr, nullptr};
    data[2389] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_289_001.png", "pixelart_289_color_001.png", nullptr, nullptr};
    data[2390] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_290_001.png", "pixelart_290_color_001.png", nullptr, nullptr};
    data[2391] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_291_001.png", "pixelart_291_color_001.png", nullptr, nullptr};
    data[2392] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_292_001.png", "pixelart_292_color_001.png", nullptr, nullptr};
    data[2393] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_293_001.png", "", nullptr, nullptr};
    data[2394] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_294_001.png", "", nullptr, nullptr};
    data[2395] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_295_001.png", "", nullptr, nullptr};
    data[2396] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_296_001.png", "pixelart_296_color_001.png", nullptr, nullptr};
    data[2397] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_297_001.png", "pixelart_297_color_001.png", nullptr, nullptr};
    data[2398] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_298_001.png", "pixelart_298_color_001.png", nullptr, nullptr};
    data[2399] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_299_001.png", "pixelart_299_color_001.png", nullptr, nullptr};
    data[2400] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_300_001.png", "pixelart_300_color_001.png", nullptr, nullptr};
    data[2401] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_301_001.png", "pixelart_301_color_001.png", nullptr, nullptr};
    data[2402] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_302_001.png", "pixelart_302_color_001.png", nullptr, nullptr};
    data[2403] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_303_001.png", "pixelart_303_color_001.png", nullptr, nullptr};
    data[2404] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_304_001.png", "pixelart_304_color_001.png", nullptr, nullptr};
    data[2405] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_305_001.png", "pixelart_305_color_001.png", nullptr, nullptr};
    data[2406] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_306_001.png", "", nullptr, nullptr};
    data[2407] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_307_001.png", "pixelart_307_color_001.png", nullptr, nullptr};
    data[2408] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_308_001.png", "pixelart_308_color_001.png", nullptr, nullptr};
    data[2409] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_309_001.png", "pixelart_309_color_001.png", nullptr, nullptr};
    data[2410] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_310_001.png", "pixelart_310_color_001.png", nullptr, nullptr};
    data[2411] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_311_001.png", "pixelart_311_color_001.png", nullptr, nullptr};
    data[2412] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_312_001.png", "pixelart_312_color_001.png", nullptr, nullptr};
    data[2413] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_313_001.png", "pixelart_313_color_001.png", nullptr, nullptr};
    data[2414] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_314_001.png", "pixelart_314_color_001.png", nullptr, nullptr};
    data[2415] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_315_001.png", "pixelart_315_color_001.png", nullptr, nullptr};
    data[2416] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_316_001.png", "pixelart_316_color_001.png", nullptr, nullptr};
    data[2417] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_317_001.png", "pixelart_317_color_001.png", nullptr, nullptr};
    data[2418] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_318_001.png", "pixelart_318_color_001.png", nullptr, nullptr};
    data[2419] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_319_001.png", "pixelart_319_color_001.png", nullptr, nullptr};
    data[2420] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_320_001.png", "pixelart_320_color_001.png", nullptr, nullptr};
    data[2421] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_321_001.png", "pixelart_321_color_001.png", nullptr, nullptr};
    data[2422] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_322_001.png", "pixelart_322_color_001.png", nullptr, nullptr};
    data[2423] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_323_001.png", "pixelart_323_color_001.png", nullptr, nullptr};
    data[2424] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_324_001.png", "pixelart_324_color_001.png", nullptr, nullptr};
    data[2425] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_325_001.png", "pixelart_325_color_001.png", nullptr, nullptr};
    data[2426] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_326_001.png", "pixelart_326_color_001.png", nullptr, nullptr};
    data[2427] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_327_001.png", "pixelart_327_color_001.png", nullptr, nullptr};
    data[2428] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_328_001.png", "pixelart_328_color_001.png", nullptr, nullptr};
    data[2429] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_329_001.png", "pixelart_329_color_001.png", nullptr, nullptr};
    data[2430] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_330_001.png", "pixelart_330_color_001.png", nullptr, nullptr};
    data[2431] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_331_001.png", "pixelart_331_color_001.png", nullptr, nullptr};
    data[2432] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_332_001.png", "pixelart_332_color_001.png", nullptr, nullptr};
    data[2433] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_333_001.png", "pixelart_333_color_001.png", nullptr, nullptr};
    data[2434] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_334_001.png", "", nullptr, nullptr};
    data[2435] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_335_001.png", "", nullptr, nullptr};
    data[2436] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_336_001.png", "", nullptr, nullptr};
    data[2437] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_337_001.png", "", nullptr, nullptr};
    data[2438] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_338_001.png", "", nullptr, nullptr};
    data[2439] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_339_001.png", "", nullptr, nullptr};
    data[2440] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_340_001.png", "", nullptr, nullptr};
    data[2441] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_341_001.png", "", nullptr, nullptr};
    data[2442] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_342_001.png", "", nullptr, nullptr};
    data[2443] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_343_001.png", "", nullptr, nullptr};
    data[2444] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_344_001.png", "", nullptr, nullptr};
    data[2445] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_345_001.png", "", nullptr, nullptr};
    data[2446] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_346_001.png", "", nullptr, nullptr};
    data[2447] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_347_001.png", "", nullptr, nullptr};
    data[2448] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_348_001.png", "", nullptr, nullptr};
    data[2449] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_349_001.png", "", nullptr, nullptr};
    data[2450] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_350_001.png", "", nullptr, nullptr};
    data[2451] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_351_001.png", "", nullptr, nullptr};
    data[2452] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_352_001.png", "pixelart_352_color_001.png", nullptr, nullptr};
    data[2453] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_353_001.png", "pixelart_353_color_001.png", nullptr, nullptr};
    data[2454] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_354_001.png", "pixelart_354_color_001.png", nullptr, nullptr};
    data[2455] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_355_001.png", "", nullptr, nullptr};
    data[2456] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_356_001.png", "pixelart_356_color_001.png", nullptr, nullptr};
    data[2457] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_357_001.png", "pixelart_357_color_001.png", nullptr, nullptr};
    data[2458] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_358_001.png", "pixelart_358_color_001.png", nullptr, nullptr};
    data[2459] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_359_001.png", "pixelart_359_color_001.png", nullptr, nullptr};
    data[2460] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_360_001.png", "pixelart_360_color_001.png", nullptr, nullptr};
    data[2461] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_361_001.png", "pixelart_361_color_001.png", nullptr, nullptr};
    data[2462] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_362_001.png", "pixelart_362_color_001.png", nullptr, nullptr};
    data[2463] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_363_001.png", "pixelart_363_color_001.png", nullptr, nullptr};
    data[2464] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_364_001.png", "pixelart_364_color_001.png", nullptr, nullptr};
    data[2465] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_365_001.png", "pixelart_365_color_001.png", nullptr, nullptr};
    data[2466] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_366_001.png", "", nullptr, nullptr};
    data[2467] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_367_001.png", "pixelart_367_color_001.png", nullptr, nullptr};
    data[2468] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_368_001.png", "pixelart_368_color_001.png", nullptr, nullptr};
    data[2469] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_369_001.png", "pixelart_369_color_001.png", nullptr, nullptr};
    data[2470] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_370_001.png", "pixelart_370_color_001.png", nullptr, nullptr};
    data[2471] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_371_001.png", "pixelart_371_color_001.png", nullptr, nullptr};
    data[2472] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_372_001.png", "pixelart_372_color_001.png", nullptr, nullptr};
    data[2473] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_373_001.png", "pixelart_373_color_001.png", nullptr, nullptr};
    data[2474] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_374_001.png", "pixelart_374_color_001.png", nullptr, nullptr};
    data[2475] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_375_001.png", "pixelart_375_color_001.png", nullptr, nullptr};
    data[2476] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_376_001.png", "pixelart_376_color_001.png", nullptr, nullptr};
    data[2477] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_377_001.png", "pixelart_377_color_001.png", nullptr, nullptr};
    data[2478] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_378_001.png", "pixelart_378_color_001.png", nullptr, nullptr};
    data[2479] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_379_001.png", "pixelart_379_color_001.png", nullptr, nullptr};
    data[2480] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_380_001.png", "pixelart_380_color_001.png", nullptr, nullptr};
    data[2481] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_381_001.png", "pixelart_381_color_001.png", nullptr, nullptr};
    data[2482] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_382_001.png", "pixelart_382_color_001.png", nullptr, nullptr};
    data[2483] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_383_001.png", "pixelart_383_color_001.png", nullptr, nullptr};
    data[2484] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_384_001.png", "", nullptr, nullptr};
    data[2485] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_385_001.png", "", nullptr, nullptr};
    data[2486] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_386_001.png", "", nullptr, nullptr};
    data[2487] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_387_001.png", "", nullptr, nullptr};
    data[2488] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_388_001.png", "pixelart_388_color_001.png", nullptr, nullptr};
    data[2489] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_389_001.png", "pixelart_389_color_001.png", nullptr, nullptr};
    data[2490] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_390_001.png", "pixelart_390_color_001.png", nullptr, nullptr};
    data[2491] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_391_001.png", "pixelart_391_color_001.png", nullptr, nullptr};
    data[2492] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_392_001.png", "pixelart_392_color_001.png", nullptr, nullptr};
    data[2493] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_393_001.png", "pixelart_393_color_001.png", nullptr, nullptr};
    data[2494] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_394_001.png", "pixelart_394_color_001.png", nullptr, nullptr};
    data[2495] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_395_001.png", "pixelart_395_color_001.png", nullptr, nullptr};
    data[2496] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_396_001.png", "", nullptr, nullptr};
    data[2497] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_397_001.png", "", nullptr, nullptr};
    data[2498] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_398_001.png", "pixelart_398_color_001.png", nullptr, nullptr};
    data[2499] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_399_001.png", "pixelart_399_color_001.png", nullptr, nullptr};
    data[2500] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_400_001.png", "pixelart_400_color_001.png", nullptr, nullptr};
    data[2501] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_401_001.png", "pixelart_401_color_001.png", nullptr, nullptr};
    data[2502] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_402_001.png", "pixelart_402_color_001.png", nullptr, nullptr};
    data[2503] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_403_001.png", "pixelart_403_color_001.png", nullptr, nullptr};
    data[2504] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_404_001.png", "pixelart_404_color_001.png", nullptr, nullptr};
    data[2505] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_405_001.png", "pixelart_405_color_001.png", nullptr, nullptr};
    data[2506] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_406_001.png", "pixelart_406_color_001.png", nullptr, nullptr};
    data[2507] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_407_001.png", "pixelart_407_color_001.png", nullptr, nullptr};
    data[2508] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_408_001.png", "pixelart_408_color_001.png", nullptr, nullptr};
    data[2509] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_409_001.png", "pixelart_409_color_001.png", nullptr, nullptr};
    data[2510] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_410_001.png", "pixelart_410_color_001.png", nullptr, nullptr};
    data[2511] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_411_001.png", "pixelart_411_color_001.png", nullptr, nullptr};
    data[2512] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_412_001.png", "pixelart_412_color_001.png", nullptr, nullptr};
    data[2513] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_413_001.png", "pixelart_413_color_001.png", nullptr, nullptr};
    data[2514] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_414_001.png", "pixelart_414_color_001.png", nullptr, nullptr};
    data[2515] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_415_001.png", "pixelart_415_color_001.png", nullptr, nullptr};
    data[2516] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_416_001.png", "pixelart_416_color_001.png", nullptr, nullptr};
    data[2517] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_417_001.png", "pixelart_417_color_001.png", nullptr, nullptr};
    data[2518] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_418_001.png", "pixelart_418_color_001.png", nullptr, nullptr};
    data[2519] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_419_001.png", "", nullptr, nullptr};
    data[2520] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_420_001.png", "", nullptr, nullptr};
    data[2521] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_421_001.png", "", nullptr, nullptr};
    data[2522] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_422_001.png", "", nullptr, nullptr};
    data[2523] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_423_001.png", "", nullptr, nullptr};
    data[2524] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_424_001.png", "pixelart_424_color_001.png", nullptr, nullptr};
    data[2525] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_425_001.png", "", nullptr, nullptr};
    data[2526] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_426_001.png", "pixelart_426_color_001.png", nullptr, nullptr};
    data[2527] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_427_001.png", "pixelart_427_color_001.png", nullptr, nullptr};
    data[2528] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_428_001.png", "pixelart_428_color_001.png", nullptr, nullptr};
    data[2529] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_429_001.png", "pixelart_429_color_001.png", nullptr, nullptr};
    data[2530] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_430_001.png", "pixelart_430_color_001.png", nullptr, nullptr};
    data[2531] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_431_001.png", "pixelart_431_color_001.png", nullptr, nullptr};
    data[2532] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_432_001.png", "pixelart_432_color_001.png", nullptr, nullptr};
    data[2533] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_433_001.png", "pixelart_433_color_001.png", nullptr, nullptr};
    data[2534] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_434_001.png", "pixelart_434_color_001.png", nullptr, nullptr};
    data[2535] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_435_001.png", "pixelart_435_color_001.png", nullptr, nullptr};
    data[2536] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_436_001.png", "pixelart_436_color_001.png", nullptr, nullptr};
    data[2537] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_437_001.png", "pixelart_437_color_001.png", nullptr, nullptr};
    data[2538] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_438_001.png", "pixelart_438_color_001.png", nullptr, nullptr};
    data[2539] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_439_001.png", "", nullptr, nullptr};
    data[2540] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_440_001.png", "pixelart_440_color_001.png", nullptr, nullptr};
    data[2541] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_441_001.png", "", nullptr, nullptr};
    data[2542] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_442_001.png", "pixelart_442_color_001.png", nullptr, nullptr};
    data[2543] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_443_001.png", "", nullptr, nullptr};
    data[2544] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_444_001.png", "pixelart_444_color_001.png", nullptr, nullptr};
    data[2545] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_445_001.png", "", nullptr, nullptr};
    data[2546] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_446_001.png", "pixelart_446_color_001.png", nullptr, nullptr};
    data[2547] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_447_001.png", "", nullptr, nullptr};
    data[2548] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_448_001.png", "pixelart_448_color_001.png", nullptr, nullptr};
    data[2549] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_449_001.png", "", nullptr, nullptr};
    data[2550] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_450_001.png", "pixelart_450_color_001.png", nullptr, nullptr};
    data[2551] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_451_001.png", "pixelart_451_color_001.png", nullptr, nullptr};
    data[2552] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_452_001.png", "pixelart_452_color_001.png", nullptr, nullptr};
    data[2553] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_453_001.png", "pixelart_453_color_001.png", nullptr, nullptr};
    data[2554] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_454_001.png", "pixelart_454_color_001.png", nullptr, nullptr};
    data[2555] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_455_001.png", "", nullptr, nullptr};
    data[2556] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_456_001.png", "pixelart_456_color_001.png", nullptr, nullptr};
    data[2557] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_457_001.png", "", nullptr, nullptr};
    data[2558] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_458_001.png", "pixelart_458_color_001.png", nullptr, nullptr};
    data[2559] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_459_001.png", "pixelart_459_color_001.png", nullptr, nullptr};
    data[2560] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_460_001.png", "", nullptr, nullptr};
    data[2561] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_461_001.png", "", nullptr, nullptr};
    data[2562] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_462_001.png", "pixelart_462_color_001.png", nullptr, nullptr};
    data[2563] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_463_001.png", "", nullptr, nullptr};
    data[2564] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_464_001.png", "pixelart_464_color_001.png", nullptr, nullptr};
    data[2565] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_465_001.png", "", nullptr, nullptr};
    data[2566] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_466_001.png", "pixelart_466_color_001.png", nullptr, nullptr};
    data[2567] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_467_001.png", "", nullptr, nullptr};
    data[2568] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_468_001.png", "pixelart_468_color_001.png", nullptr, nullptr};
    data[2569] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_469_001.png", "", nullptr, nullptr};
    data[2570] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_470_001.png", "pixelart_470_color_001.png", nullptr, nullptr};
    data[2571] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_471_001.png", "", nullptr, nullptr};
    data[2572] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_472_001.png", "pixelart_472_color_001.png", nullptr, nullptr};
    data[2573] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_473_001.png", "", nullptr, nullptr};
    data[2574] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_474_001.png", "pixelart_474_color_001.png", nullptr, nullptr};
    data[2575] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_475_001.png", "", nullptr, nullptr};
    data[2576] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_476_001.png", "pixelart_476_color_001.png", nullptr, nullptr};
    data[2577] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_477_001.png", "", nullptr, nullptr};
    data[2578] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_478_001.png", "pixelart_478_color_001.png", nullptr, nullptr};
    data[2579] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_479_001.png", "", nullptr, nullptr};
    data[2580] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_480_001.png", "pixelart_480_color_001.png", nullptr, nullptr};
    data[2581] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_481_001.png", "pixelart_481_color_001.png", nullptr, nullptr};
    data[2582] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_482_001.png", "pixelart_482_color_001.png", nullptr, nullptr};
    data[2583] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_483_001.png", "pixelart_483_color_001.png", nullptr, nullptr};
    data[2584] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_484_001.png", "pixelart_484_color_001.png", nullptr, nullptr};
    data[2585] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_485_001.png", "pixelart_485_color_001.png", nullptr, nullptr};
    data[2586] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_486_001.png", "pixelart_486_color_001.png", nullptr, nullptr};
    data[2587] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_487_001.png", "pixelart_487_color_001.png", nullptr, nullptr};
    data[2588] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_488_001.png", "pixelart_488_color_001.png", nullptr, nullptr};
    data[2589] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_489_001.png", "pixelart_489_color_001.png", nullptr, nullptr};
    data[2590] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_490_001.png", "pixelart_490_color_001.png", nullptr, nullptr};
    data[2591] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_491_001.png", "pixelart_491_color_001.png", nullptr, nullptr};
    data[2592] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_492_001.png", "pixelart_492_color_001.png", nullptr, nullptr};
    data[2593] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_493_001.png", "", nullptr, nullptr};
    data[2594] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_494_001.png", "", nullptr, nullptr};
    data[2595] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_495_001.png", "", nullptr, nullptr};
    data[2596] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_496_001.png", "", nullptr, nullptr};
    data[2597] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_497_001.png", "", nullptr, nullptr};
    data[2598] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_498_001.png", "pixelart_498_color_001.png", nullptr, nullptr};
    data[2599] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_499_001.png", "pixelart_499_color_001.png", nullptr, nullptr};
    data[2600] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_500_001.png", "pixelart_500_color_001.png", nullptr, nullptr};
    data[2601] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_501_001.png", "pixelart_501_color_001.png", nullptr, nullptr};
    data[2602] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_502_001.png", "pixelart_502_color_001.png", nullptr, nullptr};
    data[2603] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_503_001.png", "pixelart_503_color_001.png", nullptr, nullptr};
    data[2604] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_504_001.png", "pixelart_504_color_001.png", nullptr, nullptr};
    data[2605] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_505_001.png", "pixelart_505_color_001.png", nullptr, nullptr};
    data[2606] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_506_001.png", "pixelart_506_color_001.png", nullptr, nullptr};
    data[2607] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_507_001.png", "", nullptr, nullptr};
    data[2608] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_508_001.png", "", nullptr, nullptr};
    data[2609] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_509_001.png", "", nullptr, nullptr};
    data[2610] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_510_001.png", "", nullptr, nullptr};
    data[2611] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_511_001.png", "", nullptr, nullptr};
    data[2612] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_512_001.png", "", nullptr, nullptr};
    data[2613] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_513_001.png", "", nullptr, nullptr};
    data[2614] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_514_001.png", "", nullptr, nullptr};
    data[2615] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_515_001.png", "", nullptr, nullptr};
    data[2616] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_516_001.png", "", nullptr, nullptr};
    data[2617] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_517_001.png", "", nullptr, nullptr};
    data[2618] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_518_001.png", "", nullptr, nullptr};
    data[2619] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_519_001.png", "", nullptr, nullptr};
    data[2620] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_520_001.png", "", nullptr, nullptr};
    data[2621] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_521_001.png", "", nullptr, nullptr};
    data[2622] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_522_001.png", "", nullptr, nullptr};
    data[2623] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_523_001.png", "", nullptr, nullptr};
    data[2624] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_524_001.png", "", nullptr, nullptr};
    data[2625] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_525_001.png", "", nullptr, nullptr};
    data[2626] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_526_001.png", "pixelart_526_color_001.png", nullptr, nullptr};
    data[2627] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_527_001.png", "pixelart_527_color_001.png", nullptr, nullptr};
    data[2628] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_528_001.png", "pixelart_528_color_001.png", nullptr, nullptr};
    data[2629] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_529_001.png", "pixelart_529_color_001.png", nullptr, nullptr};
    data[2630] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_530_001.png", "pixelart_530_color_001.png", nullptr, nullptr};
    data[2631] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_531_001.png", "pixelart_454_color_001.png", nullptr, nullptr};
    data[2632] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_532_001.png", "pixelart_532_color_001.png", nullptr, nullptr};
    data[2633] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_533_001.png", "pixelart_533_color_001.png", nullptr, nullptr};
    data[2634] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_534_001.png", "pixelart_534_color_001.png", nullptr, nullptr};
    data[2635] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_535_001.png", "", nullptr, nullptr};
    data[2636] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_536_001.png", "", nullptr, nullptr};
    data[2637] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_537_001.png", "pixelart_537_color_001.png", nullptr, nullptr};
    data[2638] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_538_001.png", "", nullptr, nullptr};
    data[2639] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_539_001.png", "", nullptr, nullptr};
    data[2640] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_540_001.png", "pixelart_540_color_001.png", nullptr, nullptr};
    data[2641] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_541_001.png", "", nullptr, nullptr};
    data[2642] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_542_001.png", "pixelart_542_color_001.png", nullptr, nullptr};
    data[2643] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_543_001.png", "", nullptr, nullptr};
    data[2644] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_544_001.png", "pixelart_544_color_001.png", nullptr, nullptr};
    data[2645] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_545_001.png", "", nullptr, nullptr};
    data[2646] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_546_001.png", "", nullptr, nullptr};
    data[2647] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_547_001.png", "pixelart_547_color_001.png", nullptr, nullptr};
    data[2648] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_548_001.png", "", nullptr, nullptr};
    data[2649] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_549_001.png", "pixelart_549_color_001.png", nullptr, nullptr};
    data[2650] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_550_001.png", "", nullptr, nullptr};
    data[2651] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_551_001.png", "pixelart_551_color_001.png", nullptr, nullptr};
    data[2652] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_552_001.png", "", nullptr, nullptr};
    data[2653] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_553_001.png", "", nullptr, nullptr};
    data[2654] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_554_001.png", "pixelart_554_color_001.png", nullptr, nullptr};
    data[2655] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_555_001.png", "", nullptr, nullptr};
    data[2656] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_556_001.png", "", nullptr, nullptr};
    data[2657] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_557_001.png", "pixelart_557_color_001.png", nullptr, nullptr};
    data[2658] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_558_001.png", "", nullptr, nullptr};
    data[2659] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_559_001.png", "", nullptr, nullptr};
    data[2660] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_560_001.png", "pixelart_560_color_001.png", nullptr, nullptr};
    data[2661] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_561_001.png", "", nullptr, nullptr};
    data[2662] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_562_001.png", "pixelart_562_color_001.png", nullptr, nullptr};
    data[2663] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_563_001.png", "", nullptr, nullptr};
    data[2664] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_564_001.png", "pixelart_564_color_001.png", nullptr, nullptr};
    data[2665] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_565_001.png", "", nullptr, nullptr};
    data[2666] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_566_001.png", "pixelart_566_color_001.png", nullptr, nullptr};
    data[2667] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_567_001.png", "", nullptr, nullptr};
    data[2668] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_568_001.png", "pixelart_568_color_001.png", nullptr, nullptr};
    data[2669] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_569_001.png", "", nullptr, nullptr};
    data[2670] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_570_001.png", "pixelart_570_color_001.png", nullptr, nullptr};
    data[2671] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_571_001.png", "", nullptr, nullptr};
    data[2672] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_572_001.png", "", nullptr, nullptr};
    data[2673] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_573_001.png", "pixelart_573_color_001.png", nullptr, nullptr};
    data[2674] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_574_001.png", "", nullptr, nullptr};
    data[2675] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_575_001.png", "", nullptr, nullptr};
    data[2676] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_576_001.png", "pixelart_576_color_001.png", nullptr, nullptr};
    data[2677] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_577_001.png", "", nullptr, nullptr};
    data[2678] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_578_001.png", "", nullptr, nullptr};
    data[2679] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_579_001.png", "pixelart_579_color_001.png", nullptr, nullptr};
    data[2680] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_580_001.png", "", nullptr, nullptr};
    data[2681] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_581_001.png", "pixelart_581_color_001.png", nullptr, nullptr};
    data[2682] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_582_001.png", "", nullptr, nullptr};
    data[2683] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_583_001.png", "", nullptr, nullptr};
    data[2684] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_584_001.png", "pixelart_584_color_001.png", nullptr, nullptr};
    data[2685] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_585_001.png", "", nullptr, nullptr};
    data[2686] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_586_001.png", "", nullptr, nullptr};
    data[2687] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_587_001.png", "pixelart_587_color_001.png", nullptr, nullptr};
    data[2688] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_588_001.png", "pixelart_588_color_001.png", nullptr, nullptr};
    data[2689] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_589_001.png", "pixelart_589_color_001.png", nullptr, nullptr};
    data[2690] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_590_001.png", "", nullptr, nullptr};
    data[2691] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_591_001.png", "pixelart_591_color_001.png", nullptr, nullptr};
    data[2692] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_592_001.png", "pixelart_592_color_001.png", nullptr, nullptr};
    data[2693] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_593_001.png", "pixelart_593_color_001.png", nullptr, nullptr};
    data[2694] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_594_001.png", "pixelart_594_color_001.png", nullptr, nullptr};
    data[2695] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_595_001.png", "", nullptr, nullptr};
    data[2696] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_596_001.png", "pixelart_596_color_001.png", nullptr, nullptr};
    data[2697] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_597_001.png", "pixelart_597_color_001.png", nullptr, nullptr};
    data[2698] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_598_001.png", "pixelart_598_color_001.png", nullptr, nullptr};
    data[2699] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_599_001.png", "pixelart_599_color_001.png", nullptr, nullptr};
    data[2700] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_600_001.png", "pixelart_600_color_001.png", nullptr, nullptr};
    data[2703] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2704] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2708] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_01_001.png", "", nullptr, nullptr};
    data[2709] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_01_o_001.png", "", nullptr, nullptr};
    data[2710] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_01_s_001.png", "", nullptr, nullptr};
    data[2711] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_01b_001.png", "", nullptr, nullptr};
    data[2712] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_01b_o_001.png", "", nullptr, nullptr};
    data[2713] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_01b_s_001.png", "", nullptr, nullptr};
    data[2714] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_02_001.png", "", nullptr, nullptr};
    data[2715] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_02_o_001.png", "", nullptr, nullptr};
    data[2716] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_02_s_001.png", "", nullptr, nullptr};
    data[2717] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_02b_001.png", "", nullptr, nullptr};
    data[2718] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_02b_o_001.png", "", nullptr, nullptr};
    data[2719] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_02b_s_001.png", "", nullptr, nullptr};
    data[2720] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_03_001.png", "", nullptr, nullptr};
    data[2721] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_03_o_001.png", "", nullptr, nullptr};
    data[2722] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_03_s_001.png", "", nullptr, nullptr};
    data[2723] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_03b_001.png", "", nullptr, nullptr};
    data[2724] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_03b_o_001.png", "", nullptr, nullptr};
    data[2725] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_03b_s_001.png", "", nullptr, nullptr};
    data[2726] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_04_001.png", "", nullptr, nullptr};
    data[2727] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_04_o_001.png", "", nullptr, nullptr};
    data[2728] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_04_s_001.png", "", nullptr, nullptr};
    data[2729] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_04b_001.png", "", nullptr, nullptr};
    data[2730] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_04b_o_001.png", "", nullptr, nullptr};
    data[2731] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_04b_s_001.png", "", nullptr, nullptr};
    data[2732] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_05_001.png", "gdh_01_1_05_2_001.png", nullptr, nullptr};
    data[2733] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_05_o_001.png", "", nullptr, nullptr};
    data[2734] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_05_s_001.png", "", nullptr, nullptr};
    data[2735] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_05b_001.png", "gdh_01_1_05b_2_001.png", nullptr, nullptr};
    data[2736] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_05b_o_001.png", "", nullptr, nullptr};
    data[2737] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_05b_s_001.png", "", nullptr, nullptr};
    data[2738] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_06_001.png", "gdh_01_1_06_2_001.png", nullptr, nullptr};
    data[2739] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_06_o_001.png", "", nullptr, nullptr};
    data[2740] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_06_s_001.png", "", nullptr, nullptr};
    data[2741] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_06b_001.png", "gdh_01_1_06b_2_001.png", nullptr, nullptr};
    data[2742] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_06b_o_001.png", "", nullptr, nullptr};
    data[2743] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_06b_s_001.png", "", nullptr, nullptr};
    data[2744] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_07_001.png", "gdh_01_1_07_2_001.png", nullptr, nullptr};
    data[2745] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_07b_001.png", "gdh_01_1_07b_2_001.png", nullptr, nullptr};
    data[2746] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_08_001.png", "gdh_01_1_08_2_001.png", nullptr, nullptr};
    data[2747] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_08b_001.png", "gdh_01_1_08b_2_001.png", nullptr, nullptr};
    data[2748] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_09_001.png", "gdh_01_1_09_2_001.png", nullptr, nullptr};
    data[2749] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_09b_001.png", "gdh_01_1_09b_2_001.png", nullptr, nullptr};
    data[2750] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_10_001.png", "gdh_01_1_10_2_001.png", nullptr, nullptr};
    data[2751] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_10b_001.png", "gdh_01_1_10b_2_001.png", nullptr, nullptr};
    data[2752] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_11_001.png", "gdh_01_1_11_2_001.png", nullptr, nullptr};
    data[2753] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_11_o_001.png", "", nullptr, nullptr};
    data[2754] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_11_s_001.png", "", nullptr, nullptr};
    data[2755] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_11b_001.png", "gdh_01_1_11b_2_001.png", nullptr, nullptr};
    data[2756] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_11b_o_001.png", "", nullptr, nullptr};
    data[2757] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_11b_s_001.png", "", nullptr, nullptr};
    data[2758] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_12_001.png", "gdh_01_1_12_2_001.png", nullptr, nullptr};
    data[2759] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_12_o_001.png", "", nullptr, nullptr};
    data[2760] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_12_s_001.png", "", nullptr, nullptr};
    data[2761] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_12b_001.png", "gdh_01_1_12b_2_001.png", nullptr, nullptr};
    data[2762] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_12b_o_001.png", "", nullptr, nullptr};
    data[2763] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_1_12b_s_001.png", "", nullptr, nullptr};
    data[2764] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_01_001.png", "gdh_01_2_01_2_001.png", nullptr, nullptr};
    data[2765] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_01b_001.png", "gdh_01_2_01b_2_001.png", nullptr, nullptr};
    data[2766] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_02_001.png", "gdh_01_2_02_2_001.png", nullptr, nullptr};
    data[2767] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_02b_001.png", "gdh_01_2_02b_2_001.png", nullptr, nullptr};
    data[2768] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_03_001.png", "gdh_01_2_03_2_001.png", nullptr, nullptr};
    data[2769] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_03b_001.png", "gdh_01_2_03b_2_001.png", nullptr, nullptr};
    data[2770] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_04_001.png", "gdh_01_2_04_2_001.png", nullptr, nullptr};
    data[2773] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_04b_001.png", "gdh_01_2_04b_2_001.png", nullptr, nullptr};
    data[2776] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_05_001.png", "gdh_01_2_05_2_001.png", nullptr, nullptr};
    data[2777] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_05_o_001.png", "", nullptr, nullptr};
    data[2778] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_05_s_001.png", "", nullptr, nullptr};
    data[2779] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_05b_001.png", "gdh_01_2_05b_2_001.png", nullptr, nullptr};
    data[2780] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_05b_o_001.png", "", nullptr, nullptr};
    data[2781] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_05b_s_001.png", "", nullptr, nullptr};
    data[2782] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_06_001.png", "gdh_01_2_06_2_001.png", nullptr, nullptr};
    data[2783] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_06_o_001.png", "", nullptr, nullptr};
    data[2784] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_06_s_001.png", "", nullptr, nullptr};
    data[2785] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_06b_001.png", "gdh_01_2_06b_2_001.png", nullptr, nullptr};
    data[2786] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_06b_o_001.png", "", nullptr, nullptr};
    data[2787] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_06b_s_001.png", "", nullptr, nullptr};
    data[2788] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_07_001.png", "", nullptr, nullptr};
    data[2789] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_07b_001.png", "", nullptr, nullptr};
    data[2790] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_08_001.png", "", nullptr, nullptr};
    data[2791] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_08b_001.png", "", nullptr, nullptr};
    data[2792] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_09_001.png", "", nullptr, nullptr};
    data[2793] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_09b_001.png", "", nullptr, nullptr};
    data[2794] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_10_001.png", "", nullptr, nullptr};
    data[2795] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_10b_001.png", "", nullptr, nullptr};
    data[2796] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_11_001.png", "gdh_01_2_11_2_001.png", nullptr, nullptr};
    data[2797] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_11_o_001.png", "", nullptr, nullptr};
    data[2798] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_11_s_001.png", "", nullptr, nullptr};
    data[2799] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_11b_001.png", "gdh_01_2_11b_2_001.png", nullptr, nullptr};
    data[2800] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_11b_o_001.png", "", nullptr, nullptr};
    data[2801] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_11b_s_001.png", "", nullptr, nullptr};
    data[2802] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_12_001.png", "gdh_01_2_12_2_001.png", nullptr, nullptr};
    data[2803] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_12_o_001.png", "", nullptr, nullptr};
    data[2804] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_12_s_001.png", "", nullptr, nullptr};
    data[2805] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_12b_001.png", "gdh_01_2_12b_2_001.png", nullptr, nullptr};
    data[2806] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_12b_o_001.png", "", nullptr, nullptr};
    data[2807] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_12b_s_001.png", "", nullptr, nullptr};
    data[2808] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2809] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2810] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2811] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2812] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2813] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2814] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2815] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2816] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2817] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2818] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2819] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2820] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2821] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2822] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_1_001.png", "gdh_01_1_color_001.png", nullptr, nullptr};
    data[2823] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2824] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2825] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2826] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2827] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2828] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2829] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2830] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2831] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2832] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2833] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2834] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2835] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2836] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2837] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_01_2_001.png", "gdh_01_2_color_001.png", nullptr, nullptr};
    data[2838] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_1_001.png", "gdh_02_1_2_001.png", nullptr, nullptr};
    data[2839] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_2_001.png", "gdh_02_2_2_001.png", nullptr, nullptr};
    data[2840] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_3_001.png", "gdh_02_3_2_001.png", nullptr, nullptr};
    data[2841] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_4_001.png", "gdh_02_4_2_001.png", nullptr, nullptr};
    data[2842] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_1b_001.png", "gdh_02_1b_2_001.png", nullptr, nullptr};
    data[2843] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_2b_001.png", "gdh_02_2b_2_001.png", nullptr, nullptr};
    data[2844] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_3b_001.png", "gdh_02_3b_2_001.png", nullptr, nullptr};
    data[2845] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_4b_001.png", "gdh_02_4b_2_001.png", nullptr, nullptr};
    data[2846] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_1c_001.png", "gdh_02_1c_2_001.png", nullptr, nullptr};
    data[2847] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_2c_001.png", "gdh_02_2c_2_001.png", nullptr, nullptr};
    data[2848] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_3c_001.png", "gdh_02_3c_2_001.png", nullptr, nullptr};
    data[2849] = {GameObjectType::Decoration, false, false, false, false, false, 2, "gdh_02_4c_001.png", "gdh_02_4c_2_001.png", nullptr, nullptr};
    data[2850] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_5_001.png", "", nullptr, nullptr};
    data[2851] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_5b_001.png", "", nullptr, nullptr};
    data[2852] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_01_001.png", "", nullptr, nullptr};
    data[2853] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_02_001.png", "", nullptr, nullptr};
    data[2854] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_03_001.png", "", nullptr, nullptr};
    data[2855] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_04_001.png", "", nullptr, nullptr};
    data[2856] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_05_001.png", "", nullptr, nullptr};
    data[2857] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_06_001.png", "", nullptr, nullptr};
    data[2858] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_07_001.png", "", nullptr, nullptr};
    data[2859] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_08_001.png", "", nullptr, nullptr};
    data[2860] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_09_001.png", "", nullptr, nullptr};
    data[2861] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_10_001.png", "", nullptr, nullptr};
    data[2862] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_11_001.png", "", nullptr, nullptr};
    data[2863] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_02_o_12_001.png", "", nullptr, nullptr};
    data[2864] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_37_001.png", "", nullptr, nullptr};
    data[2865] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_38_001.png", "", nullptr, nullptr};
    data[2866] = {GameObjectType::Special, false, false, false, false, false, -1, "blockOutline_01_001.png", "", nullptr, nullptr};
    data[2867] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_39_001.png", "", nullptr, nullptr};
    data[2868] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_39b_001.png", "", nullptr, nullptr};
    data[2869] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_40_001.png", "", nullptr, nullptr};
    data[2870] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_40b_001.png", "", nullptr, nullptr};
    data[2871] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_41_001.png", "", nullptr, nullptr};
    data[2872] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_42_001.png", "", nullptr, nullptr};
    data[2873] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_43_001.png", "", nullptr, nullptr};
    data[2874] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_44_001.png", "", nullptr, nullptr};
    data[2875] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_45_001.png", "", nullptr, nullptr};
    data[2876] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_46_001.png", "", nullptr, nullptr};
    data[2877] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_47_001.png", "", nullptr, nullptr};
    data[2878] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_48_001.png", "", nullptr, nullptr};
    data[2879] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_49_001.png", "", nullptr, nullptr};
    data[2880] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_50_001.png", "", nullptr, nullptr};
    data[2881] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_51_001.png", "", nullptr, nullptr};
    data[2882] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_52_001.png", "", nullptr, nullptr};
    data[2883] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_53_001.png", "", nullptr, nullptr};
    data[2884] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_54_001.png", "", nullptr, nullptr};
    data[2885] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_55_001.png", "", nullptr, nullptr};
    data[2886] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_56_001.png", "", nullptr, nullptr};
    data[2887] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_57_001.png", "", nullptr, nullptr};
    data[2888] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_58_001.png", "", nullptr, nullptr};
    data[2889] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_59_001.png", "", nullptr, nullptr};
    data[2890] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_60_001.png", "", nullptr, nullptr};
    data[2891] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_61_001.png", "", nullptr, nullptr};
    data[2892] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_62_001.png", "", nullptr, nullptr};
    data[2893] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_63_001.png", "", nullptr, nullptr};
    data[2894] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gj22_anim_64_001.png", "", nullptr, nullptr};
    data[2895] = {GameObjectType::Decoration, false, false, false, false, false, -1, "smartBlock01_001.png", "", nullptr, nullptr};
    data[2896] = {GameObjectType::Decoration, false, false, false, false, false, -1, "smartBlock02_001.png", "", nullptr, nullptr};
    data[2897] = {GameObjectType::Decoration, false, false, false, false, false, -1, "smartBlock03_001.png", "", nullptr, nullptr};
    data[2899] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eOptionsBtn_001.png", "", nullptr, nullptr};
    data[2900] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eGameRotBtn_001.png", "", nullptr, nullptr};
    data[2901] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eGPOffsetBtn_001.png", "", nullptr, nullptr};
    data[2902] = {GameObjectType::TeleportPortal, true, false, false, false, false, -1, "portal_15_front_001.png", "", nullptr, nullptr};
    data[2903] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eGradientBtn_001.png", "edit_eGradientBtn_color_001.png", nullptr, nullptr};
    data[2904] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eShaderBtn_001.png", "", nullptr, nullptr};
    data[2905] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_ShockWaveBtn_001.png", "", nullptr, nullptr};
    data[2907] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_ShockLineBtn_001.png", "", nullptr, nullptr};
    data[2909] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_GlitchBtn_001.png", "", nullptr, nullptr};
    data[2910] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_ChromaticBtn_001.png", "", nullptr, nullptr};
    data[2911] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_ChromaticGlitchBtn_001.png", "", nullptr, nullptr};
    data[2912] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_PixelateBtn_001.png", "", nullptr, nullptr};
    data[2913] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_LensCircleBtn_001.png", "", nullptr, nullptr};
    data[2914] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_RadialBlurBtn_001.png", "", nullptr, nullptr};
    data[2915] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_MotionBlurBtn_001.png", "", nullptr, nullptr};
    data[2916] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_BulgeBtn_001.png", "", nullptr, nullptr};
    data[2917] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_PinchBtn_001.png", "", nullptr, nullptr};
    data[2919] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_GrayscaleBtn_001.png", "", nullptr, nullptr};
    data[2920] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_SepiaBtn_001.png", "", nullptr, nullptr};
    data[2921] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_InvertColorBtn_001.png", "", nullptr, nullptr};
    data[2922] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_HueBtn_001.png", "", nullptr, nullptr};
    data[2923] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_EditColorBtn_001.png", "", nullptr, nullptr};
    data[2924] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSh_SplitScreenBtn_001.png", "", nullptr, nullptr};
    data[2925] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eCamModeBtn_001.png", "", nullptr, nullptr};
    data[2926] = {GameObjectType::GravityTogglePortal, true, false, false, false, false, -1, "portal_19_front_001.png", "", nullptr, nullptr};
    data[2927] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_07_o_001.png", "", nullptr, nullptr};
    data[2928] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_07_s_001.png", "", nullptr, nullptr};
    data[2929] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_07b_o_001.png", "", nullptr, nullptr};
    data[2930] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_07b_s_001.png", "", nullptr, nullptr};
    data[2931] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_08_o_001.png", "", nullptr, nullptr};
    data[2932] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_08_s_001.png", "", nullptr, nullptr};
    data[2933] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_08b_o_001.png", "", nullptr, nullptr};
    data[2934] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_08b_s_001.png", "", nullptr, nullptr};
    data[2935] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_09_o_001.png", "", nullptr, nullptr};
    data[2936] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_09_s_001.png", "", nullptr, nullptr};
    data[2937] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_09b_o_001.png", "", nullptr, nullptr};
    data[2938] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_09b_s_001.png", "", nullptr, nullptr};
    data[2939] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_10_o_001.png", "", nullptr, nullptr};
    data[2940] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_10_s_001.png", "", nullptr, nullptr};
    data[2941] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_10b_o_001.png", "", nullptr, nullptr};
    data[2942] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_01_2_10b_s_001.png", "", nullptr, nullptr};
    data[2943] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2944] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2945] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2946] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2947] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2948] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2949] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2950] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2951] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_001.png", "", nullptr, nullptr};
    data[2952] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2953] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2954] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2955] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2956] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2957] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2958] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2959] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2960] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_b5_s_001.png", "", nullptr, nullptr};
    data[2961] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c1_001.png", "", nullptr, nullptr};
    data[2962] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c2_001.png", "", nullptr, nullptr};
    data[2963] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c3_001.png", "", nullptr, nullptr};
    data[2964] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c4_001.png", "", nullptr, nullptr};
    data[2965] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c5_001.png", "", nullptr, nullptr};
    data[2966] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c6_001.png", "", nullptr, nullptr};
    data[2967] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c7_001.png", "", nullptr, nullptr};
    data[2968] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c1_s_001.png", "", nullptr, nullptr};
    data[2969] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c2_s_001.png", "", nullptr, nullptr};
    data[2970] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c3_s_001.png", "", nullptr, nullptr};
    data[2971] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c4_s_001.png", "", nullptr, nullptr};
    data[2972] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_c5_s_001.png", "", nullptr, nullptr};
    data[2973] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o1_001.png", "", nullptr, nullptr};
    data[2974] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o2_001.png", "", nullptr, nullptr};
    data[2975] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o3_001.png", "", nullptr, nullptr};
    data[2976] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o4_001.png", "", nullptr, nullptr};
    data[2977] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o5_001.png", "", nullptr, nullptr};
    data[2978] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o6_001.png", "", nullptr, nullptr};
    data[2979] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o7_001.png", "", nullptr, nullptr};
    data[2980] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o8_001.png", "", nullptr, nullptr};
    data[2981] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o9_001.png", "", nullptr, nullptr};
    data[2982] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o10_001.png", "", nullptr, nullptr};
    data[2983] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o1_s_001.png", "", nullptr, nullptr};
    data[2984] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o2_s_001.png", "", nullptr, nullptr};
    data[2985] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o3_s_001.png", "", nullptr, nullptr};
    data[2986] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_03_1_o4_s_001.png", "", nullptr, nullptr};
    data[2987] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_01_001.png", "", nullptr, nullptr};
    data[2988] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_02_001.png", "", nullptr, nullptr};
    data[2989] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_03_001.png", "", nullptr, nullptr};
    data[2990] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_04_001.png", "", nullptr, nullptr};
    data[2991] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_05_001.png", "", nullptr, nullptr};
    data[2992] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_06_001.png", "", nullptr, nullptr};
    data[2993] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_07_001.png", "", nullptr, nullptr};
    data[2994] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_08_001.png", "", nullptr, nullptr};
    data[2995] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_09_001.png", "", nullptr, nullptr};
    data[2996] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_10_001.png", "", nullptr, nullptr};
    data[2997] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_11_001.png", "", nullptr, nullptr};
    data[2998] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_g_01_12_001.png", "", nullptr, nullptr};
    data[2999] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSetupMGBtn_001.png", "", nullptr, nullptr};
    data[3000] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_animWave_01b_001.png", "", nullptr, nullptr};
    data[3001] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_animWave_02b_001.png", "", nullptr, nullptr};
    data[3002] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_animWave_03b_001.png", "", nullptr, nullptr};
    data[3004] = {GameObjectType::SpiderOrb, false, false, false, false, false, -1, "spiderRing_001.png", "", nullptr, nullptr};
    data[3005] = {GameObjectType::SpiderPad, false, false, false, false, false, -1, "spiderBump_001.png", "", nullptr, nullptr};
    data[3006] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eAreaMoveBtn_001.png", "", nullptr, nullptr};
    data[3007] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eAreaRotateBtn_001.png", "", nullptr, nullptr};
    data[3008] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eAreaScaleBtn_001.png", "", nullptr, nullptr};
    data[3009] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eAreaFadeBtn_001.png", "", nullptr, nullptr};
    data[3010] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eAreaTintBtn_001.png", "", nullptr, nullptr};
    data[3011] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eEAreaMoveBtn_001.png", "", nullptr, nullptr};
    data[3012] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eEAreaRotateBtn_001.png", "", nullptr, nullptr};
    data[3013] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eEAreaScaleBtn_001.png", "", nullptr, nullptr};
    data[3014] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eEAreaFadeBtn_001.png", "", nullptr, nullptr};
    data[3015] = {GameObjectType::EnterEffectObject, false, false, false, false, false, -1, "edit_eEAreaTintBtn_001.png", "", nullptr, nullptr};
    data[3016] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eAdvFollowBtn_001.png", "", nullptr, nullptr};
    data[3017] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEnterMoveBtn_001.png", "", nullptr, nullptr};
    data[3018] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEnterRotateBtn_001.png", "", nullptr, nullptr};
    data[3019] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEnterScaleBtn_001.png", "", nullptr, nullptr};
    data[3020] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEnterFadeBtn_001.png", "", nullptr, nullptr};
    data[3021] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEnterTintBtn_001.png", "", nullptr, nullptr};
    data[3022] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTeleportBtn_001.png", "", nullptr, nullptr};
    data[3023] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEnterStopBtn_001.png", "", nullptr, nullptr};
    data[3024] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eAreaStopBtn_001.png", "", nullptr, nullptr};
    data[3027] = {GameObjectType::TeleportOrb, false, false, false, false, false, -1, "teleportRing_001.png", "teleportRing_color_001.png", nullptr, nullptr};
    data[3029] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eChangeBG_001.png", "", nullptr, nullptr};
    data[3030] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eChangeG_001.png", "", nullptr, nullptr};
    data[3031] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eChangeMG_001.png", "", nullptr, nullptr};
    data[3032] = {GameObjectType::Decoration, false, false, false, false, false, -1, "keyframeIcon_001.png", "", nullptr, nullptr};
    data[3033] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eKeyframeBtn_001.png", "", nullptr, nullptr};
    data[3034] = {GameObjectType::Hazard, false, false, false, false, false, -1, "gdh_spike_01_001.png", "gdh_spike_01_color_001.png", nullptr, nullptr};
    data[3035] = {GameObjectType::Hazard, false, false, false, false, false, -1, "gdh_spike_02_001.png", "gdh_spike_02_color_001.png", nullptr, nullptr};
    data[3036] = {GameObjectType::Hazard, false, false, false, false, false, -1, "gdh_spike_03_001.png", "gdh_spike_03_color_001.png", nullptr, nullptr};
    data[3037] = {GameObjectType::Hazard, false, false, false, false, false, -1, "gdh_spike_04_001.png", "gdh_spike_04_color_001.png", nullptr, nullptr};
    data[3038] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_01_color2_001.png", "", nullptr, nullptr};
    data[3039] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_02_color2_001.png", "", nullptr, nullptr};
    data[3040] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_03_color2_001.png", "", nullptr, nullptr};
    data[3041] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_04_color2_001.png", "", nullptr, nullptr};
    data[3042] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_01_g_001.png", "", nullptr, nullptr};
    data[3043] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_02_g_001.png", "", nullptr, nullptr};
    data[3044] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_03_g_001.png", "", nullptr, nullptr};
    data[3045] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_04_g_001.png", "", nullptr, nullptr};
    data[3046] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_01_g2_001.png", "", nullptr, nullptr};
    data[3047] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_02_g2_001.png", "", nullptr, nullptr};
    data[3048] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_03_g2_001.png", "", nullptr, nullptr};
    data[3049] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_spike_04_g2_001.png", "", nullptr, nullptr};
    data[3050] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_chain_01_001.png", "gdh_chain_01_color_001.png", nullptr, nullptr};
    data[3051] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_chain_01_color2_001.png", "", nullptr, nullptr};
    data[3052] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_chain_02_001.png", "gdh_chain_02_color_001.png", nullptr, nullptr};
    data[3053] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_chain_02_color2_001.png", "", nullptr, nullptr};
    data[3054] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_01_001.png", "gdh_platform1_01_color_001.png", nullptr, nullptr};
    data[3055] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_02_001.png", "gdh_platform1_02_color_001.png", nullptr, nullptr};
    data[3056] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_03_001.png", "gdh_platform1_03_color_001.png", nullptr, nullptr};
    data[3057] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_04_001.png", "gdh_platform1_04_color_001.png", nullptr, nullptr};
    data[3058] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_05_001.png", "gdh_platform1_05_color_001.png", nullptr, nullptr};
    data[3059] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_06_001.png", "gdh_platform1_06_color_001.png", nullptr, nullptr};
    data[3060] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_07_001.png", "gdh_platform1_07_color_001.png", nullptr, nullptr};
    data[3061] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_08_001.png", "gdh_platform1_08_color_001.png", nullptr, nullptr};
    data[3062] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_09_001.png", "gdh_platform1_09_color_001.png", nullptr, nullptr};
    data[3063] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_10_001.png", "gdh_platform1_10_color_001.png", nullptr, nullptr};
    data[3064] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_11_001.png", "gdh_platform1_11_color_001.png", nullptr, nullptr};
    data[3065] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_12_001.png", "gdh_platform1_12_color_001.png", nullptr, nullptr};
    data[3066] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_13_001.png", "gdh_platform1_13_color_001.png", nullptr, nullptr};
    data[3067] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_01_color2_001.png", "", nullptr, nullptr};
    data[3068] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_02_color2_001.png", "", nullptr, nullptr};
    data[3069] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_03_color2_001.png", "", nullptr, nullptr};
    data[3070] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_04_color2_001.png", "", nullptr, nullptr};
    data[3071] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_05_color2_001.png", "", nullptr, nullptr};
    data[3072] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_06_color2_001.png", "", nullptr, nullptr};
    data[3073] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_07_color2_001.png", "", nullptr, nullptr};
    data[3074] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_08_color2_001.png", "", nullptr, nullptr};
    data[3075] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_09_color2_001.png", "", nullptr, nullptr};
    data[3076] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_10_color2_001.png", "", nullptr, nullptr};
    data[3077] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_11_color2_001.png", "", nullptr, nullptr};
    data[3078] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_12_color2_001.png", "", nullptr, nullptr};
    data[3079] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_13_color2_001.png", "", nullptr, nullptr};
    data[3080] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platformArt_01_001.png", "gdh_platformArt_01_color_001.png", nullptr, nullptr};
    data[3081] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platformArt_02_001.png", "gdh_platformArt_02_color_001.png", nullptr, nullptr};
    data[3082] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platformArt_03_001.png", "gdh_platformArt_03_color_001.png", nullptr, nullptr};
    data[3083] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platformArt_04_001.png", "gdh_platformArt_04_color_001.png", nullptr, nullptr};
    data[3084] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platformArt_05_001.png", "gdh_platformArt_05_color_001.png", nullptr, nullptr};
    data[3085] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platformArt_06_001.png", "gdh_platformArt_06_color_001.png", nullptr, nullptr};
    data[3086] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_crystal_01_001.png", "gdh_crystal_01_color_001.png", nullptr, nullptr};
    data[3087] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_crystal_01_color2_001.png", "", nullptr, nullptr};
    data[3088] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_crystal_02_001.png", "gdh_crystal_02_color_001.png", nullptr, nullptr};
    data[3089] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_crystal_02_color2_001.png", "", nullptr, nullptr};
    data[3090] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_14_001.png", "gdh_platform1_14_color_001.png", nullptr, nullptr};
    data[3091] = {GameObjectType::Decoration, false, false, false, false, false, -1, "gdh_platform1_14_color2_001.png", "", nullptr, nullptr};
    data[3092] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_base_001.png", "", nullptr, nullptr};
    data[3093] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_base_001.png", "", nullptr, nullptr};
    data[3094] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_base_001.png", "", nullptr, nullptr};
    data[3095] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_base_001.png", "", nullptr, nullptr};
    data[3096] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_base_001.png", "", nullptr, nullptr};
    data[3097] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_base_001.png", "", nullptr, nullptr};
    data[3101] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_601_001.png", "pixelart_601_color_001.png", nullptr, nullptr};
    data[3102] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_602_001.png", "", nullptr, nullptr};
    data[3103] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_603_001.png", "pixelart_603_color_001.png", nullptr, nullptr};
    data[3104] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_604_001.png", "", nullptr, nullptr};
    data[3105] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_605_001.png", "pixelart_605_color_001.png", nullptr, nullptr};
    data[3106] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_606_001.png", "", nullptr, nullptr};
    data[3107] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_607_001.png", "pixelart_607_color_001.png", nullptr, nullptr};
    data[3108] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_608_001.png", "", nullptr, nullptr};
    data[3109] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_609_001.png", "pixelart_609_color_001.png", nullptr, nullptr};
    data[3110] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_610_001.png", "", nullptr, nullptr};
    data[3111] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_611_001.png", "", nullptr, nullptr};
    data[3112] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_612_001.png", "pixelart_612_color_001.png", nullptr, nullptr};
    data[3113] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_613_001.png", "", nullptr, nullptr};
    data[3114] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_614_001.png", "pixelart_614_color_001.png", nullptr, nullptr};
    data[3115] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_615_001.png", "", nullptr, nullptr};
    data[3116] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_616_001.png", "", nullptr, nullptr};
    data[3117] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_617_001.png", "", nullptr, nullptr};
    data[3118] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_618_001.png", "pixelart_618_color_001.png", nullptr, nullptr};
    data[3119] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_619_001.png", "pixelart_619_color_001.png", nullptr, nullptr};
    data[3120] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_620_001.png", "pixelart_620_color_001.png", nullptr, nullptr};
    data[3121] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_621_001.png", "pixelart_621_color_001.png", nullptr, nullptr};
    data[3122] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_622_001.png", "pixelart_622_color_001.png", nullptr, nullptr};
    data[3123] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_623_001.png", "pixelart_623_color_001.png", nullptr, nullptr};
    data[3124] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_624_001.png", "pixelart_624_color_001.png", nullptr, nullptr};
    data[3125] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_625_001.png", "pixelart_625_color_001.png", nullptr, nullptr};
    data[3126] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_626_001.png", "pixelart_626_color_001.png", nullptr, nullptr};
    data[3127] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_627_001.png", "pixelart_627_color_001.png", nullptr, nullptr};
    data[3128] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_628_001.png", "pixelart_628_color_001.png", nullptr, nullptr};
    data[3129] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_629_001.png", "pixelart_629_color_001.png", nullptr, nullptr};
    data[3130] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_630_001.png", "", nullptr, nullptr};
    data[3131] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_631_001.png", "", nullptr, nullptr};
    data[3132] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_632_001.png", "pixelart_632_color_001.png", nullptr, nullptr};
    data[3133] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_633_001.png", "pixelart_633_color_001.png", nullptr, nullptr};
    data[3134] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_634_001.png", "pixelart_634_color_001.png", nullptr, nullptr};
    data[3135] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_635_001.png", "pixelart_635_color_001.png", nullptr, nullptr};
    data[3136] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_636_001.png", "pixelart_636_color_001.png", nullptr, nullptr};
    data[3137] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_637_001.png", "pixelart_637_color_001.png", nullptr, nullptr};
    data[3138] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_638_001.png", "pixelart_638_color_001.png", nullptr, nullptr};
    data[3139] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_639_001.png", "pixelart_639_color_001.png", nullptr, nullptr};
    data[3140] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_640_001.png", "pixelart_640_color_001.png", nullptr, nullptr};
    data[3141] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_641_001.png", "pixelart_641_color_001.png", nullptr, nullptr};
    data[3142] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_642_001.png", "", nullptr, nullptr};
    data[3143] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_643_001.png", "pixelart_643_color_001.png", nullptr, nullptr};
    data[3144] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_644_001.png", "pixelart_644_color_001.png", nullptr, nullptr};
    data[3145] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_645_001.png", "pixelart_645_color_001.png", nullptr, nullptr};
    data[3146] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_646_001.png", "pixelart_646_color_001.png", nullptr, nullptr};
    data[3147] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_647_001.png", "pixelart_647_color_001.png", nullptr, nullptr};
    data[3148] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_648_001.png", "pixelart_648_color_001.png", nullptr, nullptr};
    data[3149] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_649_001.png", "pixelart_649_color_001.png", nullptr, nullptr};
    data[3150] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_650_001.png", "pixelart_650_color_001.png", nullptr, nullptr};
    data[3151] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_651_001.png", "pixelart_651_color_001.png", nullptr, nullptr};
    data[3152] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_652_001.png", "pixelart_652_color_001.png", nullptr, nullptr};
    data[3153] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_653_001.png", "", nullptr, nullptr};
    data[3154] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_654_001.png", "", nullptr, nullptr};
    data[3155] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_655_001.png", "", nullptr, nullptr};
    data[3156] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_656_001.png", "", nullptr, nullptr};
    data[3157] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_657_001.png", "", nullptr, nullptr};
    data[3158] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_658_001.png", "", nullptr, nullptr};
    data[3159] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_659_001.png", "", nullptr, nullptr};
    data[3160] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_660_001.png", "", nullptr, nullptr};
    data[3161] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_661_001.png", "", nullptr, nullptr};
    data[3162] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_662_001.png", "pixelart_662_color_001.png", nullptr, nullptr};
    data[3163] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_663_001.png", "pixelart_663_color_001.png", nullptr, nullptr};
    data[3164] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_664_001.png", "pixelart_664_color_001.png", nullptr, nullptr};
    data[3165] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_665_001.png", "pixelart_665_color_001.png", nullptr, nullptr};
    data[3166] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_666_001.png", "pixelart_666_color_001.png", nullptr, nullptr};
    data[3167] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_667_001.png", "", nullptr, nullptr};
    data[3168] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_668_001.png", "", nullptr, nullptr};
    data[3169] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_669_001.png", "pixelart_669_color_001.png", nullptr, nullptr};
    data[3170] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_670_001.png", "pixelart_670_color_001.png", nullptr, nullptr};
    data[3171] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_671_001.png", "pixelart_671_color_001.png", nullptr, nullptr};
    data[3172] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_672_001.png", "pixelart_672_color_001.png", nullptr, nullptr};
    data[3173] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_673_001.png", "pixelart_673_color_001.png", nullptr, nullptr};
    data[3174] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_674_001.png", "pixelart_674_color_001.png", nullptr, nullptr};
    data[3175] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_675_001.png", "pixelart_675_color_001.png", nullptr, nullptr};
    data[3176] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_676_001.png", "pixelart_676_color_001.png", nullptr, nullptr};
    data[3177] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_677_001.png", "pixelart_677_color_001.png", nullptr, nullptr};
    data[3178] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_678_001.png", "pixelart_678_color_001.png", nullptr, nullptr};
    data[3179] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_679_001.png", "", nullptr, nullptr};
    data[3180] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_680_001.png", "", nullptr, nullptr};
    data[3181] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_681_001.png", "pixelart_681_color_001.png", nullptr, nullptr};
    data[3182] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_682_001.png", "pixelart_682_color_001.png", nullptr, nullptr};
    data[3183] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_683_001.png", "pixelart_683_color_001.png", nullptr, nullptr};
    data[3184] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_684_001.png", "pixelart_684_color_001.png", nullptr, nullptr};
    data[3185] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_685_001.png", "pixelart_685_color_001.png", nullptr, nullptr};
    data[3186] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_686_001.png", "pixelart_686_color_001.png", nullptr, nullptr};
    data[3187] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_687_001.png", "pixelart_687_color_001.png", nullptr, nullptr};
    data[3188] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_688_001.png", "pixelart_688_color_001.png", nullptr, nullptr};
    data[3189] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_689_001.png", "pixelart_689_color_001.png", nullptr, nullptr};
    data[3190] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_690_001.png", "pixelart_690_color_001.png", nullptr, nullptr};
    data[3191] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_691_001.png", "pixelart_691_color_001.png", nullptr, nullptr};
    data[3192] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_692_001.png", "pixelart_692_color_001.png", nullptr, nullptr};
    data[3193] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_693_001.png", "pixelart_693_color_001.png", nullptr, nullptr};
    data[3194] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_694_001.png", "pixelart_694_color_001.png", nullptr, nullptr};
    data[3195] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_695_001.png", "pixelart_695_color_001.png", nullptr, nullptr};
    data[3196] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_696_001.png", "pixelart_696_color_001.png", nullptr, nullptr};
    data[3197] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_697_001.png", "pixelart_697_color_001.png", nullptr, nullptr};
    data[3198] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_698_001.png", "pixelart_698_color_001.png", nullptr, nullptr};
    data[3199] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_699_001.png", "pixelart_699_color_001.png", nullptr, nullptr};
    data[3200] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_700_001.png", "pixelart_700_color_001.png", nullptr, nullptr};
    data[3201] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_701_001.png", "pixelart_701_color_001.png", nullptr, nullptr};
    data[3202] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_702_001.png", "pixelart_702_color_001.png", nullptr, nullptr};
    data[3203] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_703_001.png", "pixelart_703_color_001.png", nullptr, nullptr};
    data[3204] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_704_001.png", "pixelart_704_color_001.png", nullptr, nullptr};
    data[3205] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_705_001.png", "pixelart_705_color_001.png", nullptr, nullptr};
    data[3206] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_706_001.png", "pixelart_706_color_001.png", nullptr, nullptr};
    data[3207] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_707_001.png", "pixelart_707_color_001.png", nullptr, nullptr};
    data[3208] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_708_001.png", "pixelart_708_color_001.png", nullptr, nullptr};
    data[3209] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_709_001.png", "pixelart_709_color_001.png", nullptr, nullptr};
    data[3210] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_710_001.png", "pixelart_710_color_001.png", nullptr, nullptr};
    data[3211] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_711_001.png", "pixelart_711_color_001.png", nullptr, nullptr};
    data[3212] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_712_001.png", "pixelart_712_color_001.png", nullptr, nullptr};
    data[3213] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_713_001.png", "pixelart_713_color_001.png", nullptr, nullptr};
    data[3214] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_714_001.png", "pixelart_714_color_001.png", nullptr, nullptr};
    data[3215] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_715_001.png", "pixelart_715_color_001.png", nullptr, nullptr};
    data[3216] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_716_001.png", "pixelart_716_color_001.png", nullptr, nullptr};
    data[3217] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_717_001.png", "pixelart_717_color_001.png", nullptr, nullptr};
    data[3218] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_718_001.png", "pixelart_718_color_001.png", nullptr, nullptr};
    data[3219] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_719_001.png", "pixelart_719_color_001.png", nullptr, nullptr};
    data[3220] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_720_001.png", "pixelart_720_color_001.png", nullptr, nullptr};
    data[3221] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_721_001.png", "pixelart_721_color_001.png", nullptr, nullptr};
    data[3222] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_722_001.png", "pixelart_722_color_001.png", nullptr, nullptr};
    data[3223] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_723_001.png", "pixelart_723_color_001.png", nullptr, nullptr};
    data[3224] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_724_001.png", "pixelart_724_color_001.png", nullptr, nullptr};
    data[3225] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_725_001.png", "pixelart_725_color_001.png", nullptr, nullptr};
    data[3226] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_726_001.png", "pixelart_726_color_001.png", nullptr, nullptr};
    data[3227] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_727_001.png", "pixelart_727_color_001.png", nullptr, nullptr};
    data[3228] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_728_001.png", "pixelart_728_color_001.png", nullptr, nullptr};
    data[3229] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_729_001.png", "pixelart_729_color_001.png", nullptr, nullptr};
    data[3230] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_730_001.png", "pixelart_730_color_001.png", nullptr, nullptr};
    data[3231] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_731_001.png", "pixelart_731_color_001.png", nullptr, nullptr};
    data[3232] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_732_001.png", "pixelart_732_color_001.png", nullptr, nullptr};
    data[3233] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_733_001.png", "pixelart_733_color_001.png", nullptr, nullptr};
    data[3234] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_734_001.png", "pixelart_734_color_001.png", nullptr, nullptr};
    data[3235] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_735_001.png", "pixelart_735_color_001.png", nullptr, nullptr};
    data[3236] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_736_001.png", "pixelart_736_color_001.png", nullptr, nullptr};
    data[3237] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_737_001.png", "pixelart_737_color_001.png", nullptr, nullptr};
    data[3238] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_738_001.png", "pixelart_738_color_001.png", nullptr, nullptr};
    data[3239] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_739_001.png", "pixelart_739_color_001.png", nullptr, nullptr};
    data[3240] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_740_001.png", "pixelart_740_color_001.png", nullptr, nullptr};
    data[3241] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_741_001.png", "pixelart_741_color_001.png", nullptr, nullptr};
    data[3242] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_742_001.png", "pixelart_742_color_001.png", nullptr, nullptr};
    data[3243] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_743_001.png", "pixelart_743_color_001.png", nullptr, nullptr};
    data[3244] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_744_001.png", "pixelart_744_color_001.png", nullptr, nullptr};
    data[3245] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_745_001.png", "pixelart_745_color_001.png", nullptr, nullptr};
    data[3246] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_746_001.png", "pixelart_746_color_001.png", nullptr, nullptr};
    data[3247] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_747_001.png", "pixelart_747_color_001.png", nullptr, nullptr};
    data[3248] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_748_001.png", "pixelart_748_color_001.png", nullptr, nullptr};
    data[3249] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_749_001.png", "pixelart_749_color_001.png", nullptr, nullptr};
    data[3250] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_750_001.png", "pixelart_750_color_001.png", nullptr, nullptr};
    data[3251] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_751_001.png", "pixelart_751_color_001.png", nullptr, nullptr};
    data[3252] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_752_001.png", "pixelart_752_color_001.png", nullptr, nullptr};
    data[3253] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_753_001.png", "pixelart_753_color_001.png", nullptr, nullptr};
    data[3254] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_754_001.png", "pixelart_754_color_001.png", nullptr, nullptr};
    data[3255] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_755_001.png", "pixelart_755_color_001.png", nullptr, nullptr};
    data[3256] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_756_001.png", "pixelart_756_color_001.png", nullptr, nullptr};
    data[3257] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_757_001.png", "pixelart_757_color_001.png", nullptr, nullptr};
    data[3258] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_758_001.png", "pixelart_758_color_001.png", nullptr, nullptr};
    data[3259] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_759_001.png", "pixelart_759_color_001.png", nullptr, nullptr};
    data[3260] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_760_001.png", "pixelart_760_color_001.png", nullptr, nullptr};
    data[3261] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_761_001.png", "pixelart_761_color_001.png", nullptr, nullptr};
    data[3262] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_762_001.png", "pixelart_762_color_001.png", nullptr, nullptr};
    data[3263] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_763_001.png", "pixelart_763_color_001.png", nullptr, nullptr};
    data[3264] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_764_001.png", "pixelart_764_color_001.png", nullptr, nullptr};
    data[3265] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_765_001.png", "pixelart_765_color_001.png", nullptr, nullptr};
    data[3266] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_766_001.png", "pixelart_766_color_001.png", nullptr, nullptr};
    data[3267] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_767_001.png", "pixelart_767_color_001.png", nullptr, nullptr};
    data[3268] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_768_001.png", "pixelart_768_color_001.png", nullptr, nullptr};
    data[3269] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_769_001.png", "pixelart_769_color_001.png", nullptr, nullptr};
    data[3270] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_770_001.png", "pixelart_770_color_001.png", nullptr, nullptr};
    data[3271] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_771_001.png", "pixelart_771_color_001.png", nullptr, nullptr};
    data[3272] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_772_001.png", "pixelart_772_color_001.png", nullptr, nullptr};
    data[3273] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_773_001.png", "pixelart_773_color_001.png", nullptr, nullptr};
    data[3274] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_774_001.png", "pixelart_774_color_001.png", nullptr, nullptr};
    data[3275] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_775_001.png", "pixelart_775_color_001.png", nullptr, nullptr};
    data[3276] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_776_001.png", "pixelart_776_color_001.png", nullptr, nullptr};
    data[3277] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_777_001.png", "pixelart_777_color_001.png", nullptr, nullptr};
    data[3278] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_778_001.png", "pixelart_778_color_001.png", nullptr, nullptr};
    data[3279] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_779_001.png", "pixelart_779_color_001.png", nullptr, nullptr};
    data[3280] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_780_001.png", "pixelart_780_color_001.png", nullptr, nullptr};
    data[3281] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_781_001.png", "pixelart_781_color_001.png", nullptr, nullptr};
    data[3282] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_782_001.png", "pixelart_782_color_001.png", nullptr, nullptr};
    data[3283] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_783_001.png", "pixelart_783_color_001.png", nullptr, nullptr};
    data[3284] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_784_001.png", "pixelart_784_color_001.png", nullptr, nullptr};
    data[3285] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_785_001.png", "pixelart_785_color_001.png", nullptr, nullptr};
    data[3286] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_786_001.png", "pixelart_786_color_001.png", nullptr, nullptr};
    data[3287] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_787_001.png", "pixelart_787_color_001.png", nullptr, nullptr};
    data[3288] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_788_001.png", "pixelart_788_color_001.png", nullptr, nullptr};
    data[3289] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_789_001.png", "pixelart_789_color_001.png", nullptr, nullptr};
    data[3290] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_790_001.png", "pixelart_790_color_001.png", nullptr, nullptr};
    data[3291] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_791_001.png", "pixelart_791_color_001.png", nullptr, nullptr};
    data[3292] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_792_001.png", "pixelart_792_color_001.png", nullptr, nullptr};
    data[3293] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_793_001.png", "pixelart_793_color_001.png", nullptr, nullptr};
    data[3294] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_794_001.png", "pixelart_794_color_001.png", nullptr, nullptr};
    data[3295] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_795_001.png", "pixelart_795_color_001.png", nullptr, nullptr};
    data[3296] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_796_001.png", "pixelart_796_color_001.png", nullptr, nullptr};
    data[3297] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_797_001.png", "pixelart_797_color_001.png", nullptr, nullptr};
    data[3298] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_798_001.png", "pixelart_798_color_001.png", nullptr, nullptr};
    data[3299] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_799_001.png", "pixelart_799_color_001.png", nullptr, nullptr};
    data[3300] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_800_001.png", "pixelart_800_color_001.png", nullptr, nullptr};
    data[3301] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_801_001.png", "pixelart_801_color_001.png", nullptr, nullptr};
    data[3302] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_802_001.png", "pixelart_802_color_001.png", nullptr, nullptr};
    data[3303] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_803_001.png", "pixelart_803_color_001.png", nullptr, nullptr};
    data[3304] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_804_001.png", "pixelart_804_color_001.png", nullptr, nullptr};
    data[3305] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_805_001.png", "pixelart_805_color_001.png", nullptr, nullptr};
    data[3306] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_806_001.png", "pixelart_806_color_001.png", nullptr, nullptr};
    data[3307] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_807_001.png", "pixelart_807_color_001.png", nullptr, nullptr};
    data[3308] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_808_001.png", "pixelart_808_color_001.png", nullptr, nullptr};
    data[3309] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_809_001.png", "pixelart_809_color_001.png", nullptr, nullptr};
    data[3310] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_810_001.png", "pixelart_810_color_001.png", nullptr, nullptr};
    data[3311] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_811_001.png", "pixelart_811_color_001.png", nullptr, nullptr};
    data[3312] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_812_001.png", "pixelart_812_color_001.png", nullptr, nullptr};
    data[3313] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_813_001.png", "pixelart_813_color_001.png", nullptr, nullptr};
    data[3314] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_814_001.png", "pixelart_814_color_001.png", nullptr, nullptr};
    data[3315] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_815_001.png", "pixelart_815_color_001.png", nullptr, nullptr};
    data[3316] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_816_001.png", "pixelart_816_color_001.png", nullptr, nullptr};
    data[3317] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_817_001.png", "pixelart_817_color_001.png", nullptr, nullptr};
    data[3318] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_818_001.png", "pixelart_818_color_001.png", nullptr, nullptr};
    data[3319] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_819_001.png", "pixelart_819_color_001.png", nullptr, nullptr};
    data[3320] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_820_001.png", "pixelart_820_color_001.png", nullptr, nullptr};
    data[3321] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_821_001.png", "pixelart_821_color_001.png", nullptr, nullptr};
    data[3322] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_822_001.png", "pixelart_822_color_001.png", nullptr, nullptr};
    data[3323] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_823_001.png", "pixelart_823_color_001.png", nullptr, nullptr};
    data[3324] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_824_001.png", "pixelart_824_color_001.png", nullptr, nullptr};
    data[3325] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_825_001.png", "pixelart_825_color_001.png", nullptr, nullptr};
    data[3326] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_826_001.png", "pixelart_826_color_001.png", nullptr, nullptr};
    data[3327] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_827_001.png", "pixelart_827_color_001.png", nullptr, nullptr};
    data[3328] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_828_001.png", "pixelart_828_color_001.png", nullptr, nullptr};
    data[3329] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_829_001.png", "pixelart_829_color_001.png", nullptr, nullptr};
    data[3330] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_830_001.png", "pixelart_830_color_001.png", nullptr, nullptr};
    data[3331] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_831_001.png", "pixelart_831_color_001.png", nullptr, nullptr};
    data[3332] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_832_001.png", "pixelart_832_color_001.png", nullptr, nullptr};
    data[3333] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_833_001.png", "pixelart_833_color_001.png", nullptr, nullptr};
    data[3334] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_834_001.png", "pixelart_834_color_001.png", nullptr, nullptr};
    data[3335] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_835_001.png", "", nullptr, nullptr};
    data[3336] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_836_001.png", "pixelart_836_color_001.png", nullptr, nullptr};
    data[3337] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_837_001.png", "pixelart_837_color_001.png", nullptr, nullptr};
    data[3338] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_838_001.png", "pixelart_838_color_001.png", nullptr, nullptr};
    data[3339] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_839_001.png", "pixelart_839_color_001.png", nullptr, nullptr};
    data[3340] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_840_001.png", "pixelart_840_color_001.png", nullptr, nullptr};
    data[3341] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_841_001.png", "pixelart_841_color_001.png", nullptr, nullptr};
    data[3342] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_842_001.png", "pixelart_842_color_001.png", nullptr, nullptr};
    data[3343] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_843_001.png", "pixelart_843_color_001.png", nullptr, nullptr};
    data[3344] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_844_001.png", "pixelart_844_color_001.png", nullptr, nullptr};
    data[3345] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_845_001.png", "pixelart_845_color_001.png", nullptr, nullptr};
    data[3346] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_846_001.png", "pixelart_846_color_001.png", nullptr, nullptr};
    data[3347] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_847_001.png", "pixelart_847_color_001.png", nullptr, nullptr};
    data[3348] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_848_001.png", "pixelart_848_color_001.png", nullptr, nullptr};
    data[3349] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_849_001.png", "pixelart_849_color_001.png", nullptr, nullptr};
    data[3350] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_850_001.png", "pixelart_850_color_001.png", nullptr, nullptr};
    data[3351] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_851_001.png", "pixelart_851_color_001.png", nullptr, nullptr};
    data[3352] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_852_001.png", "", nullptr, nullptr};
    data[3353] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_853_001.png", "", nullptr, nullptr};
    data[3354] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_854_001.png", "", nullptr, nullptr};
    data[3355] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_855_001.png", "", nullptr, nullptr};
    data[3356] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_856_001.png", "", nullptr, nullptr};
    data[3357] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_857_001.png", "", nullptr, nullptr};
    data[3358] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_858_001.png", "pixelart_858_color_001.png", nullptr, nullptr};
    data[3359] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_859_001.png", "", nullptr, nullptr};
    data[3360] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_860_001.png", "pixelart_860_color_001.png", nullptr, nullptr};
    data[3361] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_861_001.png", "pixelart_861_color_001.png", nullptr, nullptr};
    data[3362] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_862_001.png", "pixelart_862_color_001.png", nullptr, nullptr};
    data[3363] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_863_001.png", "pixelart_863_color_001.png", nullptr, nullptr};
    data[3364] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_864_001.png", "pixelart_864_color_001.png", nullptr, nullptr};
    data[3365] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_865_001.png", "pixelart_865_color_001.png", nullptr, nullptr};
    data[3366] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_866_001.png", "pixelart_866_color_001.png", nullptr, nullptr};
    data[3367] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_867_001.png", "pixelart_867_color_001.png", nullptr, nullptr};
    data[3368] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_868_001.png", "pixelart_868_color_001.png", nullptr, nullptr};
    data[3369] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_869_001.png", "pixelart_869_color_001.png", nullptr, nullptr};
    data[3370] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_870_001.png", "pixelart_870_color_001.png", nullptr, nullptr};
    data[3371] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_871_001.png", "pixelart_871_color_001.png", nullptr, nullptr};
    data[3372] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_872_001.png", "pixelart_872_color_001.png", nullptr, nullptr};
    data[3373] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_873_001.png", "pixelart_873_color_001.png", nullptr, nullptr};
    data[3374] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_874_001.png", "pixelart_874_color_001.png", nullptr, nullptr};
    data[3375] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_875_001.png", "pixelart_875_color_001.png", nullptr, nullptr};
    data[3376] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_876_001.png", "pixelart_876_color_001.png", nullptr, nullptr};
    data[3377] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_877_001.png", "pixelart_877_color_001.png", nullptr, nullptr};
    data[3378] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_878_001.png", "pixelart_878_color_001.png", nullptr, nullptr};
    data[3379] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_879_001.png", "pixelart_879_color_001.png", nullptr, nullptr};
    data[3380] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_880_001.png", "pixelart_880_color_001.png", nullptr, nullptr};
    data[3381] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_881_001.png", "pixelart_881_color_001.png", nullptr, nullptr};
    data[3382] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_882_001.png", "pixelart_882_color_001.png", nullptr, nullptr};
    data[3383] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_883_001.png", "pixelart_883_color_001.png", nullptr, nullptr};
    data[3384] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_884_001.png", "pixelart_884_color_001.png", nullptr, nullptr};
    data[3385] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_885_001.png", "pixelart_885_color_001.png", nullptr, nullptr};
    data[3386] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_886_001.png", "pixelart_886_color_001.png", nullptr, nullptr};
    data[3387] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_887_001.png", "pixelart_887_color_001.png", nullptr, nullptr};
    data[3388] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_888_001.png", "pixelart_888_color_001.png", nullptr, nullptr};
    data[3389] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_889_001.png", "pixelart_889_color_001.png", nullptr, nullptr};
    data[3390] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_890_001.png", "pixelart_890_color_001.png", nullptr, nullptr};
    data[3391] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_891_001.png", "pixelart_891_color_001.png", nullptr, nullptr};
    data[3392] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_892_001.png", "pixelart_892_color_001.png", nullptr, nullptr};
    data[3393] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_893_001.png", "pixelart_893_color_001.png", nullptr, nullptr};
    data[3394] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_894_001.png", "pixelart_894_color_001.png", nullptr, nullptr};
    data[3395] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_895_001.png", "pixelart_895_color_001.png", nullptr, nullptr};
    data[3396] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_896_001.png", "pixelart_896_color_001.png", nullptr, nullptr};
    data[3397] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_897_001.png", "pixelart_897_color_001.png", nullptr, nullptr};
    data[3398] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_898_001.png", "", nullptr, nullptr};
    data[3399] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_899_001.png", "", nullptr, nullptr};
    data[3400] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_900_001.png", "", nullptr, nullptr};
    data[3401] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_901_001.png", "", nullptr, nullptr};
    data[3402] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_902_001.png", "pixelart_902_color_001.png", nullptr, nullptr};
    data[3403] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_903_001.png", "pixelart_903_color_001.png", nullptr, nullptr};
    data[3404] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_904_001.png", "pixelart_904_color_001.png", nullptr, nullptr};
    data[3405] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_905_001.png", "pixelart_905_color_001.png", nullptr, nullptr};
    data[3406] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_906_001.png", "pixelart_906_color_001.png", nullptr, nullptr};
    data[3407] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_907_001.png", "pixelart_907_color_001.png", nullptr, nullptr};
    data[3408] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_908_001.png", "pixelart_908_color_001.png", nullptr, nullptr};
    data[3409] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_909_001.png", "pixelart_909_color_001.png", nullptr, nullptr};
    data[3410] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_910_001.png", "pixelart_910_color_001.png", nullptr, nullptr};
    data[3411] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_911_001.png", "pixelart_911_color_001.png", nullptr, nullptr};
    data[3412] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_912_001.png", "pixelart_912_color_001.png", nullptr, nullptr};
    data[3413] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_913_001.png", "pixelart_913_color_001.png", nullptr, nullptr};
    data[3414] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_914_001.png", "pixelart_914_color_001.png", nullptr, nullptr};
    data[3415] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_915_001.png", "pixelart_915_color_001.png", nullptr, nullptr};
    data[3416] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_916_001.png", "pixelart_916_color_001.png", nullptr, nullptr};
    data[3417] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_917_001.png", "pixelart_917_color_001.png", nullptr, nullptr};
    data[3418] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_918_001.png", "pixelart_918_color_001.png", nullptr, nullptr};
    data[3419] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_919_001.png", "pixelart_919_color_001.png", nullptr, nullptr};
    data[3420] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_920_001.png", "pixelart_920_color_001.png", nullptr, nullptr};
    data[3421] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_921_001.png", "pixelart_921_color_001.png", nullptr, nullptr};
    data[3422] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_922_001.png", "pixelart_922_color_001.png", nullptr, nullptr};
    data[3423] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_923_001.png", "pixelart_923_color_001.png", nullptr, nullptr};
    data[3424] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_924_001.png", "pixelart_924_color_001.png", nullptr, nullptr};
    data[3425] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_925_001.png", "pixelart_925_color_001.png", nullptr, nullptr};
    data[3426] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_926_001.png", "pixelart_926_color_001.png", nullptr, nullptr};
    data[3427] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_927_001.png", "pixelart_927_color_001.png", nullptr, nullptr};
    data[3428] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_928_001.png", "pixelart_928_color_001.png", nullptr, nullptr};
    data[3429] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_929_001.png", "pixelart_929_color_001.png", nullptr, nullptr};
    data[3430] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_930_001.png", "pixelart_930_color_001.png", nullptr, nullptr};
    data[3431] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_931_001.png", "pixelart_931_color_001.png", nullptr, nullptr};
    data[3432] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_932_001.png", "pixelart_932_color_001.png", nullptr, nullptr};
    data[3433] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_933_001.png", "pixelart_933_color_001.png", nullptr, nullptr};
    data[3434] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_934_001.png", "pixelart_934_color_001.png", nullptr, nullptr};
    data[3435] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_935_001.png", "pixelart_935_color_001.png", nullptr, nullptr};
    data[3436] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_936_001.png", "pixelart_936_color_001.png", nullptr, nullptr};
    data[3437] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_937_001.png", "pixelart_937_color_001.png", nullptr, nullptr};
    data[3438] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_938_001.png", "pixelart_938_color_001.png", nullptr, nullptr};
    data[3439] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_939_001.png", "pixelart_939_color_001.png", nullptr, nullptr};
    data[3440] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_940_001.png", "pixelart_940_color_001.png", nullptr, nullptr};
    data[3441] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_941_001.png", "pixelart_941_color_001.png", nullptr, nullptr};
    data[3442] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_942_001.png", "pixelart_942_color_001.png", nullptr, nullptr};
    data[3443] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_943_001.png", "pixelart_943_color_001.png", nullptr, nullptr};
    data[3444] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_944_001.png", "pixelart_944_color_001.png", nullptr, nullptr};
    data[3445] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_945_001.png", "pixelart_945_color_001.png", nullptr, nullptr};
    data[3446] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_946_001.png", "pixelart_946_color_001.png", nullptr, nullptr};
    data[3447] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_947_001.png", "pixelart_947_color_001.png", nullptr, nullptr};
    data[3448] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_948_001.png", "pixelart_948_color_001.png", nullptr, nullptr};
    data[3449] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_949_001.png", "pixelart_949_color_001.png", nullptr, nullptr};
    data[3450] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_950_001.png", "pixelart_950_color_001.png", nullptr, nullptr};
    data[3451] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_951_001.png", "pixelart_951_color_001.png", nullptr, nullptr};
    data[3452] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_952_001.png", "pixelart_952_color_001.png", nullptr, nullptr};
    data[3453] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_953_001.png", "pixelart_953_color_001.png", nullptr, nullptr};
    data[3454] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_954_001.png", "pixelart_954_color_001.png", nullptr, nullptr};
    data[3455] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_955_001.png", "pixelart_955_color_001.png", nullptr, nullptr};
    data[3456] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_956_001.png", "pixelart_956_color_001.png", nullptr, nullptr};
    data[3457] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_957_001.png", "pixelart_957_color_001.png", nullptr, nullptr};
    data[3458] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_958_001.png", "pixelart_958_color_001.png", nullptr, nullptr};
    data[3459] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_959_001.png", "pixelart_959_color_001.png", nullptr, nullptr};
    data[3460] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_960_001.png", "pixelart_960_color_001.png", nullptr, nullptr};
    data[3461] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_961_001.png", "pixelart_961_color_001.png", nullptr, nullptr};
    data[3462] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_962_001.png", "pixelart_962_color_001.png", nullptr, nullptr};
    data[3463] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_963_001.png", "pixelart_963_color_001.png", nullptr, nullptr};
    data[3464] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_964_001.png", "pixelart_964_color_001.png", nullptr, nullptr};
    data[3465] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_965_001.png", "pixelart_965_color_001.png", nullptr, nullptr};
    data[3466] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_966_001.png", "pixelart_966_color_001.png", nullptr, nullptr};
    data[3467] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_967_001.png", "pixelart_967_color_001.png", nullptr, nullptr};
    data[3468] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_968_001.png", "pixelart_968_color_001.png", nullptr, nullptr};
    data[3469] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_969_001.png", "pixelart_969_color_001.png", nullptr, nullptr};
    data[3470] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_970_001.png", "pixelart_970_color_001.png", nullptr, nullptr};
    data[3471] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_971_001.png", "pixelart_971_color_001.png", nullptr, nullptr};
    data[3472] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_972_001.png", "pixelart_972_color_001.png", nullptr, nullptr};
    data[3473] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_973_001.png", "pixelart_973_color_001.png", nullptr, nullptr};
    data[3474] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_974_001.png", "pixelart_974_color_001.png", nullptr, nullptr};
    data[3475] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_975_001.png", "pixelart_975_color_001.png", nullptr, nullptr};
    data[3476] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_976_001.png", "pixelart_976_color_001.png", nullptr, nullptr};
    data[3477] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_977_001.png", "pixelart_977_color_001.png", nullptr, nullptr};
    data[3478] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_978_001.png", "pixelart_978_color_001.png", nullptr, nullptr};
    data[3479] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_979_001.png", "pixelart_979_color_001.png", nullptr, nullptr};
    data[3480] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_980_001.png", "pixelart_980_color_001.png", nullptr, nullptr};
    data[3481] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_981_001.png", "pixelart_981_color_001.png", nullptr, nullptr};
    data[3482] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_982_001.png", "pixelart_982_color_001.png", nullptr, nullptr};
    data[3483] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_983_001.png", "pixelart_983_color_001.png", nullptr, nullptr};
    data[3484] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_984_001.png", "pixelart_984_color_001.png", nullptr, nullptr};
    data[3485] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_985_001.png", "pixelart_985_color_001.png", nullptr, nullptr};
    data[3486] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_986_001.png", "pixelart_986_color_001.png", nullptr, nullptr};
    data[3487] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_987_001.png", "pixelart_987_color_001.png", nullptr, nullptr};
    data[3488] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_988_001.png", "pixelart_988_color_001.png", nullptr, nullptr};
    data[3489] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_989_001.png", "pixelart_989_color_001.png", nullptr, nullptr};
    data[3490] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_990_001.png", "pixelart_990_color_001.png", nullptr, nullptr};
    data[3491] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_991_001.png", "pixelart_991_color_001.png", nullptr, nullptr};
    data[3492] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_992_001.png", "pixelart_992_color_001.png", nullptr, nullptr};
    data[3493] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_993_001.png", "pixelart_993_color_001.png", nullptr, nullptr};
    data[3494] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_994_001.png", "", nullptr, nullptr};
    data[3495] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_995_001.png", "", nullptr, nullptr};
    data[3496] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_996_001.png", "", nullptr, nullptr};
    data[3497] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_997_001.png", "", nullptr, nullptr};
    data[3498] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_998_001.png", "", nullptr, nullptr};
    data[3499] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_999_001.png", "", nullptr, nullptr};
    data[3500] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1000_001.png", "", nullptr, nullptr};
    data[3501] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1001_001.png", "pixelart_1001_color_001.png", nullptr, nullptr};
    data[3502] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1002_001.png", "pixelart_1002_color_001.png", nullptr, nullptr};
    data[3503] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1003_001.png", "pixelart_1003_color_001.png", nullptr, nullptr};
    data[3504] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1004_001.png", "pixelart_1004_color_001.png", nullptr, nullptr};
    data[3505] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1005_001.png", "pixelart_1005_color_001.png", nullptr, nullptr};
    data[3506] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1006_001.png", "pixelart_1006_color_001.png", nullptr, nullptr};
    data[3507] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1007_001.png", "pixelart_1007_color_001.png", nullptr, nullptr};
    data[3508] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1008_001.png", "pixelart_1008_color_001.png", nullptr, nullptr};
    data[3509] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1009_001.png", "pixelart_1009_color_001.png", nullptr, nullptr};
    data[3510] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1010_001.png", "pixelart_1010_color_001.png", nullptr, nullptr};
    data[3511] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1011_001.png", "", nullptr, nullptr};
    data[3512] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1012_001.png", "pixelart_1012_color_001.png", nullptr, nullptr};
    data[3513] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1013_001.png", "pixelart_1013_color_001.png", nullptr, nullptr};
    data[3514] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1014_001.png", "pixelart_1014_color_001.png", nullptr, nullptr};
    data[3515] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1015_001.png", "pixelart_1015_color_001.png", nullptr, nullptr};
    data[3516] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1016_001.png", "pixelart_1016_color_001.png", nullptr, nullptr};
    data[3517] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1017_001.png", "pixelart_1017_color_001.png", nullptr, nullptr};
    data[3518] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1018_001.png", "pixelart_1018_color_001.png", nullptr, nullptr};
    data[3519] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1019_001.png", "pixelart_1019_color_001.png", nullptr, nullptr};
    data[3520] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1020_001.png", "pixelart_1020_color_001.png", nullptr, nullptr};
    data[3521] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1021_001.png", "pixelart_1021_color_001.png", nullptr, nullptr};
    data[3522] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1022_001.png", "pixelart_1022_color_001.png", nullptr, nullptr};
    data[3523] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1023_001.png", "pixelart_1023_color_001.png", nullptr, nullptr};
    data[3524] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1024_001.png", "pixelart_1024_color_001.png", nullptr, nullptr};
    data[3525] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1025_001.png", "pixelart_1025_color_001.png", nullptr, nullptr};
    data[3526] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1026_001.png", "pixelart_1026_color_001.png", nullptr, nullptr};
    data[3527] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1027_001.png", "pixelart_1027_color_001.png", nullptr, nullptr};
    data[3528] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1028_001.png", "pixelart_1028_color_001.png", nullptr, nullptr};
    data[3529] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1029_001.png", "pixelart_1029_color_001.png", nullptr, nullptr};
    data[3530] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1030_001.png", "pixelart_1030_color_001.png", nullptr, nullptr};
    data[3531] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1031_001.png", "pixelart_1031_color_001.png", nullptr, nullptr};
    data[3532] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1032_001.png", "pixelart_1032_color_001.png", nullptr, nullptr};
    data[3533] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1033_001.png", "pixelart_1033_color_001.png", nullptr, nullptr};
    data[3534] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1034_001.png", "pixelart_1034_color_001.png", nullptr, nullptr};
    data[3535] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1035_001.png", "pixelart_1035_color_001.png", nullptr, nullptr};
    data[3536] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1036_001.png", "pixelart_1036_color_001.png", nullptr, nullptr};
    data[3537] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1037_001.png", "pixelart_1037_color_001.png", nullptr, nullptr};
    data[3538] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1038_001.png", "pixelart_1038_color_001.png", nullptr, nullptr};
    data[3539] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1039_001.png", "pixelart_1039_color_001.png", nullptr, nullptr};
    data[3540] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1040_001.png", "pixelart_1040_color_001.png", nullptr, nullptr};
    data[3541] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1041_001.png", "pixelart_1041_color_001.png", nullptr, nullptr};
    data[3542] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1042_001.png", "", nullptr, nullptr};
    data[3543] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1043_001.png", "", nullptr, nullptr};
    data[3544] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1044_001.png", "pixelart_1044_color_001.png", nullptr, nullptr};
    data[3545] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1045_001.png", "pixelart_1045_color_001.png", nullptr, nullptr};
    data[3546] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1046_001.png", "pixelart_1046_color_001.png", nullptr, nullptr};
    data[3547] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1047_001.png", "", nullptr, nullptr};
    data[3548] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1048_001.png", "", nullptr, nullptr};
    data[3549] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1049_001.png", "pixelart_1049_color_001.png", nullptr, nullptr};
    data[3550] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1050_001.png", "pixelart_1050_color_001.png", nullptr, nullptr};
    data[3551] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1051_001.png", "pixelart_1051_color_001.png", nullptr, nullptr};
    data[3552] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1052_001.png", "pixelart_1052_color_001.png", nullptr, nullptr};
    data[3553] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1053_001.png", "pixelart_1053_color_001.png", nullptr, nullptr};
    data[3554] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1054_001.png", "pixelart_1054_color_001.png", nullptr, nullptr};
    data[3555] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1055_001.png", "pixelart_1055_color_001.png", nullptr, nullptr};
    data[3556] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1056_001.png", "", nullptr, nullptr};
    data[3557] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1057_001.png", "", nullptr, nullptr};
    data[3558] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1058_001.png", "", nullptr, nullptr};
    data[3559] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1059_001.png", "pixelart_1059_color_001.png", nullptr, nullptr};
    data[3560] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1060_001.png", "pixelart_1060_color_001.png", nullptr, nullptr};
    data[3561] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1061_001.png", "pixelart_1061_color_001.png", nullptr, nullptr};
    data[3562] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1062_001.png", "pixelart_1062_color_001.png", nullptr, nullptr};
    data[3563] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1063_001.png", "", nullptr, nullptr};
    data[3564] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1064_001.png", "", nullptr, nullptr};
    data[3565] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1065_001.png", "", nullptr, nullptr};
    data[3566] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1066_001.png", "", nullptr, nullptr};
    data[3567] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1067_001.png", "pixelart_1067_color_001.png", nullptr, nullptr};
    data[3568] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1068_001.png", "", nullptr, nullptr};
    data[3569] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1069_001.png", "", nullptr, nullptr};
    data[3570] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1070_001.png", "", nullptr, nullptr};
    data[3571] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1071_001.png", "pixelart_1071_color_001.png", nullptr, nullptr};
    data[3572] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1072_001.png", "pixelart_1072_color_001.png", nullptr, nullptr};
    data[3573] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1073_001.png", "pixelart_1073_color_001.png", nullptr, nullptr};
    data[3574] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1074_001.png", "pixelart_1074_color_001.png", nullptr, nullptr};
    data[3575] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1075_001.png", "pixelart_1075_color_001.png", nullptr, nullptr};
    data[3576] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1076_001.png", "pixelart_1076_color_001.png", nullptr, nullptr};
    data[3577] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1077_001.png", "pixelart_1077_color_001.png", nullptr, nullptr};
    data[3578] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1078_001.png", "pixelart_1078_color_001.png", nullptr, nullptr};
    data[3579] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1079_001.png", "pixelart_1079_color_001.png", nullptr, nullptr};
    data[3580] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1080_001.png", "pixelart_1080_color_001.png", nullptr, nullptr};
    data[3581] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1081_001.png", "pixelart_1081_color_001.png", nullptr, nullptr};
    data[3582] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1082_001.png", "pixelart_1082_color_001.png", nullptr, nullptr};
    data[3583] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1083_001.png", "pixelart_1083_color_001.png", nullptr, nullptr};
    data[3584] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1084_001.png", "", nullptr, nullptr};
    data[3585] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1085_001.png", "", nullptr, nullptr};
    data[3586] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1086_001.png", "pixelart_1086_color_001.png", nullptr, nullptr};
    data[3587] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1087_001.png", "pixelart_1087_color_001.png", nullptr, nullptr};
    data[3588] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1088_001.png", "pixelart_1088_color_001.png", nullptr, nullptr};
    data[3589] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1089_001.png", "pixelart_1089_color_001.png", nullptr, nullptr};
    data[3590] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1090_001.png", "pixelart_1090_color_001.png", nullptr, nullptr};
    data[3591] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1091_001.png", "pixelart_1091_color_001.png", nullptr, nullptr};
    data[3592] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1092_001.png", "", nullptr, nullptr};
    data[3593] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1093_001.png", "pixelart_1093_color_001.png", nullptr, nullptr};
    data[3594] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1094_001.png", "pixelart_1094_color_001.png", nullptr, nullptr};
    data[3595] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1095_001.png", "pixelart_1095_color_001.png", nullptr, nullptr};
    data[3596] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1096_001.png", "pixelart_1096_color_001.png", nullptr, nullptr};
    data[3597] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1097_001.png", "pixelart_1097_color_001.png", nullptr, nullptr};
    data[3598] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1098_001.png", "", nullptr, nullptr};
    data[3599] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1099_001.png", "", nullptr, nullptr};
    data[3600] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEndBtn_001.png", "", nullptr, nullptr};
    data[3601] = {GameObjectType::Collectible, false, false, false, true, false, -1, "d_time01_001.png", "", nullptr, nullptr};
    data[3602] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSFXBtn_001.png", "", nullptr, nullptr};
    data[3603] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEditSFXBtn_001.png", "", nullptr, nullptr};
    data[3604] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEventLinkBtn_001.png", "", nullptr, nullptr};
    data[3605] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEditSongBtn_001.png", "", nullptr, nullptr};
    data[3606] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eBGSpeedBtn_001.png", "", nullptr, nullptr};
    data[3607] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSequenceBtn_001.png", "", nullptr, nullptr};
    data[3608] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eSpawnParticleBtn_001.png", "", nullptr, nullptr};
    data[3609] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eInstantCollisionBtn_001.png", "", nullptr, nullptr};
    data[3610] = {GameObjectType::Hazard, false, false, false, false, false, -1, "edit_eDamageSquare_001.png", "", nullptr, nullptr};
    data[3611] = {GameObjectType::Hazard, false, false, false, false, false, -1, "edit_eDamageCircle_001.png", "", nullptr, nullptr};
    data[3612] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eMGSpeedBtn_001.png", "", nullptr, nullptr};
    data[3613] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eUISettingsBtn_001.png", "", nullptr, nullptr};
    data[3614] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTimeBtn_001.png", "", nullptr, nullptr};
    data[3615] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTimeEventBtn_001.png", "", nullptr, nullptr};
    data[3617] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eTimeControlBtn_001.png", "", nullptr, nullptr};
    data[3618] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eResetBtn_001.png", "", nullptr, nullptr};
    data[3619] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eItemEditBtn_001.png", "", nullptr, nullptr};
    data[3620] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eItemCompBtn_001.png", "", nullptr, nullptr};
    data[3621] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_01_001.png", "", nullptr, nullptr};
    data[3622] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_02_001.png", "", nullptr, nullptr};
    data[3623] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_03_001.png", "", nullptr, nullptr};
    data[3624] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_04_001.png", "", nullptr, nullptr};
    data[3625] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_05_001.png", "", nullptr, nullptr};
    data[3626] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_06_001.png", "", nullptr, nullptr};
    data[3627] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_07_001.png", "", nullptr, nullptr};
    data[3628] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_08_001.png", "", nullptr, nullptr};
    data[3629] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_ball_09_001.png", "", nullptr, nullptr};
    data[3630] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_arrow_01_001.png", "", nullptr, nullptr};
    data[3631] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_arrow_02_001.png", "", nullptr, nullptr};
    data[3632] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_arrow_03_001.png", "", nullptr, nullptr};
    data[3633] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_exmark_01_001.png", "", nullptr, nullptr};
    data[3634] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_qmark_01_001.png", "", nullptr, nullptr};
    data[3635] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_cross_01_001.png", "", nullptr, nullptr};
    data[3636] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_circle_01_001.png", "", nullptr, nullptr};
    data[3637] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_circle_02_001.png", "", nullptr, nullptr};
    data[3638] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_largeSquare_01_001.png", "", nullptr, nullptr};
    data[3639] = {GameObjectType::Decoration, false, false, false, false, false, -1, "d_largeSquare_02_001.png", "", nullptr, nullptr};
    data[3640] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eCollisionStateBtn_001.png", "", nullptr, nullptr};
    data[3641] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eItemPersBtn_001.png", "", nullptr, nullptr};
    data[3642] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eBPMBtn_001.png", "", nullptr, nullptr};
    data[3643] = {GameObjectType::CustomRing, false, false, false, false, false, -1, "edit_ePlayerTouchBtn_001.png", "", nullptr, nullptr};
    data[3645] = {GameObjectType::Special, false, false, false, false, false, -1, "edit_eForceBlock02_001.png", "", nullptr, nullptr};
    data[3646] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_200_001.png", "", nullptr, nullptr};
    data[3647] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_201_001.png", "", nullptr, nullptr};
    data[3648] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_202_001.png", "", nullptr, nullptr};
    data[3649] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_203_001.png", "", nullptr, nullptr};
    data[3650] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_204_001.png", "", nullptr, nullptr};
    data[3651] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_205_001.png", "", nullptr, nullptr};
    data[3652] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_206_001.png", "", nullptr, nullptr};
    data[3653] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_207_001.png", "", nullptr, nullptr};
    data[3654] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_208_001.png", "", nullptr, nullptr};
    data[3655] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eCollisionStateBtn_001.png", "", nullptr, nullptr};
    data[3656] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_209_001.png", "", nullptr, nullptr};
    data[3657] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_210_001.png", "", nullptr, nullptr};
    data[3658] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_211_001.png", "", nullptr, nullptr};
    data[3659] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_212_001.png", "", nullptr, nullptr};
    data[3660] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eEditAdvFollowBtn_001.png", "", nullptr, nullptr};
    data[3661] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eReAdvFollowBtn_001.png", "", nullptr, nullptr};
    data[3662] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eLinkVisibleBtn_001.png", "", nullptr, nullptr};
    data[3663] = {GameObjectType::Modifier, false, false, false, false, false, -1, "edit_eProgressBtn_001.png", "", nullptr, nullptr};
    data[3700] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1100_001.png", "", nullptr, nullptr};
    data[3701] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1101_001.png", "", nullptr, nullptr};
    data[3702] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1102_001.png", "pixelart_1102_color_001.png", nullptr, nullptr};
    data[3703] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1103_001.png", "pixelart_1103_color_001.png", nullptr, nullptr};
    data[3704] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1104_001.png", "pixelart_1104_color_001.png", nullptr, nullptr};
    data[3705] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1105_001.png", "pixelart_1105_color_001.png", nullptr, nullptr};
    data[3706] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1106_001.png", "pixelart_1106_color_001.png", nullptr, nullptr};
    data[3707] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1107_001.png", "pixelart_1107_color_001.png", nullptr, nullptr};
    data[3708] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1108_001.png", "pixelart_1108_color_001.png", nullptr, nullptr};
    data[3709] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1109_001.png", "pixelart_1109_color_001.png", nullptr, nullptr};
    data[3710] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1110_001.png", "pixelart_1110_color_001.png", nullptr, nullptr};
    data[3711] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1111_001.png", "pixelart_1111_color_001.png", nullptr, nullptr};
    data[3712] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1112_001.png", "pixelart_1112_color_001.png", nullptr, nullptr};
    data[3713] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1113_001.png", "pixelart_1113_color_001.png", nullptr, nullptr};
    data[3714] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1114_001.png", "pixelart_1114_color_001.png", nullptr, nullptr};
    data[3715] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1115_001.png", "pixelart_1115_color_001.png", nullptr, nullptr};
    data[3716] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1116_001.png", "pixelart_1116_color_001.png", nullptr, nullptr};
    data[3717] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1117_001.png", "pixelart_1117_color_001.png", nullptr, nullptr};
    data[3718] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1118_001.png", "pixelart_1118_color_001.png", nullptr, nullptr};
    data[3719] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1119_001.png", "pixelart_1119_color_001.png", nullptr, nullptr};
    data[3720] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1120_001.png", "pixelart_1120_color_001.png", nullptr, nullptr};
    data[3721] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1121_001.png", "pixelart_1121_color_001.png", nullptr, nullptr};
    data[3722] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1122_001.png", "pixelart_1122_color_001.png", nullptr, nullptr};
    data[3723] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1123_001.png", "pixelart_1123_color_001.png", nullptr, nullptr};
    data[3724] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1124_001.png", "pixelart_1124_color_001.png", nullptr, nullptr};
    data[3725] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1125_001.png", "pixelart_1125_color_001.png", nullptr, nullptr};
    data[3726] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1126_001.png", "pixelart_1126_color_001.png", nullptr, nullptr};
    data[3727] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1127_001.png", "pixelart_1127_color_001.png", nullptr, nullptr};
    data[3728] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1128_001.png", "pixelart_1128_color_001.png", nullptr, nullptr};
    data[3729] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1129_001.png", "pixelart_1129_color_001.png", nullptr, nullptr};
    data[3730] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1130_001.png", "pixelart_1130_color_001.png", nullptr, nullptr};
    data[3731] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1131_001.png", "pixelart_1131_color_001.png", nullptr, nullptr};
    data[3732] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1132_001.png", "pixelart_1132_color_001.png", nullptr, nullptr};
    data[3733] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1133_001.png", "pixelart_1133_color_001.png", nullptr, nullptr};
    data[3734] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1134_001.png", "pixelart_1134_color_001.png", nullptr, nullptr};
    data[3735] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1135_001.png", "pixelart_1135_color_001.png", nullptr, nullptr};
    data[3736] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1136_001.png", "pixelart_1136_color_001.png", nullptr, nullptr};
    data[3737] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1137_001.png", "pixelart_1137_color_001.png", nullptr, nullptr};
    data[3738] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1138_001.png", "pixelart_1138_color_001.png", nullptr, nullptr};
    data[3739] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1139_001.png", "pixelart_1139_color_001.png", nullptr, nullptr};
    data[3740] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1140_001.png", "pixelart_1140_color_001.png", nullptr, nullptr};
    data[3741] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1141_001.png", "pixelart_1141_color_001.png", nullptr, nullptr};
    data[3742] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1142_001.png", "pixelart_1142_color_001.png", nullptr, nullptr};
    data[3743] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1143_001.png", "pixelart_1143_color_001.png", nullptr, nullptr};
    data[3744] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1144_001.png", "pixelart_1144_color_001.png", nullptr, nullptr};
    data[3745] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1145_001.png", "pixelart_1145_color_001.png", nullptr, nullptr};
    data[3746] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1146_001.png", "pixelart_1146_color_001.png", nullptr, nullptr};
    data[3747] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1147_001.png", "pixelart_1147_color_001.png", nullptr, nullptr};
    data[3748] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1148_001.png", "pixelart_1148_color_001.png", nullptr, nullptr};
    data[3749] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1149_001.png", "pixelart_1149_color_001.png", nullptr, nullptr};
    data[3750] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1150_001.png", "pixelart_1150_color_001.png", nullptr, nullptr};
    data[3751] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1151_001.png", "pixelart_1151_color_001.png", nullptr, nullptr};
    data[3752] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1152_001.png", "pixelart_1152_color_001.png", nullptr, nullptr};
    data[3753] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1153_001.png", "pixelart_1153_color_001.png", nullptr, nullptr};
    data[3754] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1154_001.png", "pixelart_1154_color_001.png", nullptr, nullptr};
    data[3755] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1155_001.png", "pixelart_1155_color_001.png", nullptr, nullptr};
    data[3756] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1156_001.png", "pixelart_1156_color_001.png", nullptr, nullptr};
    data[3757] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1157_001.png", "pixelart_1157_color_001.png", nullptr, nullptr};
    data[3758] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1158_001.png", "pixelart_1158_color_001.png", nullptr, nullptr};
    data[3759] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1159_001.png", "pixelart_1159_color_001.png", nullptr, nullptr};
    data[3760] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1160_001.png", "pixelart_1160_color_001.png", nullptr, nullptr};
    data[3761] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1161_001.png", "pixelart_1161_color_001.png", nullptr, nullptr};
    data[3762] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1162_001.png", "pixelart_1162_color_001.png", nullptr, nullptr};
    data[3763] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1163_001.png", "pixelart_1163_color_001.png", nullptr, nullptr};
    data[3764] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1164_001.png", "pixelart_1164_color_001.png", nullptr, nullptr};
    data[3765] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1165_001.png", "pixelart_1165_color_001.png", nullptr, nullptr};
    data[3766] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1166_001.png", "pixelart_1166_color_001.png", nullptr, nullptr};
    data[3767] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1167_001.png", "pixelart_1167_color_001.png", nullptr, nullptr};
    data[3768] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1168_001.png", "pixelart_1168_color_001.png", nullptr, nullptr};
    data[3769] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1169_001.png", "pixelart_1169_color_001.png", nullptr, nullptr};
    data[3770] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1170_001.png", "pixelart_1170_color_001.png", nullptr, nullptr};
    data[3771] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1171_001.png", "pixelart_1171_color_001.png", nullptr, nullptr};
    data[3772] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1172_001.png", "pixelart_1172_color_001.png", nullptr, nullptr};
    data[3773] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1173_001.png", "pixelart_1173_color_001.png", nullptr, nullptr};
    data[3774] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1174_001.png", "pixelart_1174_color_001.png", nullptr, nullptr};
    data[3775] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1175_001.png", "pixelart_1175_color_001.png", nullptr, nullptr};
    data[3776] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1176_001.png", "pixelart_1176_color_001.png", nullptr, nullptr};
    data[3777] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1177_001.png", "pixelart_1177_color_001.png", nullptr, nullptr};
    data[3778] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1178_001.png", "pixelart_1178_color_001.png", nullptr, nullptr};
    data[3779] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1179_001.png", "", nullptr, nullptr};
    data[3780] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1180_001.png", "pixelart_1180_color_001.png", nullptr, nullptr};
    data[3781] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1181_001.png", "pixelart_1181_color_001.png", nullptr, nullptr};
    data[3782] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1182_001.png", "pixelart_1182_color_001.png", nullptr, nullptr};
    data[3783] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1183_001.png", "pixelart_1183_color_001.png", nullptr, nullptr};
    data[3784] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1184_001.png", "pixelart_1184_color_001.png", nullptr, nullptr};
    data[3785] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1185_001.png", "pixelart_1185_color_001.png", nullptr, nullptr};
    data[3786] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1186_001.png", "pixelart_1186_color_001.png", nullptr, nullptr};
    data[3787] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1187_001.png", "pixelart_1187_color_001.png", nullptr, nullptr};
    data[3788] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1188_001.png", "pixelart_1188_color_001.png", nullptr, nullptr};
    data[3789] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1189_001.png", "pixelart_1189_color_001.png", nullptr, nullptr};
    data[3790] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1190_001.png", "pixelart_1190_color_001.png", nullptr, nullptr};
    data[3791] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1191_001.png", "", nullptr, nullptr};
    data[3792] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1192_001.png", "pixelart_1192_color_001.png", nullptr, nullptr};
    data[3793] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1193_001.png", "", nullptr, nullptr};
    data[3794] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1194_001.png", "pixelart_1194_color_001.png", nullptr, nullptr};
    data[3795] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1195_001.png", "pixelart_1195_color_001.png", nullptr, nullptr};
    data[3796] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1196_001.png", "pixelart_1196_color_001.png", nullptr, nullptr};
    data[3797] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1197_001.png", "pixelart_1197_color_001.png", nullptr, nullptr};
    data[3798] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1198_001.png", "pixelart_1198_color_001.png", nullptr, nullptr};
    data[3799] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1199_001.png", "pixelart_1199_color_001.png", nullptr, nullptr};
    data[3800] = {GameObjectType::Solid, false, false, false, false, false, -1, "particle_00_001.png", "", nullptr, nullptr};
    data[3801] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_01_001.png", "", nullptr, nullptr};
    data[3802] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_02_001.png", "", nullptr, nullptr};
    data[3803] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_03_001.png", "", nullptr, nullptr};
    data[3804] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_04_001.png", "", nullptr, nullptr};
    data[3805] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_05_001.png", "", nullptr, nullptr};
    data[3806] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_06_001.png", "", nullptr, nullptr};
    data[3807] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_07_001.png", "", nullptr, nullptr};
    data[3808] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_08_001.png", "", nullptr, nullptr};
    data[3809] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_09_001.png", "", nullptr, nullptr};
    data[3810] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_10_001.png", "", nullptr, nullptr};
    data[3811] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_11_001.png", "", nullptr, nullptr};
    data[3812] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_12_001.png", "", nullptr, nullptr};
    data[3813] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_13_001.png", "", nullptr, nullptr};
    data[3814] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_14_001.png", "", nullptr, nullptr};
    data[3815] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_15_001.png", "", nullptr, nullptr};
    data[3816] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_16_001.png", "", nullptr, nullptr};
    data[3817] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_17_001.png", "", nullptr, nullptr};
    data[3818] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_18_001.png", "", nullptr, nullptr};
    data[3819] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_19_001.png", "", nullptr, nullptr};
    data[3820] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_20_001.png", "", nullptr, nullptr};
    data[3821] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_21_001.png", "", nullptr, nullptr};
    data[3822] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_22_001.png", "", nullptr, nullptr};
    data[3823] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_23_001.png", "", nullptr, nullptr};
    data[3824] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_24_001.png", "", nullptr, nullptr};
    data[3825] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_25_001.png", "", nullptr, nullptr};
    data[3826] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_26_001.png", "", nullptr, nullptr};
    data[3827] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_27_001.png", "", nullptr, nullptr};
    data[3828] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_28_001.png", "", nullptr, nullptr};
    data[3829] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_29_001.png", "", nullptr, nullptr};
    data[3830] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_30_001.png", "", nullptr, nullptr};
    data[3831] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_31_001.png", "", nullptr, nullptr};
    data[3832] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_32_001.png", "", nullptr, nullptr};
    data[3833] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_33_001.png", "", nullptr, nullptr};
    data[3834] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_34_001.png", "", nullptr, nullptr};
    data[3835] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_35_001.png", "", nullptr, nullptr};
    data[3836] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_36_001.png", "", nullptr, nullptr};
    data[3837] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_37_001.png", "", nullptr, nullptr};
    data[3838] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_38_001.png", "", nullptr, nullptr};
    data[3839] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_39_001.png", "", nullptr, nullptr};
    data[3840] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_40_001.png", "", nullptr, nullptr};
    data[3841] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_41_001.png", "", nullptr, nullptr};
    data[3842] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_42_001.png", "", nullptr, nullptr};
    data[3843] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_43_001.png", "", nullptr, nullptr};
    data[3844] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_44_001.png", "", nullptr, nullptr};
    data[3845] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_45_001.png", "", nullptr, nullptr};
    data[3846] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_46_001.png", "", nullptr, nullptr};
    data[3847] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_47_001.png", "", nullptr, nullptr};
    data[3848] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_48_001.png", "", nullptr, nullptr};
    data[3849] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_49_001.png", "", nullptr, nullptr};
    data[3850] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_50_001.png", "", nullptr, nullptr};
    data[3851] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_51_001.png", "", nullptr, nullptr};
    data[3852] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_52_001.png", "", nullptr, nullptr};
    data[3853] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_53_001.png", "", nullptr, nullptr};
    data[3854] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_54_001.png", "", nullptr, nullptr};
    data[3855] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_55_001.png", "", nullptr, nullptr};
    data[3856] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_56_001.png", "", nullptr, nullptr};
    data[3857] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_57_001.png", "", nullptr, nullptr};
    data[3858] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_58_001.png", "", nullptr, nullptr};
    data[3859] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_59_001.png", "", nullptr, nullptr};
    data[3860] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_60_001.png", "", nullptr, nullptr};
    data[3861] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_61_001.png", "", nullptr, nullptr};
    data[3862] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_62_001.png", "", nullptr, nullptr};
    data[3863] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_63_001.png", "", nullptr, nullptr};
    data[3864] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_64_001.png", "", nullptr, nullptr};
    data[3865] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_65_001.png", "", nullptr, nullptr};
    data[3866] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_66_001.png", "", nullptr, nullptr};
    data[3867] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_67_001.png", "", nullptr, nullptr};
    data[3868] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_68_001.png", "", nullptr, nullptr};
    data[3869] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_69_001.png", "", nullptr, nullptr};
    data[3870] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_70_001.png", "", nullptr, nullptr};
    data[3871] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_71_001.png", "", nullptr, nullptr};
    data[3872] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_72_001.png", "", nullptr, nullptr};
    data[3873] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_73_001.png", "", nullptr, nullptr};
    data[3874] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_74_001.png", "", nullptr, nullptr};
    data[3875] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_75_001.png", "", nullptr, nullptr};
    data[3876] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_76_001.png", "", nullptr, nullptr};
    data[3877] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_77_001.png", "", nullptr, nullptr};
    data[3878] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_78_001.png", "", nullptr, nullptr};
    data[3879] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_79_001.png", "", nullptr, nullptr};
    data[3880] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_80_001.png", "", nullptr, nullptr};
    data[3881] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_81_001.png", "", nullptr, nullptr};
    data[3882] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_82_001.png", "", nullptr, nullptr};
    data[3883] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_83_001.png", "", nullptr, nullptr};
    data[3884] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_84_001.png", "", nullptr, nullptr};
    data[3885] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_85_001.png", "", nullptr, nullptr};
    data[3886] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_86_001.png", "", nullptr, nullptr};
    data[3887] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_87_001.png", "", nullptr, nullptr};
    data[3888] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_88_001.png", "", nullptr, nullptr};
    data[3889] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_89_001.png", "", nullptr, nullptr};
    data[3890] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_90_001.png", "", nullptr, nullptr};
    data[3891] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_91_001.png", "", nullptr, nullptr};
    data[3892] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_92_001.png", "", nullptr, nullptr};
    data[3893] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_93_001.png", "", nullptr, nullptr};
    data[3894] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_94_001.png", "", nullptr, nullptr};
    data[3895] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_95_001.png", "", nullptr, nullptr};
    data[3896] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_96_001.png", "", nullptr, nullptr};
    data[3897] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_97_001.png", "", nullptr, nullptr};
    data[3898] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_98_001.png", "", nullptr, nullptr};
    data[3899] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_99_001.png", "", nullptr, nullptr};
    data[3900] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_100_001.png", "", nullptr, nullptr};
    data[3901] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_101_001.png", "", nullptr, nullptr};
    data[3902] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_102_001.png", "", nullptr, nullptr};
    data[3903] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_103_001.png", "", nullptr, nullptr};
    data[3904] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_104_001.png", "", nullptr, nullptr};
    data[3905] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_105_001.png", "", nullptr, nullptr};
    data[3906] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_106_001.png", "", nullptr, nullptr};
    data[3907] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_107_001.png", "", nullptr, nullptr};
    data[3908] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_108_001.png", "", nullptr, nullptr};
    data[3909] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_109_001.png", "", nullptr, nullptr};
    data[3910] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_110_001.png", "", nullptr, nullptr};
    data[3911] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_111_001.png", "", nullptr, nullptr};
    data[3912] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_112_001.png", "", nullptr, nullptr};
    data[3913] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_113_001.png", "", nullptr, nullptr};
    data[3914] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_114_001.png", "", nullptr, nullptr};
    data[3915] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_115_001.png", "", nullptr, nullptr};
    data[3916] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_116_001.png", "", nullptr, nullptr};
    data[3917] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_117_001.png", "", nullptr, nullptr};
    data[3918] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_118_001.png", "", nullptr, nullptr};
    data[3919] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_119_001.png", "", nullptr, nullptr};
    data[3920] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_120_001.png", "", nullptr, nullptr};
    data[3921] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_121_001.png", "", nullptr, nullptr};
    data[3922] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_122_001.png", "", nullptr, nullptr};
    data[3923] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_123_001.png", "", nullptr, nullptr};
    data[3924] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_124_001.png", "", nullptr, nullptr};
    data[3925] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_125_001.png", "", nullptr, nullptr};
    data[3926] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_126_001.png", "", nullptr, nullptr};
    data[3927] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_127_001.png", "", nullptr, nullptr};
    data[3928] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_128_001.png", "", nullptr, nullptr};
    data[3929] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_129_001.png", "", nullptr, nullptr};
    data[3930] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_130_001.png", "", nullptr, nullptr};
    data[3931] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_131_001.png", "", nullptr, nullptr};
    data[3932] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_132_001.png", "", nullptr, nullptr};
    data[3933] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_133_001.png", "", nullptr, nullptr};
    data[3934] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_134_001.png", "", nullptr, nullptr};
    data[3935] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_135_001.png", "", nullptr, nullptr};
    data[3936] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_136_001.png", "", nullptr, nullptr};
    data[3937] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_137_001.png", "", nullptr, nullptr};
    data[3938] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_138_001.png", "", nullptr, nullptr};
    data[3939] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_139_001.png", "", nullptr, nullptr};
    data[3940] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_140_001.png", "", nullptr, nullptr};
    data[3941] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_141_001.png", "", nullptr, nullptr};
    data[3942] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_142_001.png", "", nullptr, nullptr};
    data[3943] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_143_001.png", "", nullptr, nullptr};
    data[3944] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_144_001.png", "", nullptr, nullptr};
    data[3945] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_145_001.png", "", nullptr, nullptr};
    data[3946] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_146_001.png", "", nullptr, nullptr};
    data[3947] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_147_001.png", "", nullptr, nullptr};
    data[3948] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_148_001.png", "", nullptr, nullptr};
    data[3949] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_149_001.png", "", nullptr, nullptr};
    data[3950] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_150_001.png", "", nullptr, nullptr};
    data[3951] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_151_001.png", "", nullptr, nullptr};
    data[3952] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_152_001.png", "", nullptr, nullptr};
    data[3953] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_153_001.png", "", nullptr, nullptr};
    data[3954] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_154_001.png", "", nullptr, nullptr};
    data[3955] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_155_001.png", "", nullptr, nullptr};
    data[3956] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_156_001.png", "", nullptr, nullptr};
    data[3957] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_157_001.png", "", nullptr, nullptr};
    data[3958] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_158_001.png", "", nullptr, nullptr};
    data[3959] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_159_001.png", "", nullptr, nullptr};
    data[3960] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_160_001.png", "", nullptr, nullptr};
    data[3961] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_161_001.png", "", nullptr, nullptr};
    data[3962] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_162_001.png", "", nullptr, nullptr};
    data[3963] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_163_001.png", "", nullptr, nullptr};
    data[3964] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_164_001.png", "", nullptr, nullptr};
    data[3965] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_165_001.png", "", nullptr, nullptr};
    data[3966] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_166_001.png", "", nullptr, nullptr};
    data[3967] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_167_001.png", "", nullptr, nullptr};
    data[3968] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_168_001.png", "", nullptr, nullptr};
    data[3969] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_169_001.png", "", nullptr, nullptr};
    data[3970] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_170_001.png", "", nullptr, nullptr};
    data[3971] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_171_001.png", "", nullptr, nullptr};
    data[3972] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_172_001.png", "", nullptr, nullptr};
    data[3973] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_173_001.png", "", nullptr, nullptr};
    data[3974] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_174_001.png", "", nullptr, nullptr};
    data[3975] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_175_001.png", "", nullptr, nullptr};
    data[3976] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_176_001.png", "", nullptr, nullptr};
    data[3977] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_177_001.png", "", nullptr, nullptr};
    data[3978] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_178_001.png", "", nullptr, nullptr};
    data[3979] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_179_001.png", "", nullptr, nullptr};
    data[3980] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_180_001.png", "", nullptr, nullptr};
    data[3981] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_181_001.png", "", nullptr, nullptr};
    data[3982] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_182_001.png", "", nullptr, nullptr};
    data[3983] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_183_001.png", "", nullptr, nullptr};
    data[3984] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_184_001.png", "", nullptr, nullptr};
    data[3985] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_185_001.png", "", nullptr, nullptr};
    data[3986] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_186_001.png", "", nullptr, nullptr};
    data[3987] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_187_001.png", "", nullptr, nullptr};
    data[3988] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_188_001.png", "", nullptr, nullptr};
    data[3989] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_189_001.png", "", nullptr, nullptr};
    data[3990] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_190_001.png", "", nullptr, nullptr};
    data[3991] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_191_001.png", "", nullptr, nullptr};
    data[3992] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_192_001.png", "", nullptr, nullptr};
    data[3993] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_193_001.png", "", nullptr, nullptr};
    data[3994] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_194_001.png", "", nullptr, nullptr};
    data[3995] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_195_001.png", "", nullptr, nullptr};
    data[3996] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_196_001.png", "", nullptr, nullptr};
    data[3997] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_197_001.png", "", nullptr, nullptr};
    data[3998] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_198_001.png", "", nullptr, nullptr};
    data[3999] = {GameObjectType::Decoration, false, false, false, false, false, -1, "particle_199_001.png", "", nullptr, nullptr};
    data[4000] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1200_001.png", "pixelart_1200_color_001.png", nullptr, nullptr};
    data[4001] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1201_001.png", "pixelart_1201_color_001.png", nullptr, nullptr};
    data[4002] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1202_001.png", "pixelart_1202_color_001.png", nullptr, nullptr};
    data[4003] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1203_001.png", "pixelart_1203_color_001.png", nullptr, nullptr};
    data[4004] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1204_001.png", "pixelart_1204_color_001.png", nullptr, nullptr};
    data[4005] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1205_001.png", "pixelart_1205_color_001.png", nullptr, nullptr};
    data[4006] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1206_001.png", "pixelart_1206_color_001.png", nullptr, nullptr};
    data[4007] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1207_001.png", "pixelart_1207_color_001.png", nullptr, nullptr};
    data[4008] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1208_001.png", "pixelart_1208_color_001.png", nullptr, nullptr};
    data[4009] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1209_001.png", "pixelart_1209_color_001.png", nullptr, nullptr};
    data[4010] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1210_001.png", "", nullptr, nullptr};
    data[4011] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1211_001.png", "", nullptr, nullptr};
    data[4012] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1212_001.png", "pixelart_1212_color_001.png", nullptr, nullptr};
    data[4013] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1213_001.png", "pixelart_1213_color_001.png", nullptr, nullptr};
    data[4014] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1214_001.png", "pixelart_1214_color_001.png", nullptr, nullptr};
    data[4015] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1215_001.png", "pixelart_1215_color_001.png", nullptr, nullptr};
    data[4016] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1216_001.png", "pixelart_1216_color_001.png", nullptr, nullptr};
    data[4017] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1217_001.png", "pixelart_1217_color_001.png", nullptr, nullptr};
    data[4018] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1218_001.png", "pixelart_1218_color_001.png", nullptr, nullptr};
    data[4019] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1219_001.png", "pixelart_1219_color_001.png", nullptr, nullptr};
    data[4020] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1220_001.png", "pixelart_1220_color_001.png", nullptr, nullptr};
    data[4021] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1221_001.png", "pixelart_1221_color_001.png", nullptr, nullptr};
    data[4022] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1222_001.png", "pixelart_1222_color_001.png", nullptr, nullptr};
    data[4023] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1223_001.png", "", nullptr, nullptr};
    data[4024] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1224_001.png", "pixelart_1224_color_001.png", nullptr, nullptr};
    data[4025] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1225_001.png", "pixelart_1225_color_001.png", nullptr, nullptr};
    data[4026] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1226_001.png", "pixelart_1226_color_001.png", nullptr, nullptr};
    data[4027] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1227_001.png", "pixelart_1227_color_001.png", nullptr, nullptr};
    data[4028] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1228_001.png", "pixelart_1228_color_001.png", nullptr, nullptr};
    data[4029] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1229_001.png", "pixelart_1229_color_001.png", nullptr, nullptr};
    data[4030] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1230_001.png", "", nullptr, nullptr};
    data[4031] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1231_001.png", "", nullptr, nullptr};
    data[4032] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1232_001.png", "", nullptr, nullptr};
    data[4033] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1233_001.png", "", nullptr, nullptr};
    data[4034] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1234_001.png", "pixelart_1234_color_001.png", nullptr, nullptr};
    data[4035] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1235_001.png", "pixelart_1235_color_001.png", nullptr, nullptr};
    data[4036] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1236_001.png", "pixelart_1236_color_001.png", nullptr, nullptr};
    data[4037] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1237_001.png", "pixelart_1237_color_001.png", nullptr, nullptr};
    data[4038] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1238_001.png", "pixelart_1238_color_001.png", nullptr, nullptr};
    data[4039] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1239_001.png", "pixelart_1239_color_001.png", nullptr, nullptr};
    data[4040] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1240_001.png", "", nullptr, nullptr};
    data[4041] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1241_001.png", "", nullptr, nullptr};
    data[4042] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1242_001.png", "", nullptr, nullptr};
    data[4043] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1243_001.png", "", nullptr, nullptr};
    data[4044] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1244_001.png", "", nullptr, nullptr};
    data[4045] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1245_001.png", "", nullptr, nullptr};
    data[4046] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1246_001.png", "pixelart_1246_color_001.png", nullptr, nullptr};
    data[4047] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1247_001.png", "pixelart_1247_color_001.png", nullptr, nullptr};
    data[4048] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1248_001.png", "pixelart_1248_color_001.png", nullptr, nullptr};
    data[4049] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1249_001.png", "pixelart_1249_color_001.png", nullptr, nullptr};
    data[4050] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1250_001.png", "pixelart_1250_color_001.png", nullptr, nullptr};
    data[4051] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1251_001.png", "pixelart_1251_color_001.png", nullptr, nullptr};
    data[4052] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1252_001.png", "pixelart_1252_color_001.png", nullptr, nullptr};
    data[4053] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1253_001.png", "pixelart_1253_color_001.png", nullptr, nullptr};
    data[4054] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1254_001.png", "pixelart_1254_color_001.png", nullptr, nullptr};
    data[4055] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1255_001.png", "pixelart_1255_color_001.png", nullptr, nullptr};
    data[4056] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1256_001.png", "pixelart_1256_color_001.png", nullptr, nullptr};
    data[4057] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1257_001.png", "pixelart_1257_color_001.png", nullptr, nullptr};
    data[4058] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1258_001.png", "pixelart_1258_color_001.png", nullptr, nullptr};
    data[4059] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1259_001.png", "pixelart_1259_color_001.png", nullptr, nullptr};
    data[4060] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1260_001.png", "pixelart_1260_color_001.png", nullptr, nullptr};
    data[4061] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1261_001.png", "pixelart_1261_color_001.png", nullptr, nullptr};
    data[4062] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1262_001.png", "pixelart_1262_color_001.png", nullptr, nullptr};
    data[4063] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1263_001.png", "", nullptr, nullptr};
    data[4064] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1264_001.png", "pixelart_1264_color_001.png", nullptr, nullptr};
    data[4065] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1265_001.png", "pixelart_1265_color_001.png", nullptr, nullptr};
    data[4066] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1266_001.png", "pixelart_1266_color_001.png", nullptr, nullptr};
    data[4067] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1267_001.png", "", nullptr, nullptr};
    data[4068] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1268_001.png", "pixelart_1268_color_001.png", nullptr, nullptr};
    data[4069] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1269_001.png", "", nullptr, nullptr};
    data[4070] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1270_001.png", "pixelart_1270_color_001.png", nullptr, nullptr};
    data[4071] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1271_001.png", "pixelart_1271_color_001.png", nullptr, nullptr};
    data[4072] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1272_001.png", "pixelart_1272_color_001.png", nullptr, nullptr};
    data[4073] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1273_001.png", "pixelart_1273_color_001.png", nullptr, nullptr};
    data[4074] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1274_001.png", "pixelart_1274_color_001.png", nullptr, nullptr};
    data[4075] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1275_001.png", "pixelart_1275_color_001.png", nullptr, nullptr};
    data[4076] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1276_001.png", "pixelart_1276_color_001.png", nullptr, nullptr};
    data[4077] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1277_001.png", "", nullptr, nullptr};
    data[4078] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1278_001.png", "", nullptr, nullptr};
    data[4079] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1279_001.png", "", nullptr, nullptr};
    data[4080] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1280_001.png", "", nullptr, nullptr};
    data[4081] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1281_001.png", "", nullptr, nullptr};
    data[4082] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1282_001.png", "", nullptr, nullptr};
    data[4083] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1283_001.png", "", nullptr, nullptr};
    data[4084] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1284_001.png", "", nullptr, nullptr};
    data[4085] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1285_001.png", "pixelart_1285_color_001.png", nullptr, nullptr};
    data[4086] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1286_001.png", "pixelart_1286_color_001.png", nullptr, nullptr};
    data[4087] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1287_001.png", "pixelart_1287_color_001.png", nullptr, nullptr};
    data[4088] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1288_001.png", "pixelart_1288_color_001.png", nullptr, nullptr};
    data[4089] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1289_001.png", "pixelart_1289_color_001.png", nullptr, nullptr};
    data[4090] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1290_001.png", "pixelart_1290_color_001.png", nullptr, nullptr};
    data[4091] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1291_001.png", "pixelart_1291_color_001.png", nullptr, nullptr};
    data[4092] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1292_001.png", "pixelart_1292_color_001.png", nullptr, nullptr};
    data[4093] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1293_001.png", "pixelart_1293_color_001.png", nullptr, nullptr};
    data[4094] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1294_001.png", "pixelart_1294_color_001.png", nullptr, nullptr};
    data[4095] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1295_001.png", "pixelart_1295_color_001.png", nullptr, nullptr};
    data[4096] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1296_001.png", "pixelart_1296_color_001.png", nullptr, nullptr};
    data[4097] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1297_001.png", "pixelart_1297_color_001.png", nullptr, nullptr};
    data[4098] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1298_001.png", "pixelart_1298_color_001.png", nullptr, nullptr};
    data[4099] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1299_001.png", "pixelart_1299_color_001.png", nullptr, nullptr};
    data[4100] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1300_001.png", "pixelart_1300_color_001.png", nullptr, nullptr};
    data[4101] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1301_001.png", "pixelart_1301_color_001.png", nullptr, nullptr};
    data[4102] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1302_001.png", "pixelart_1302_color_001.png", nullptr, nullptr};
    data[4103] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1303_001.png", "pixelart_1303_color_001.png", nullptr, nullptr};
    data[4104] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1304_001.png", "pixelart_1304_color_001.png", nullptr, nullptr};
    data[4105] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1305_001.png", "pixelart_1305_color_001.png", nullptr, nullptr};
    data[4106] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1306_001.png", "pixelart_1306_color_001.png", nullptr, nullptr};
    data[4107] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1307_001.png", "pixelart_1307_color_001.png", nullptr, nullptr};
    data[4108] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1308_001.png", "pixelart_1308_color_001.png", nullptr, nullptr};
    data[4109] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1309_001.png", "pixelart_1309_color_001.png", nullptr, nullptr};
    data[4110] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1310_001.png", "pixelart_1310_color_001.png", nullptr, nullptr};
    data[4111] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1311_001.png", "pixelart_1311_color_001.png", nullptr, nullptr};
    data[4112] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1312_001.png", "pixelart_1312_color_001.png", nullptr, nullptr};
    data[4113] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1313_001.png", "pixelart_1313_color_001.png", nullptr, nullptr};
    data[4114] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1314_001.png", "pixelart_1314_color_001.png", nullptr, nullptr};
    data[4115] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1315_001.png", "pixelart_1315_color_001.png", nullptr, nullptr};
    data[4116] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1316_001.png", "pixelart_1316_color_001.png", nullptr, nullptr};
    data[4117] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1317_001.png", "pixelart_1317_color_001.png", nullptr, nullptr};
    data[4118] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1318_001.png", "pixelart_1318_color_001.png", nullptr, nullptr};
    data[4119] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1319_001.png", "pixelart_1319_color_001.png", nullptr, nullptr};
    data[4120] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1320_001.png", "pixelart_1320_color_001.png", nullptr, nullptr};
    data[4121] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1321_001.png", "pixelart_1321_color_001.png", nullptr, nullptr};
    data[4122] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1322_001.png", "pixelart_1322_color_001.png", nullptr, nullptr};
    data[4123] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1323_001.png", "pixelart_1323_color_001.png", nullptr, nullptr};
    data[4124] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1324_001.png", "pixelart_1324_color_001.png", nullptr, nullptr};
    data[4125] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1325_001.png", "pixelart_1325_color_001.png", nullptr, nullptr};
    data[4126] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1326_001.png", "pixelart_1326_color_001.png", nullptr, nullptr};
    data[4127] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1327_001.png", "pixelart_1327_color_001.png", nullptr, nullptr};
    data[4128] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1328_001.png", "pixelart_1328_color_001.png", nullptr, nullptr};
    data[4129] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1329_001.png", "pixelart_1329_color_001.png", nullptr, nullptr};
    data[4130] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1330_001.png", "pixelart_1330_color_001.png", nullptr, nullptr};
    data[4131] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1331_001.png", "pixelart_1331_color_001.png", nullptr, nullptr};
    data[4132] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1332_001.png", "pixelart_1332_color_001.png", nullptr, nullptr};
    data[4133] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1333_001.png", "pixelart_1333_color_001.png", nullptr, nullptr};
    data[4134] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1334_001.png", "pixelart_1334_color_001.png", nullptr, nullptr};
    data[4135] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1335_001.png", "pixelart_1335_color_001.png", nullptr, nullptr};
    data[4136] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1336_001.png", "pixelart_1336_color_001.png", nullptr, nullptr};
    data[4137] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1337_001.png", "pixelart_1337_color_001.png", nullptr, nullptr};
    data[4138] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1338_001.png", "pixelart_1338_color_001.png", nullptr, nullptr};
    data[4139] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1339_001.png", "pixelart_1339_color_001.png", nullptr, nullptr};
    data[4140] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1340_001.png", "pixelart_1340_color_001.png", nullptr, nullptr};
    data[4141] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1341_001.png", "pixelart_1341_color_001.png", nullptr, nullptr};
    data[4142] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1342_001.png", "pixelart_1342_color_001.png", nullptr, nullptr};
    data[4143] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1343_001.png", "pixelart_1343_color_001.png", nullptr, nullptr};
    data[4144] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1344_001.png", "pixelart_1344_color_001.png", nullptr, nullptr};
    data[4145] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1345_001.png", "pixelart_1345_color_001.png", nullptr, nullptr};
    data[4146] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1346_001.png", "", nullptr, nullptr};
    data[4147] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1347_001.png", "", nullptr, nullptr};
    data[4148] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1348_001.png", "pixelart_1348_color_001.png", nullptr, nullptr};
    data[4149] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1349_001.png", "pixelart_1349_color_001.png", nullptr, nullptr};
    data[4150] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1350_001.png", "pixelart_1350_color_001.png", nullptr, nullptr};
    data[4151] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1351_001.png", "pixelart_1351_color_001.png", nullptr, nullptr};
    data[4152] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1352_001.png", "", nullptr, nullptr};
    data[4153] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1353_001.png", "", nullptr, nullptr};
    data[4154] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1354_001.png", "pixelart_1354_color_001.png", nullptr, nullptr};
    data[4155] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1355_001.png", "pixelart_1355_color_001.png", nullptr, nullptr};
    data[4156] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1356_001.png", "", nullptr, nullptr};
    data[4157] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1357_001.png", "", nullptr, nullptr};
    data[4158] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1358_001.png", "pixelart_1358_color_001.png", nullptr, nullptr};
    data[4159] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1359_001.png", "pixelart_1359_color_001.png", nullptr, nullptr};
    data[4160] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1360_001.png", "pixelart_1360_color_001.png", nullptr, nullptr};
    data[4161] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1361_001.png", "", nullptr, nullptr};
    data[4162] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1362_001.png", "", nullptr, nullptr};
    data[4163] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1363_001.png", "pixelart_1363_color_001.png", nullptr, nullptr};
    data[4164] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1364_001.png", "pixelart_1364_color_001.png", nullptr, nullptr};
    data[4165] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1365_001.png", "pixelart_1365_color_001.png", nullptr, nullptr};
    data[4166] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1366_001.png", "pixelart_1366_color_001.png", nullptr, nullptr};
    data[4167] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1367_001.png", "pixelart_1367_color_001.png", nullptr, nullptr};
    data[4168] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1368_001.png", "pixelart_1368_color_001.png", nullptr, nullptr};
    data[4169] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1369_001.png", "pixelart_1369_color_001.png", nullptr, nullptr};
    data[4170] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1370_001.png", "pixelart_1370_color_001.png", nullptr, nullptr};
    data[4171] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1371_001.png", "pixelart_1371_color_001.png", nullptr, nullptr};
    data[4172] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1372_001.png", "pixelart_1372_color_001.png", nullptr, nullptr};
    data[4173] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1373_001.png", "", nullptr, nullptr};
    data[4174] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1374_001.png", "pixelart_1374_color_001.png", nullptr, nullptr};
    data[4175] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1375_001.png", "pixelart_1375_color_001.png", nullptr, nullptr};
    data[4176] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1376_001.png", "pixelart_1376_color_001.png", nullptr, nullptr};
    data[4177] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1377_001.png", "pixelart_1377_color_001.png", nullptr, nullptr};
    data[4178] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1378_001.png", "pixelart_1378_color_001.png", nullptr, nullptr};
    data[4179] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1379_001.png", "pixelart_1379_color_001.png", nullptr, nullptr};
    data[4180] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1380_001.png", "pixelart_1380_color_001.png", nullptr, nullptr};
    data[4181] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1381_001.png", "", nullptr, nullptr};
    data[4182] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1382_001.png", "", nullptr, nullptr};
    data[4183] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1383_001.png", "", nullptr, nullptr};
    data[4184] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1384_001.png", "", nullptr, nullptr};
    data[4185] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1385_001.png", "pixelart_1385_color_001.png", nullptr, nullptr};
    data[4186] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1386_001.png", "pixelart_1386_color_001.png", nullptr, nullptr};
    data[4187] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1387_001.png", "pixelart_1387_color_001.png", nullptr, nullptr};
    data[4188] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1388_001.png", "pixelart_1388_color_001.png", nullptr, nullptr};
    data[4189] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1389_001.png", "pixelart_1389_color_001.png", nullptr, nullptr};
    data[4190] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1390_001.png", "pixelart_1390_color_001.png", nullptr, nullptr};
    data[4191] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1391_001.png", "pixelart_1391_color_001.png", nullptr, nullptr};
    data[4192] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1392_001.png", "pixelart_1392_color_001.png", nullptr, nullptr};
    data[4193] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1393_001.png", "pixelart_1393_color_001.png", nullptr, nullptr};
    data[4194] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1394_001.png", "pixelart_1394_color_001.png", nullptr, nullptr};
    data[4195] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1395_001.png", "pixelart_1395_color_001.png", nullptr, nullptr};
    data[4196] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1396_001.png", "pixelart_1396_color_001.png", nullptr, nullptr};
    data[4197] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1397_001.png", "pixelart_1397_color_001.png", nullptr, nullptr};
    data[4198] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1398_001.png", "pixelart_1398_color_001.png", nullptr, nullptr};
    data[4199] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1399_001.png", "pixelart_1399_color_001.png", nullptr, nullptr};
    data[4200] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1400_001.png", "pixelart_1400_color_001.png", nullptr, nullptr};
    data[4201] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1401_001.png", "", nullptr, nullptr};
    data[4202] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1402_001.png", "pixelart_1402_color_001.png", nullptr, nullptr};
    data[4203] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1403_001.png", "pixelart_1403_color_001.png", nullptr, nullptr};
    data[4204] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1404_001.png", "pixelart_1404_color_001.png", nullptr, nullptr};
    data[4205] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1405_001.png", "pixelart_1405_color_001.png", nullptr, nullptr};
    data[4206] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1406_001.png", "pixelart_1406_color_001.png", nullptr, nullptr};
    data[4207] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1407_001.png", "pixelart_1407_color_001.png", nullptr, nullptr};
    data[4208] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1408_001.png", "pixelart_1408_color_001.png", nullptr, nullptr};
    data[4209] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1409_001.png", "pixelart_1409_color_001.png", nullptr, nullptr};
    data[4210] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1410_001.png", "pixelart_1410_color_001.png", nullptr, nullptr};
    data[4211] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1411_001.png", "pixelart_1411_color_001.png", nullptr, nullptr};
    data[4212] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1412_001.png", "pixelart_1412_color_001.png", nullptr, nullptr};
    data[4213] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1413_001.png", "pixelart_1413_color_001.png", nullptr, nullptr};
    data[4214] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1414_001.png", "pixelart_1414_color_001.png", nullptr, nullptr};
    data[4215] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1415_001.png", "pixelart_1415_color_001.png", nullptr, nullptr};
    data[4216] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1416_001.png", "pixelart_1416_color_001.png", nullptr, nullptr};
    data[4217] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1417_001.png", "pixelart_1417_color_001.png", nullptr, nullptr};
    data[4218] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1418_001.png", "pixelart_1418_color_001.png", nullptr, nullptr};
    data[4219] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1419_001.png", "pixelart_1419_color_001.png", nullptr, nullptr};
    data[4220] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1420_001.png", "pixelart_1420_color_001.png", nullptr, nullptr};
    data[4221] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1421_001.png", "pixelart_1421_color_001.png", nullptr, nullptr};
    data[4222] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1422_001.png", "pixelart_1422_color_001.png", nullptr, nullptr};
    data[4223] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1423_001.png", "pixelart_1423_color_001.png", nullptr, nullptr};
    data[4224] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1424_001.png", "pixelart_1424_color_001.png", nullptr, nullptr};
    data[4225] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1425_001.png", "pixelart_1425_color_001.png", nullptr, nullptr};
    data[4226] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1426_001.png", "pixelart_1426_color_001.png", nullptr, nullptr};
    data[4227] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1427_001.png", "pixelart_1427_color_001.png", nullptr, nullptr};
    data[4228] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1428_001.png", "pixelart_1428_color_001.png", nullptr, nullptr};
    data[4229] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1429_001.png", "pixelart_1429_color_001.png", nullptr, nullptr};
    data[4230] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1430_001.png", "pixelart_1430_color_001.png", nullptr, nullptr};
    data[4231] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1431_001.png", "pixelart_1431_color_001.png", nullptr, nullptr};
    data[4232] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1432_001.png", "pixelart_1432_color_001.png", nullptr, nullptr};
    data[4233] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1433_001.png", "pixelart_1433_color_001.png", nullptr, nullptr};
    data[4234] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1434_001.png", "pixelart_1434_color_001.png", nullptr, nullptr};
    data[4235] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1435_001.png", "pixelart_1435_color_001.png", nullptr, nullptr};
    data[4236] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1436_001.png", "pixelart_1436_color_001.png", nullptr, nullptr};
    data[4237] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1437_001.png", "pixelart_1437_color_001.png", nullptr, nullptr};
    data[4238] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1438_001.png", "pixelart_1438_color_001.png", nullptr, nullptr};
    data[4239] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1439_001.png", "pixelart_1439_color_001.png", nullptr, nullptr};
    data[4240] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1440_001.png", "pixelart_1440_color_001.png", nullptr, nullptr};
    data[4241] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1441_001.png", "pixelart_1441_color_001.png", nullptr, nullptr};
    data[4242] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1442_001.png", "pixelart_1442_color_001.png", nullptr, nullptr};
    data[4243] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1443_001.png", "pixelart_1443_color_001.png", nullptr, nullptr};
    data[4244] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1444_001.png", "pixelart_1444_color_001.png", nullptr, nullptr};
    data[4245] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1445_001.png", "pixelart_1445_color_001.png", nullptr, nullptr};
    data[4246] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1446_001.png", "pixelart_1446_color_001.png", nullptr, nullptr};
    data[4247] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1447_001.png", "pixelart_1447_color_001.png", nullptr, nullptr};
    data[4248] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1448_001.png", "pixelart_1448_color_001.png", nullptr, nullptr};
    data[4249] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1449_001.png", "pixelart_1449_color_001.png", nullptr, nullptr};
    data[4250] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1450_001.png", "pixelart_1450_color_001.png", nullptr, nullptr};
    data[4251] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1451_001.png", "pixelart_1451_color_001.png", nullptr, nullptr};
    data[4252] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1452_001.png", "pixelart_1452_color_001.png", nullptr, nullptr};
    data[4253] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1453_001.png", "pixelart_1453_color_001.png", nullptr, nullptr};
    data[4254] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1454_001.png", "pixelart_1454_color_001.png", nullptr, nullptr};
    data[4255] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1455_001.png", "pixelart_1455_color_001.png", nullptr, nullptr};
    data[4256] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1456_001.png", "pixelart_1456_color_001.png", nullptr, nullptr};
    data[4257] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1457_001.png", "pixelart_1457_color_001.png", nullptr, nullptr};
    data[4258] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1458_001.png", "pixelart_1458_color_001.png", nullptr, nullptr};
    data[4259] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1459_001.png", "pixelart_1459_color_001.png", nullptr, nullptr};
    data[4260] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1460_001.png", "pixelart_1460_color_001.png", nullptr, nullptr};
    data[4261] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1461_001.png", "pixelart_1461_color_001.png", nullptr, nullptr};
    data[4262] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1462_001.png", "pixelart_1462_color_001.png", nullptr, nullptr};
    data[4263] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1463_001.png", "pixelart_1463_color_001.png", nullptr, nullptr};
    data[4264] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1464_001.png", "pixelart_1464_color_001.png", nullptr, nullptr};
    data[4265] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1465_001.png", "pixelart_1465_color_001.png", nullptr, nullptr};
    data[4266] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1466_001.png", "pixelart_1466_color_001.png", nullptr, nullptr};
    data[4267] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1467_001.png", "pixelart_1467_color_001.png", nullptr, nullptr};
    data[4268] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1468_001.png", "pixelart_1468_color_001.png", nullptr, nullptr};
    data[4269] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1469_001.png", "pixelart_1469_color_001.png", nullptr, nullptr};
    data[4270] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1470_001.png", "pixelart_1470_color_001.png", nullptr, nullptr};
    data[4271] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1471_001.png", "pixelart_1471_color_001.png", nullptr, nullptr};
    data[4272] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1472_001.png", "pixelart_1472_color_001.png", nullptr, nullptr};
    data[4273] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1473_001.png", "pixelart_1473_color_001.png", nullptr, nullptr};
    data[4274] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1474_001.png", "pixelart_1474_color_001.png", nullptr, nullptr};
    data[4275] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1475_001.png", "pixelart_1475_color_001.png", nullptr, nullptr};
    data[4276] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1476_001.png", "pixelart_1476_color_001.png", nullptr, nullptr};
    data[4277] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1477_001.png", "pixelart_1477_color_001.png", nullptr, nullptr};
    data[4278] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1478_001.png", "pixelart_1478_color_001.png", nullptr, nullptr};
    data[4279] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1479_001.png", "pixelart_1479_color_001.png", nullptr, nullptr};
    data[4280] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1480_001.png", "pixelart_1480_color_001.png", nullptr, nullptr};
    data[4281] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1481_001.png", "pixelart_1481_color_001.png", nullptr, nullptr};
    data[4282] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1482_001.png", "pixelart_1482_color_001.png", nullptr, nullptr};
    data[4283] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1483_001.png", "pixelart_1483_color_001.png", nullptr, nullptr};
    data[4284] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1484_001.png", "pixelart_1484_color_001.png", nullptr, nullptr};
    data[4285] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1485_001.png", "pixelart_1485_color_001.png", nullptr, nullptr};
    data[4286] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1486_001.png", "pixelart_1486_color_001.png", nullptr, nullptr};
    data[4287] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1487_001.png", "pixelart_1487_color_001.png", nullptr, nullptr};
    data[4288] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1488_001.png", "pixelart_1488_color_001.png", nullptr, nullptr};
    data[4289] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1489_001.png", "pixelart_1489_color_001.png", nullptr, nullptr};
    data[4290] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1490_001.png", "pixelart_1490_color_001.png", nullptr, nullptr};
    data[4291] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1491_001.png", "pixelart_1491_color_001.png", nullptr, nullptr};
    data[4292] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1492_001.png", "pixelart_1492_color_001.png", nullptr, nullptr};
    data[4293] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1493_001.png", "pixelart_1493_color_001.png", nullptr, nullptr};
    data[4294] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1494_001.png", "pixelart_1494_color_001.png", nullptr, nullptr};
    data[4295] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1495_001.png", "pixelart_1495_color_001.png", nullptr, nullptr};
    data[4296] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1496_001.png", "pixelart_1496_color_001.png", nullptr, nullptr};
    data[4297] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1497_001.png", "pixelart_1497_color_001.png", nullptr, nullptr};
    data[4298] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1498_001.png", "pixelart_1498_color_001.png", nullptr, nullptr};
    data[4299] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1499_001.png", "pixelart_1499_color_001.png", nullptr, nullptr};
    data[4300] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1500_001.png", "pixelart_1500_color_001.png", nullptr, nullptr};
    data[4301] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1501_001.png", "pixelart_1501_color_001.png", nullptr, nullptr};
    data[4302] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1502_001.png", "pixelart_1502_color_001.png", nullptr, nullptr};
    data[4303] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1503_001.png", "pixelart_1503_color_001.png", nullptr, nullptr};
    data[4304] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1504_001.png", "pixelart_1504_color_001.png", nullptr, nullptr};
    data[4305] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1505_001.png", "pixelart_1505_color_001.png", nullptr, nullptr};
    data[4306] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1506_001.png", "pixelart_1506_color_001.png", nullptr, nullptr};
    data[4307] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1507_001.png", "pixelart_1507_color_001.png", nullptr, nullptr};
    data[4308] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1508_001.png", "pixelart_1508_color_001.png", nullptr, nullptr};
    data[4309] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1509_001.png", "pixelart_1509_color_001.png", nullptr, nullptr};
    data[4310] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1510_001.png", "pixelart_1510_color_001.png", nullptr, nullptr};
    data[4311] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1511_001.png", "pixelart_1511_color_001.png", nullptr, nullptr};
    data[4312] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1512_001.png", "pixelart_1512_color_001.png", nullptr, nullptr};
    data[4313] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1513_001.png", "", nullptr, nullptr};
    data[4314] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1514_001.png", "pixelart_1514_color_001.png", nullptr, nullptr};
    data[4315] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1515_001.png", "pixelart_1515_color_001.png", nullptr, nullptr};
    data[4316] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1516_001.png", "pixelart_1516_color_001.png", nullptr, nullptr};
    data[4317] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1517_001.png", "pixelart_1517_color_001.png", nullptr, nullptr};
    data[4318] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1518_001.png", "pixelart_1518_color_001.png", nullptr, nullptr};
    data[4319] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1519_001.png", "pixelart_1519_color_001.png", nullptr, nullptr};
    data[4320] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1520_001.png", "pixelart_1520_color_001.png", nullptr, nullptr};
    data[4321] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1521_001.png", "pixelart_1521_color_001.png", nullptr, nullptr};
    data[4322] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1522_001.png", "pixelart_1522_color_001.png", nullptr, nullptr};
    data[4323] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1523_001.png", "pixelart_1523_color_001.png", nullptr, nullptr};
    data[4324] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1524_001.png", "pixelart_1524_color_001.png", nullptr, nullptr};
    data[4325] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1525_001.png", "pixelart_1525_color_001.png", nullptr, nullptr};
    data[4326] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1526_001.png", "pixelart_1526_color_001.png", nullptr, nullptr};
    data[4327] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1527_001.png", "pixelart_1527_color_001.png", nullptr, nullptr};
    data[4328] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1528_001.png", "pixelart_1528_color_001.png", nullptr, nullptr};
    data[4329] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1529_001.png", "pixelart_1529_color_001.png", nullptr, nullptr};
    data[4330] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1530_001.png", "pixelart_1530_color_001.png", nullptr, nullptr};
    data[4331] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1531_001.png", "pixelart_1531_color_001.png", nullptr, nullptr};
    data[4332] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1532_001.png", "pixelart_1532_color_001.png", nullptr, nullptr};
    data[4333] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1533_001.png", "pixelart_1533_color_001.png", nullptr, nullptr};
    data[4334] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1534_001.png", "pixelart_1534_color_001.png", nullptr, nullptr};
    data[4335] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1535_001.png", "pixelart_1535_color_001.png", nullptr, nullptr};
    data[4336] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1536_001.png", "pixelart_1536_color_001.png", nullptr, nullptr};
    data[4337] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1537_001.png", "pixelart_1537_color_001.png", nullptr, nullptr};
    data[4338] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1538_001.png", "pixelart_1538_color_001.png", nullptr, nullptr};
    data[4339] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1539_001.png", "pixelart_1539_color_001.png", nullptr, nullptr};
    data[4340] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1540_001.png", "pixelart_1540_color_001.png", nullptr, nullptr};
    data[4341] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1541_001.png", "pixelart_1541_color_001.png", nullptr, nullptr};
    data[4342] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1542_001.png", "pixelart_1542_color_001.png", nullptr, nullptr};
    data[4343] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1543_001.png", "pixelart_1543_color_001.png", nullptr, nullptr};
    data[4344] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1544_001.png", "pixelart_1544_color_001.png", nullptr, nullptr};
    data[4345] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1545_001.png", "pixelart_1545_color_001.png", nullptr, nullptr};
    data[4346] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1546_001.png", "pixelart_1546_color_001.png", nullptr, nullptr};
    data[4347] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1547_001.png", "pixelart_1547_color_001.png", nullptr, nullptr};
    data[4348] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1548_001.png", "pixelart_1548_color_001.png", nullptr, nullptr};
    data[4349] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1549_001.png", "pixelart_1549_color_001.png", nullptr, nullptr};
    data[4350] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1550_001.png", "pixelart_1550_color_001.png", nullptr, nullptr};
    data[4351] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1551_001.png", "pixelart_1551_color_001.png", nullptr, nullptr};
    data[4352] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1552_001.png", "pixelart_1552_color_001.png", nullptr, nullptr};
    data[4353] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1553_001.png", "pixelart_1553_color_001.png", nullptr, nullptr};
    data[4354] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1554_001.png", "pixelart_1554_color_001.png", nullptr, nullptr};
    data[4355] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1555_001.png", "pixelart_1555_color_001.png", nullptr, nullptr};
    data[4356] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1556_001.png", "pixelart_1556_color_001.png", nullptr, nullptr};
    data[4357] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1557_001.png", "pixelart_1557_color_001.png", nullptr, nullptr};
    data[4358] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1558_001.png", "pixelart_1558_color_001.png", nullptr, nullptr};
    data[4359] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1559_001.png", "pixelart_1559_color_001.png", nullptr, nullptr};
    data[4360] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1560_001.png", "pixelart_1560_color_001.png", nullptr, nullptr};
    data[4361] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1561_001.png", "", nullptr, nullptr};
    data[4362] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1562_001.png", "pixelart_1562_color_001.png", nullptr, nullptr};
    data[4363] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1563_001.png", "pixelart_1563_color_001.png", nullptr, nullptr};
    data[4364] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1564_001.png", "pixelart_1564_color_001.png", nullptr, nullptr};
    data[4365] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1565_001.png", "pixelart_1565_color_001.png", nullptr, nullptr};
    data[4366] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1566_001.png", "pixelart_1566_color_001.png", nullptr, nullptr};
    data[4367] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1567_001.png", "pixelart_1567_color_001.png", nullptr, nullptr};
    data[4368] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1568_001.png", "", nullptr, nullptr};
    data[4369] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1569_001.png", "", nullptr, nullptr};
    data[4370] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1570_001.png", "", nullptr, nullptr};
    data[4371] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1571_001.png", "", nullptr, nullptr};
    data[4372] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1572_001.png", "", nullptr, nullptr};
    data[4373] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1573_001.png", "", nullptr, nullptr};
    data[4374] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1574_001.png", "", nullptr, nullptr};
    data[4375] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1575_001.png", "", nullptr, nullptr};
    data[4376] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1576_001.png", "", nullptr, nullptr};
    data[4377] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1577_001.png", "", nullptr, nullptr};
    data[4378] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1578_001.png", "", nullptr, nullptr};
    data[4379] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1579_001.png", "", nullptr, nullptr};
    data[4380] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1580_001.png", "", nullptr, nullptr};
    data[4381] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1581_001.png", "", nullptr, nullptr};
    data[4382] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1582_001.png", "", nullptr, nullptr};
    data[4383] = {GameObjectType::Decoration, false, false, false, false, false, -1, "pixelart_1583_001.png", "", nullptr, nullptr};
    data[4384] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1584_001.png", "pixelart_1584_color_001.png", nullptr, nullptr};
    data[4385] = {GameObjectType::Decoration, false, false, false, false, false, 2, "pixelart_1585_001.png", "pixelart_1585_color_001.png", nullptr, nullptr};
    data[4386] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1586_001.png", "pixelart_1586_color_001.png", nullptr, nullptr};
    data[4387] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1587_001.png", "pixelart_1587_color_001.png", nullptr, nullptr};
    data[4388] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1588_001.png", "pixelart_1588_color_001.png", nullptr, nullptr};
    data[4389] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1589_001.png", "pixelart_1589_color_001.png", nullptr, nullptr};
    data[4390] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1590_001.png", "pixelart_1590_color_001.png", nullptr, nullptr};
    data[4391] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1591_001.png", "pixelart_1591_color_001.png", nullptr, nullptr};
    data[4392] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1592_001.png", "pixelart_1592_color_001.png", nullptr, nullptr};
    data[4393] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1593_001.png", "pixelart_1593_color_001.png", nullptr, nullptr};
    data[4394] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1594_001.png", "pixelart_1594_color_001.png", nullptr, nullptr};
    data[4395] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1595_001.png", "pixelart_1595_color_001.png", nullptr, nullptr};
    data[4396] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1596_001.png", "pixelart_1596_color_001.png", nullptr, nullptr};
    data[4397] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1597_001.png", "pixelart_1597_color_001.png", nullptr, nullptr};
    data[4398] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1598_001.png", "pixelart_1598_color_001.png", nullptr, nullptr};
    data[4399] = {GameObjectType::Solid, false, false, false, false, false, 2, "pixelart_1599_001.png", "pixelart_1599_color_001.png", nullptr, nullptr};
    data[4401] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_001_001.png", "pixelitem_001_color_001.png", nullptr, nullptr};
    data[4402] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_002_001.png", "pixelitem_002_color_001.png", nullptr, nullptr};
    data[4403] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_003_001.png", "pixelitem_003_color_001.png", nullptr, nullptr};
    data[4404] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_004_001.png", "pixelitem_004_color_001.png", nullptr, nullptr};
    data[4405] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_005_001.png", "pixelitem_005_color_001.png", nullptr, nullptr};
    data[4406] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_006_001.png", "pixelitem_006_color_001.png", nullptr, nullptr};
    data[4407] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_007_001.png", "pixelitem_007_color_001.png", nullptr, nullptr};
    data[4408] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_008_001.png", "pixelitem_008_color_001.png", nullptr, nullptr};
    data[4409] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_009_001.png", "pixelitem_009_color_001.png", nullptr, nullptr};
    data[4410] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_010_001.png", "pixelitem_010_color_001.png", nullptr, nullptr};
    data[4411] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_011_001.png", "pixelitem_011_color_001.png", nullptr, nullptr};
    data[4412] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_012_001.png", "pixelitem_012_color_001.png", nullptr, nullptr};
    data[4413] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_013_001.png", "pixelitem_013_color_001.png", nullptr, nullptr};
    data[4414] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_014_001.png", "pixelitem_014_color_001.png", nullptr, nullptr};
    data[4415] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_015_001.png", "pixelitem_015_color_001.png", nullptr, nullptr};
    data[4416] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_016_001.png", "pixelitem_016_color_001.png", nullptr, nullptr};
    data[4417] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_017_001.png", "pixelitem_017_color_001.png", nullptr, nullptr};
    data[4418] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_018_001.png", "pixelitem_018_color_001.png", nullptr, nullptr};
    data[4419] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_019_001.png", "pixelitem_019_color_001.png", nullptr, nullptr};
    data[4420] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_020_001.png", "pixelitem_020_color_001.png", nullptr, nullptr};
    data[4421] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_021_001.png", "pixelitem_021_color_001.png", nullptr, nullptr};
    data[4422] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_022_001.png", "pixelitem_022_color_001.png", nullptr, nullptr};
    data[4423] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_023_001.png", "pixelitem_023_color_001.png", nullptr, nullptr};
    data[4424] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_024_001.png", "pixelitem_024_color_001.png", nullptr, nullptr};
    data[4425] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_025_001.png", "pixelitem_025_color_001.png", nullptr, nullptr};
    data[4426] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_026_001.png", "pixelitem_026_color_001.png", nullptr, nullptr};
    data[4427] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_027_001.png", "pixelitem_027_color_001.png", nullptr, nullptr};
    data[4428] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_028_001.png", "pixelitem_028_color_001.png", nullptr, nullptr};
    data[4429] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_029_001.png", "pixelitem_029_color_001.png", nullptr, nullptr};
    data[4430] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_030_001.png", "pixelitem_030_color_001.png", nullptr, nullptr};
    data[4431] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_031_001.png", "pixelitem_031_color_001.png", nullptr, nullptr};
    data[4432] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_032_001.png", "pixelitem_032_color_001.png", nullptr, nullptr};
    data[4433] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_033_001.png", "pixelitem_033_color_001.png", nullptr, nullptr};
    data[4434] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_034_001.png", "pixelitem_034_color_001.png", nullptr, nullptr};
    data[4435] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_035_001.png", "pixelitem_035_color_001.png", nullptr, nullptr};
    data[4436] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_036_001.png", "pixelitem_036_color_001.png", nullptr, nullptr};
    data[4437] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_037_001.png", "pixelitem_037_color_001.png", nullptr, nullptr};
    data[4438] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_038_001.png", "pixelitem_038_color_001.png", nullptr, nullptr};
    data[4439] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_039_001.png", "pixelitem_039_color_001.png", nullptr, nullptr};
    data[4440] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_040_001.png", "pixelitem_040_color_001.png", nullptr, nullptr};
    data[4441] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_041_001.png", "pixelitem_041_color_001.png", nullptr, nullptr};
    data[4442] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_042_001.png", "pixelitem_042_color_001.png", nullptr, nullptr};
    data[4443] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_043_001.png", "pixelitem_043_color_001.png", nullptr, nullptr};
    data[4444] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_044_001.png", "pixelitem_044_color_001.png", nullptr, nullptr};
    data[4445] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_045_001.png", "pixelitem_045_color_001.png", nullptr, nullptr};
    data[4446] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_046_001.png", "pixelitem_046_color_001.png", nullptr, nullptr};
    data[4447] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_047_001.png", "pixelitem_047_color_001.png", nullptr, nullptr};
    data[4448] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_048_001.png", "pixelitem_048_color_001.png", nullptr, nullptr};
    data[4449] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_049_001.png", "pixelitem_049_color_001.png", nullptr, nullptr};
    data[4450] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_050_001.png", "pixelitem_050_color_001.png", nullptr, nullptr};
    data[4451] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_051_001.png", "pixelitem_051_color_001.png", nullptr, nullptr};
    data[4452] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_052_001.png", "pixelitem_052_color_001.png", nullptr, nullptr};
    data[4453] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_053_001.png", "pixelitem_053_color_001.png", nullptr, nullptr};
    data[4454] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_054_001.png", "pixelitem_054_color_001.png", nullptr, nullptr};
    data[4455] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_055_001.png", "pixelitem_055_color_001.png", nullptr, nullptr};
    data[4456] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_056_001.png", "pixelitem_056_color_001.png", nullptr, nullptr};
    data[4457] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_057_001.png", "pixelitem_057_color_001.png", nullptr, nullptr};
    data[4458] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_058_001.png", "pixelitem_058_color_001.png", nullptr, nullptr};
    data[4459] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_059_001.png", "pixelitem_059_color_001.png", nullptr, nullptr};
    data[4460] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_060_001.png", "pixelitem_060_color_001.png", nullptr, nullptr};
    data[4461] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_061_001.png", "pixelitem_061_color_001.png", nullptr, nullptr};
    data[4462] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_062_001.png", "pixelitem_062_color_001.png", nullptr, nullptr};
    data[4463] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_063_001.png", "pixelitem_063_color_001.png", nullptr, nullptr};
    data[4464] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_064_001.png", "pixelitem_064_color_001.png", nullptr, nullptr};
    data[4465] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_065_001.png", "pixelitem_065_color_001.png", nullptr, nullptr};
    data[4466] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_066_001.png", "pixelitem_066_color_001.png", nullptr, nullptr};
    data[4467] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_067_001.png", "pixelitem_067_color_001.png", nullptr, nullptr};
    data[4468] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_068_001.png", "pixelitem_068_color_001.png", nullptr, nullptr};
    data[4469] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_069_001.png", "pixelitem_069_color_001.png", nullptr, nullptr};
    data[4470] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_070_001.png", "pixelitem_070_color_001.png", nullptr, nullptr};
    data[4471] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_071_001.png", "pixelitem_071_color_001.png", nullptr, nullptr};
    data[4472] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_072_001.png", "pixelitem_072_color_001.png", nullptr, nullptr};
    data[4473] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_073_001.png", "pixelitem_073_color_001.png", nullptr, nullptr};
    data[4474] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_074_001.png", "pixelitem_074_color_001.png", nullptr, nullptr};
    data[4475] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_075_001.png", "pixelitem_075_color_001.png", nullptr, nullptr};
    data[4476] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_076_001.png", "pixelitem_076_color_001.png", nullptr, nullptr};
    data[4477] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_077_001.png", "pixelitem_077_color_001.png", nullptr, nullptr};
    data[4478] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_078_001.png", "pixelitem_078_color_001.png", nullptr, nullptr};
    data[4479] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_079_001.png", "pixelitem_079_color_001.png", nullptr, nullptr};
    data[4480] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_080_001.png", "pixelitem_080_color_001.png", nullptr, nullptr};
    data[4481] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_081_001.png", "pixelitem_081_color_001.png", nullptr, nullptr};
    data[4482] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_082_001.png", "pixelitem_082_color_001.png", nullptr, nullptr};
    data[4483] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_083_001.png", "pixelitem_083_color_001.png", nullptr, nullptr};
    data[4484] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_084_001.png", "pixelitem_084_color_001.png", nullptr, nullptr};
    data[4485] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_085_001.png", "pixelitem_085_color_001.png", nullptr, nullptr};
    data[4486] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_086_001.png", "pixelitem_086_color_001.png", nullptr, nullptr};
    data[4487] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_087_001.png", "pixelitem_087_color_001.png", nullptr, nullptr};
    data[4488] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_088_001.png", "pixelitem_088_color_001.png", nullptr, nullptr};
    data[4489] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_089_001.png", "pixelitem_089_color_001.png", nullptr, nullptr};
    data[4490] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_090_001.png", "pixelitem_090_color_001.png", nullptr, nullptr};
    data[4491] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_091_001.png", "pixelitem_091_color_001.png", nullptr, nullptr};
    data[4492] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_092_001.png", "pixelitem_092_color_001.png", nullptr, nullptr};
    data[4493] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_093_001.png", "pixelitem_093_color_001.png", nullptr, nullptr};
    data[4494] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_094_001.png", "pixelitem_094_color_001.png", nullptr, nullptr};
    data[4495] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_095_001.png", "pixelitem_095_color_001.png", nullptr, nullptr};
    data[4496] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_096_001.png", "pixelitem_096_color_001.png", nullptr, nullptr};
    data[4497] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_097_001.png", "pixelitem_097_color_001.png", nullptr, nullptr};
    data[4498] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_098_001.png", "pixelitem_098_color_001.png", nullptr, nullptr};
    data[4499] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_099_001.png", "pixelitem_099_color_001.png", nullptr, nullptr};
    data[4500] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_100_001.png", "pixelitem_100_color_001.png", nullptr, nullptr};
    data[4501] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_101_001.png", "pixelitem_101_color_001.png", nullptr, nullptr};
    data[4502] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_102_001.png", "pixelitem_102_color_001.png", nullptr, nullptr};
    data[4503] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_103_001.png", "pixelitem_103_color_001.png", nullptr, nullptr};
    data[4504] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_104_001.png", "pixelitem_104_color_001.png", nullptr, nullptr};
    data[4505] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_105_001.png", "pixelitem_105_color_001.png", nullptr, nullptr};
    data[4506] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_106_001.png", "pixelitem_106_color_001.png", nullptr, nullptr};
    data[4507] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_107_001.png", "pixelitem_107_color_001.png", nullptr, nullptr};
    data[4508] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_108_001.png", "pixelitem_108_color_001.png", nullptr, nullptr};
    data[4509] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_109_001.png", "pixelitem_109_color_001.png", nullptr, nullptr};
    data[4510] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_110_001.png", "pixelitem_110_color_001.png", nullptr, nullptr};
    data[4511] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_111_001.png", "pixelitem_111_color_001.png", nullptr, nullptr};
    data[4512] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_112_001.png", "pixelitem_112_color_001.png", nullptr, nullptr};
    data[4513] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_113_001.png", "pixelitem_113_color_001.png", nullptr, nullptr};
    data[4514] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_114_001.png", "pixelitem_114_color_001.png", nullptr, nullptr};
    data[4515] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_115_001.png", "pixelitem_115_color_001.png", nullptr, nullptr};
    data[4516] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_116_001.png", "pixelitem_116_color_001.png", nullptr, nullptr};
    data[4517] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_117_001.png", "pixelitem_117_color_001.png", nullptr, nullptr};
    data[4518] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_118_001.png", "pixelitem_118_color_001.png", nullptr, nullptr};
    data[4519] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_119_001.png", "pixelitem_119_color_001.png", nullptr, nullptr};
    data[4520] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_120_001.png", "pixelitem_120_color_001.png", nullptr, nullptr};
    data[4521] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_121_001.png", "pixelitem_121_color_001.png", nullptr, nullptr};
    data[4522] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_122_001.png", "pixelitem_122_color_001.png", nullptr, nullptr};
    data[4523] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_123_001.png", "pixelitem_123_color_001.png", nullptr, nullptr};
    data[4524] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_124_001.png", "pixelitem_124_color_001.png", nullptr, nullptr};
    data[4525] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_125_001.png", "pixelitem_125_color_001.png", nullptr, nullptr};
    data[4526] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_126_001.png", "pixelitem_126_color_001.png", nullptr, nullptr};
    data[4527] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_127_001.png", "pixelitem_127_color_001.png", nullptr, nullptr};
    data[4528] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_128_001.png", "pixelitem_128_color_001.png", nullptr, nullptr};
    data[4529] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_129_001.png", "pixelitem_129_color_001.png", nullptr, nullptr};
    data[4530] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_130_001.png", "pixelitem_130_color_001.png", nullptr, nullptr};
    data[4531] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_131_001.png", "pixelitem_131_color_001.png", nullptr, nullptr};
    data[4532] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_132_001.png", "pixelitem_132_color_001.png", nullptr, nullptr};
    data[4533] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_133_001.png", "pixelitem_133_color_001.png", nullptr, nullptr};
    data[4534] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_134_001.png", "pixelitem_134_color_001.png", nullptr, nullptr};
    data[4535] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_135_001.png", "pixelitem_135_color_001.png", nullptr, nullptr};
    data[4536] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_136_001.png", "pixelitem_136_color_001.png", nullptr, nullptr};
    data[4537] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_137_001.png", "pixelitem_137_color_001.png", nullptr, nullptr};
    data[4538] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_138_001.png", "pixelitem_138_color_001.png", nullptr, nullptr};
    data[4539] = {GameObjectType::Collectible, false, false, false, true, false, 2, "pixelitem_139_001.png", "pixelitem_139_color_001.png", nullptr, nullptr};

    for (auto& [id, data] : OptimizedLoading::s_baseObjectData) {
        data.frame = CCSpriteFrameCache::get()->spriteFrameByName(data.frameName.c_str());
        if (!data.colorSpriteFrameName.empty()) {
            data.colorSpriteFrame = CCSpriteFrameCache::get()->spriteFrameByName(data.colorSpriteFrameName.c_str());
        }
    }

    /*for (const auto& [k, v] : m_allKeys) {
        auto& objData = data[k];
        objData.frame = CCSpriteFrameCache::get()->spriteFrameByName(v.c_str());
        objData.frameName = v;
    }*/

    /*StringBuffer<> buffer{};

    for (const auto& [k, v] : OptimizedLoading::s_baseObjectData) {
        #define TypeStr(type) \
            case GameObjectType::type:\
            objectTypeStr = #type; \
            break;

        std::string objectTypeStr;
        switch (v.objectType) {
            TypeStr(Solid)
            TypeStr(Hazard)
            TypeStr(InverseGravityPortal)
            TypeStr(NormalGravityPortal)
            TypeStr(ShipPortal)
            TypeStr(CubePortal)
            TypeStr(Decoration)
            TypeStr(YellowJumpPad)
            TypeStr(PinkJumpPad)
            TypeStr(GravityPad)
            TypeStr(YellowJumpRing)
            TypeStr(PinkJumpRing)
            TypeStr(GravityRing)
            TypeStr(InverseMirrorPortal)
            TypeStr(NormalMirrorPortal)
            TypeStr(BallPortal)
            TypeStr(RegularSizePortal)
            TypeStr(MiniSizePortal)
            TypeStr(UfoPortal)
            TypeStr(Modifier)
            TypeStr(Breakable)
            TypeStr(SecretCoin)
            TypeStr(DualPortal)
            TypeStr(SoloPortal)
            TypeStr(Slope)
            TypeStr(WavePortal)
            TypeStr(RobotPortal)
            TypeStr(TeleportPortal)
            TypeStr(GreenRing)
            TypeStr(Collectible)
            TypeStr(UserCoin)
            TypeStr(DropRing)
            TypeStr(SpiderPortal)
            TypeStr(RedJumpPad)
            TypeStr(RedJumpRing)
            TypeStr(CustomRing)
            TypeStr(DashRing)
            TypeStr(GravityDashRing)
            TypeStr(CollisionObject)
            TypeStr(Special)
            TypeStr(SwingPortal)
            TypeStr(GravityTogglePortal)
            TypeStr(SpiderOrb)
            TypeStr(SpiderPad)
            TypeStr(EnterEffectObject)
            TypeStr(TeleportOrb)
            TypeStr(AnimatedHazard)
        }

        buffer.append("data[{}] = {{GameObjectType::{}, {}, {}, {}, {}, {}, {}, \"{}\", \"{}\", nullptr, nullptr}};\n", k, objectTypeStr, v.fixedZLayer, v.isInvisible, v.isInvisibleBlock, v.particleUseObjectColor, v.dontDraw, v.defaultColorChannel, v.frameName, v.colorSpriteFrameName);
    }

    (void) utils::file::writeString(dirs::getGameDir() / "objData.txt", buffer.str());*/

    return true;
}

const char* OLObjectToolbox::intKeyToFrame(int key) {
    return OptimizedLoading::s_baseObjectData[key].frameName.c_str();
}

void OLLevelEditorLayer::createObjectsFromSetup(std::string& setup) {
    auto timestamp = Timestamp("LevelEditorLayer::createObjectsFromSetup");
    if (setup == " " || setup.empty()) return;

    auto imagePlus = tinker::utils::mod::getMod<"prevter.imageplus">();
    Hook* spriteHook = nullptr;
    bool wasDisabled = false;

    if (imagePlus) {
        for (auto hook : imagePlus->getHooks()) {
            if (hook->getDisplayName() == "cocos2d::CCSprite::initWithTexture") {
                spriteHook = hook;
                wasDisabled = !spriteHook->isEnabled();
                (void) spriteHook->disable();
                break;
            }
        }
    }

    auto objects = utils::string::splitView(setup, ";");

    timestamp.snapshot("load settings started");

    m_levelSettings = OptimizedLoading::createSettings(OptimizedLoading::splitStringToMap(objects[0], ','));
    m_levelSettings->m_level = m_level;
    m_levelSettings->retain();

    loadLevelSettings();

    timestamp.snapshot("load font started");

    GameManager::get()->loadFont(m_levelSettings->m_fontIndex);

    if (objects.size() > 1) {

        struct WorkerData {
            std::vector<std::pair<GameObject*, OptimizedLoading::RemainingObjectData>> objects;
        };

        timestamp.snapshot("setup threads");

        auto threadCount = std::min(
            std::max(1u, std::thread::hardware_concurrency()),
            static_cast<unsigned int>(objects.size())
        );

        std::vector<WorkerData> workers(threadCount);

        auto chunkSize = (objects.size() + threadCount - 1) / threadCount;

        std::vector<arc::BlockingTaskHandle<void>> handles;
        handles.reserve(threadCount);

        for (int t = 0; t < threadCount; ++t) {
            auto begin = t * chunkSize;
            auto end = std::min(begin + chunkSize, objects.size());

            handles.emplace_back(
                async::runtime().spawnBlocking<void>([&, t, begin, end] {
                    log::debug("Worker {} started", t);

                    std::vector<std::string> values(606);
                    std::vector<void*> exists(606);
                    std::vector<int> populated;
                    populated.reserve(64);

                    for (size_t i = begin; i < end; i++) {
                        if (i == 0) continue;

                        auto str = objects[i];

                        if (str.empty() || str.find(',') == std::string_view::npos) {
                            continue;
                        }

                        bool isKey = true;
                        int key = 0;

                        OptimizedLoading::RemainingObjectData data{};

                        for (auto s : asp::iter::split(str, ",")) {
                            if (isKey) {
                                key = numFromString<int>(s).unwrapOrDefault();
                            }
                            else if (key > 0 && key < 606) {

                                if (!exists[key]) {
                                    populated.push_back(key);
                                }

                                switch (key) {
                                    case 2: {
                                        data.posX = numFromString<float>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 3: {
                                        data.posY = numFromString<float>(s).unwrapOrDefault() + 90.f;
                                        break;
                                    }
                                    case 6: {
                                        data.rotation = numFromString<float>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 19: {
                                        data.legacyColorID = numFromString<int>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 21: {
                                        data.mainColorID = numFromString<int>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 22: {
                                        data.detailColorID = numFromString<int>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 31: {
                                        data.textObjectStr = s;
                                        break;
                                    }
                                    case 32: {
                                        data.scale = numFromString<float>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 41: {
                                        data.property41 = numFromString<int>(s).unwrapOrDefault() != 0;
                                        break;
                                    }
                                    case 42: {
                                        data.property42 = numFromString<int>(s).unwrapOrDefault() != 0;
                                        break;
                                    }
                                    case 43: {
                                        data.baseHSV = OptimizedLoading::hsvFromString(s, 'a');
                                        break;
                                    }
                                    case 44: {
                                        data.detailHSV = OptimizedLoading::hsvFromString(s, 'a');
                                        break;
                                    }
                                    case 128: {
                                        data.scaleX = numFromString<float>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 129: {
                                        data.scaleY = numFromString<float>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 131: {
                                        data.rotationX = numFromString<float>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 132: {
                                        data.rotationY = numFromString<float>(s).unwrapOrDefault();
                                        break;
                                    }
                                    case 274: {
                                        data.groupParentString = s;
                                        break;
                                    }
                                    case 488: {
                                        data.kerning = numFromString<int>(s).unwrapOrDefault();
                                        break;
                                    }
                                    default: break;
                                }

                                values[key] = s;
                                exists[key] = this;
                            }

                            isKey = !isKey;
                        }

                        auto& worker = workers[t];

                        int id = numFromString<int>(values[1]).unwrapOrDefault();
                        std::unordered_set<int> brokenIDs = {
                            914
                        };

                        // temporarily skip broken objects
                        if (brokenIDs.contains(id)) {
                            for (auto key : populated) {
                                exists[key] = nullptr;
                            }
                            populated.clear();
                            continue;
                        }

                        auto object = OptimizedLoading::objectFromVector(values, exists, false);
                        if (!object) {
                            for (auto key : populated) {
                                exists[key] = nullptr;
                            }
                            populated.clear();
                            continue;
                        }

                        if (object->m_objectID == 31) {
                            data.startPosString = str;
                        }

                        worker.objects.push_back({object, std::move(data)});

                        for (auto key : populated) {
                            exists[key] = nullptr;
                        }
                        populated.clear();
                    }

                    log::debug("Worker {} finished", t);
                })
            );
        }

        timestamp.snapshot("threads started");

        for (auto& handle : handles) {
            handle.blockOn();
        }

        timestamp.snapshot("threads finished");

        for (auto& worker : workers) {
            for (auto& pair : worker.objects) {
                auto object = pair.first;
                //log::info("object: {}", object->m_objectID);

                auto& data = pair.second;
                OptimizedLoading::finishObjectSetup(object, data, this);

                bool place = object->m_objectID == 1329 ? m_coinCount < 3 : object->m_objectID != 142;
                if (!place) continue;

                object->setVisible(false);
                addToSection(object);
                addSpecial(object);

                if (object->m_objectID == 31 && data.startPosString) {
                    static_cast<StartPosObject*>(object)->m_startSettings = OptimizedLoading::createSettings(OptimizedLoading::splitStringToMap(data.startPosString.value(), ','));
                }
            }
        }

        timestamp.snapshot("creating objects finished");
    }

    setup.clear();

    if (spriteHook && !wasDisabled) {
        (void) spriteHook->enable();
    }
}

void OLAdvancedFollowEditObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    AdvancedFollowTriggerObject::customObjectSetup(values, exists);
    m_modX = FloatProperty(566);
    m_modXVariance = FloatProperty(567);
    m_modY = FloatProperty(568);
    m_modYVariance = FloatProperty(569);
    m_redirectDirection = BoolProperty(570);
    m_targetControlID = BoolProperty(535);
}

void OLAdvancedFollowTriggerObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_centerGroupID = GroupProperty(71);
    m_targetPlayer1 = BoolProperty(138);
    m_targetPlayer2 = BoolProperty(200);
    m_followCPP = BoolProperty(201);
    m_delay = FloatProperty(292);
    m_delayVariance = FloatProperty(293);
    m_maxSpeed = FloatProperty(298);
    m_maxSpeedVariance = FloatProperty(299);
    m_friction = FloatProperty(558);
    m_frictionVariance = FloatProperty(559);
    m_xOnly = BoolProperty(306);
    m_yOnly = BoolProperty(307);
    m_maxRange = FloatProperty(308);
    m_maxRangeVariance = FloatProperty(309);
    m_property310 = FloatProperty(310);
    m_property311 = FloatProperty(311);
    m_acceleration = FloatProperty(334);
    m_accelerationVariance = FloatProperty(335);
    m_property312 = FloatProperty(312);
    m_property313 = FloatProperty(313);
    m_property314 = FloatProperty(314);
    m_property315 = FloatProperty(315);
    m_steerForce = FloatProperty(316);
    m_steerForceVariance = FloatProperty(317);
    m_steerForceLowEnabled = BoolProperty(337);
    m_steerForceLow = FloatProperty(318);
    m_steerForceLowVariance = FloatProperty(319);
    m_steerForceHighEnabled = BoolProperty(338);
    m_steerForceHigh = FloatProperty(320);
    m_steerFroceHighVariance = FloatProperty(321);
    m_speedRangeLow = FloatProperty(322);
    m_speedRangeLowVariance = FloatProperty(323);
    m_speedRangeHigh = FloatProperty(324);
    m_speedRangeHighVariance = FloatProperty(325);
    m_startSpeed = FloatProperty(300);
    m_startSpeedVariance = FloatProperty(301);
    m_startSpeedReference = IntProperty(560);
    m_startDirection = FloatProperty(563);
    m_startDirectionVariance = FloatProperty(564);
    m_startDirectionReference = IntProperty(565);
    m_breakForce = FloatProperty(326);
    m_breakForceVariance = FloatProperty(327);
    m_breakAngle = FloatProperty(328);
    m_breakAngleVariance = FloatProperty(329);
    m_breakSteerForce = FloatProperty(330);
    m_breakSteerForceVariance = FloatProperty(331);
    m_breakSteerSpeedLimit = FloatProperty(332);
    m_breakSteerSpeedLimitVariance = FloatProperty(333);
    m_targetDirection = BoolProperty(305);
    m_ignoreDisabled = BoolProperty(336);
    m_rotateDirection = BoolProperty(339);
    m_rotationOffset = FloatProperty(340);
    m_nearAcceleration = FloatProperty(357);
    m_nearAccelerationVariance = FloatProperty(358);
    m_nearDistance = FloatProperty(359);
    m_nearDistanceVariance = FloatProperty(360);
    m_nearFriction = FloatProperty(561);
    m_nearFrictionVariance = FloatProperty(562);
    m_easing = FloatProperty(361);
    m_easingVariance = FloatProperty(362);
    m_rotateEasing = FloatProperty(363);
    m_rotateDeadZ = FloatProperty(364);
    m_priority = IntProperty(365);
    m_maxRangeReference = IntProperty(366);
    m_followMode = IntProperty(367);
    m_exclusive = BoolProperty(571);
    m_startMode = IntProperty(572);
}

void OLArtTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_artIndex = IntProperty(533);
}

void OLAudioLineGuideGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_beatsPerMinute = IntProperty(498);
    m_beatsPerBar = IntProperty(501);
    m_speed = EnumProperty(Speed, 499);
    m_disabled = BoolProperty(500);
    m_duration = FloatProperty(10);
}

void OLCameraTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    switch (m_objectID) {
        case 1914: {
            m_easingRate = EasingRateProperty(85);
            m_duration = FloatProperty(10);
            m_easingType = EnumProperty(EasingType, 30);
            m_centerGroupID = GroupProperty(71);
            m_moveTargetMode = EnumProperty(MoveTargetType, 101);
            m_exitStatic = BoolProperty(110);
            m_followObject = BoolProperty(212);
            m_followEasing = FloatProperty(213);
            m_smoothVelocity = BoolProperty(453);
            m_velocityModifier = FloatProperty(454);
            m_exitInstant = BoolProperty(465);
            break;
        }
        case 1916: {
            m_easingRate = EasingRateProperty(85);
            m_moveOffset = PointProperty(28, 29);
            m_duration = FloatProperty(10);
            m_easingType = EnumProperty(EasingType, 30);
            m_moveTargetMode = EnumProperty(MoveTargetType, 101);
            break;
        }
        case 2015: {
            m_easingRate = EasingRateProperty(85);
            m_duration = FloatProperty(10);
            m_easingType = EnumProperty(EasingType, 30);
            m_rotationDegrees = FloatProperty(68);
            m_lockObjectRotation = BoolProperty(70);
            m_isDirectionFollowSnap360 = BoolProperty(394);
            break;
        }
        case 2016: {
            m_zoomValue = FloatProperty(371);
            m_moveOffset = PointProperty(28, 29);
            m_previewOpacity = FloatProperty(506);
            break;
        }
        case 2062: {
            m_targetGroupID = GroupProperty(51);
            m_edgeDirection = IntProperty(164);
            break;
        }
    }
}

void OLCheckpointGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_centerGroupID = GroupProperty(71);
    m_respawnID = IntProperty(448);
    m_preSpawnID = IntProperty(604);
    m_targetPlayer1 = BoolProperty(138);
}

void OLCountTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    if (m_objectID == 1611) {
        m_itemID = IntProperty(80);
        m_targetGroupID = GroupProperty(51);
        m_pickupCount = IntProperty(77);
        m_activateGroup = BoolProperty(56);
        m_multiActivate = BoolProperty(104);
    }
    else if (m_objectID == 1811) {
        m_itemID = IntProperty(80);
        m_targetGroupID = GroupProperty(51);
        m_pickupCount = IntProperty(77);
        m_pickupTriggerMode = IntProperty(88);
        m_activateGroup = BoolProperty(56);
    }
    else if (m_objectID == 1817) {
        m_itemID = IntProperty(80);
        m_pickupCount = IntProperty(77);
        m_isOverride = BoolProperty(139);
        m_pickupTriggerMultiplier = FloatProperty(449);
        m_pickupTriggerMode = IntProperty(88);
    }
}

void OLDashRingObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    RingObject::customObjectSetup(values, exists);
    m_dashSpeed = std::clamp(FloatProperty(586), -10000.f, 10000.f);
    m_endBoost = std::clamp(FloatProperty(588), -10000.f, 10000.f);
    m_allowCollide = BoolProperty(587);
    m_stopSlide = BoolProperty(589);
    m_maxDuration = FloatProperty(590);
}

void OLEffectGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EnhancedGameObject::customObjectSetup(values, exists);
    if (!m_isTouchTriggered) {
        m_isTouchTriggered = BoolProperty(11);
    }

    m_hasCenterEffect = BoolProperty(369);
    m_isSpawnTriggered = BoolProperty(62);
    m_isMultiTriggered = BoolProperty(87);
    m_isSinglePTouch = BoolProperty(284);
    m_shouldPreview = BoolProperty(13);
    m_ordValue = IntProperty(115);
    m_channelValue = IntProperty(170);
    m_isReverse = BoolProperty(117);
    m_controlID = IntProperty(534);
    m_ignoreGroupParent = BoolProperty(280);
    m_ignoreLinkedObjects = BoolProperty(281);

    if (m_objectType == GameObjectType::Collectible) {
        m_targetGroupID = GroupProperty(51);
        m_subtractCount = BoolProperty(78);
        m_collectibleIsPickupItem = BoolProperty(381);
        m_collectibleIsToggleTrigger = BoolProperty(382);
        m_collectiblePoints = IntProperty(383);
        m_collectibleParticleID = IntProperty(440);
        m_hasNoAnimation = BoolProperty(463);
        auto val = IntProperty(79);
        m_collectibleIsPickupItem = val == 1;
        m_collectibleIsToggleTrigger = val == 2;
        m_itemID = IntProperty(80);
        m_activateGroup = BoolProperty(56);
    }

    if (m_objectID == 12 || m_objectID == 13 || m_objectID == 47 ||
            m_objectID == 111 || m_objectID == 286 || m_objectID == 287 ||
            m_objectID == 660 || m_objectID == 745 || m_objectID == 1331 ||
            m_objectID == 1933 || m_objectID == 2925) {
        m_cameraIsFreeMode = BoolProperty(111);
        m_cameraEditCameraSettings = BoolProperty(112);
        m_cameraEasingValue = FloatProperty(113);
        m_cameraPaddingValue = FloatProperty(114);
        m_cameraDisableGridSnap = BoolProperty(370);
    }

    if (m_objectID == 29 || m_objectID == 30 || m_objectID == 105 || m_objectID == 744 || m_objectID == 899 || m_objectID == 900 || m_objectID == 915) {
        m_triggerTargetColor = ColorProperty(7, 8, 9);
        m_duration = FloatProperty(10);
        m_tintGround = BoolProperty(14);
        m_usesPlayerColor1 = BoolProperty(15);
        m_usesPlayerColor2 = BoolProperty(16);
        m_usesBlending = BoolProperty(17);
        m_copyOpacity = BoolProperty(60);

        auto targetColor = IntProperty(23);
        if (targetColor > 1) {
            m_targetColor = targetColor;
        }

        m_opacity = 1.f;
        if (BoolProperty(36)) {
            m_opacity = FloatProperty(35);
        }

        m_hsvValue = HSVProperty(49);
        m_copyColorID = IntProperty(50);
        m_legacyHSV = BoolProperty(210);

        if (m_objectID == 29 || m_objectID == 30 || m_objectID == 105 || m_objectID == 900) {
            m_usesBlending = 0;
            m_opacity = 1.f;
        }
    }

    if (m_objectID == 142) {
        m_targetGroupID = GroupProperty(51);
        m_secretCoinID = IntProperty(12);
    }

    if (m_objectID == 901) {
        m_targetGroupID = GroupProperty(51);
        m_moveOffset = PointProperty(28, 29);
        m_duration = FloatProperty(10);
        m_easingType = EnumProperty(EasingType, 30);
        m_easingRate = EasingRateProperty(85);
        m_lockToPlayerX = BoolProperty(58);
        m_lockToPlayerY = BoolProperty(59);
        m_lockToCameraX = BoolProperty(141);
        m_lockToCameraY = BoolProperty(142);
        m_smallStep = BoolProperty(393);
        m_isDirectionFollowSnap360 = BoolProperty(394);
        m_useMoveTarget = BoolProperty(100);
        m_centerGroupID = GroupProperty(71);
        m_moveTargetMode = EnumProperty(MoveTargetType, 101);
        m_targetModCenterID = IntProperty(395);
        m_directionModeDistance = IntProperty(396);
        m_isDynamicMode = BoolProperty(397);
        m_isSilent = BoolProperty(544);
        m_targetPlayer1 = BoolProperty(138);
        m_targetPlayer2 = BoolProperty(200);

        if (m_lockToPlayerX || m_lockToCameraX) {
            m_moveModX = FloatProperty(143);
        }

        if (m_lockToPlayerY || m_lockToCameraY) {
            m_moveModY = FloatProperty(144);
        }
    }

    if (m_objectID == 1006) {
        m_targetGroupID = GroupProperty(51);
        m_fadeInDuration = FloatProperty(45);
        m_holdDuration = FloatProperty(46);
        m_fadeOutDuration = FloatProperty(47);
        m_pulseMode = IntProperty(48);
        m_pulseMainOnly = BoolProperty(65);
        m_pulseDetailOnly = BoolProperty(66);
        m_pulseTargetType = IntProperty(52);
        m_pulseExclusive = BoolProperty(86);
        m_legacyHSV = BoolProperty(210);

        if (m_pulseMode == 0) {
            m_triggerTargetColor = ColorProperty(7, 8, 9);
        }
        else {
            m_hsvValue = HSVProperty(49);
            m_copyColorID = IntProperty(50);
        }
        m_duration = FloatProperty(10);
        m_opacity = FloatProperty(35);
    }

    if (m_objectID == 1007) {
        m_targetGroupID = GroupProperty(51);
        m_duration = FloatProperty(10);
        m_opacity = FloatProperty(35);
    }

    if (m_objectID == 1049 || m_objectID == 1812) {
        m_targetGroupID = GroupProperty(51);
        m_activateGroup = BoolProperty(56);
    }

    if (m_objectID == 1329) {
        m_targetGroupID = GroupProperty(51);
        m_secretCoinID = IntProperty(12);
    }

    if (m_objectID == 1346) {
        m_targetGroupID = GroupProperty(51);
        m_centerGroupID = GroupProperty(71);
        m_duration = FloatProperty(10);
        m_easingType = EnumProperty(EasingType, 30);
        m_easingRate = EasingRateProperty(85);
        m_rotationDegrees = FloatProperty(68);
        m_times360 = IntProperty(69);
        m_lockObjectRotation = BoolProperty(70);
        m_targetPlayer1 = BoolProperty(138);
        m_targetPlayer2 = BoolProperty(200);
        m_useMoveTarget = BoolProperty(100);
        m_isDirectionFollowSnap360 = BoolProperty(394);
        m_isDynamicMode = BoolProperty(397);
        m_rotationTargetID = IntProperty(401);
        m_rotationOffset = FloatProperty(402);
        m_dynamicModeEasing = IntProperty(401);
    }

    if (m_objectID == 1347) {
        m_targetGroupID = GroupProperty(51);
        m_centerGroupID = GroupProperty(71);
        m_duration = FloatProperty(10);
        m_followXMod = FloatProperty(72);
        m_followYMod = FloatProperty(73);
    }

    if (m_objectID == 1520) {
        m_duration = FloatProperty(10);
        m_shakeStrength = FloatProperty(75);
        m_shakeInterval = FloatProperty(84);
    }

    if (m_objectID == 1585) {
        m_targetGroupID = GroupProperty(51);
        m_animationID = IntProperty(76);
    }

    if (m_objectID == 1595) {
        m_targetGroupID = GroupProperty(51);
        m_activateGroup = BoolProperty(56);
        m_touchHoldMode = BoolProperty(81);
        m_touchToggleMode = EnumProperty(TouchTriggerType, 82);
        m_touchPlayerMode = EnumProperty(TouchTriggerControl, 198);
        m_isDualMode = BoolProperty(89);
    }

    if (m_objectID == 1814) {
        m_followYSpeed = FloatProperty(90);
        m_followYDelay = FloatProperty(91);
        m_followYOffset = IntProperty(92);
        m_followYMaxSpeed = FloatProperty(105);
        m_targetGroupID = GroupProperty(51);
        m_duration = FloatProperty(10);
    }

    if (m_objectID == 1815) {
        m_itemID = IntProperty(80);
        m_itemID2 = IntProperty(95);
        m_targetGroupID = GroupProperty(51);
        m_duration = FloatProperty(10);
        m_triggerOnExit = BoolProperty(93);
        m_activateGroup = BoolProperty(56);
        m_targetPlayer1 = BoolProperty(138);
        m_targetPlayer2 = BoolProperty(200);
        m_followCPP = BoolProperty(201);
    }

    if (m_objectID == 1816) {
        m_itemID = IntProperty(80);
        m_isDynamicBlock = BoolProperty(94);
    }

    if (m_objectID == 1931) {
        m_targetGroupID = GroupProperty(51);
        m_endReversed = BoolProperty(118);
        m_lockToPlayerY = BoolProperty(59);
    }

    if (m_objectID == 1912) {
        m_targetGroupID = GroupProperty(51);
        m_centerGroupID = GroupProperty(71);
        m_duration = FloatProperty(10);
    }

    if (m_objectID == 1913) {
        m_zoomValue = FloatProperty(371);
        if (m_zoomValue <= 0.f) {
            int legacyProp = std::clamp(IntProperty(109), -4, 8);
            m_zoomValue = 300.f / (legacyProp * 30.f + 300.f);
        }
        m_duration = FloatProperty(10);
        m_easingType = EnumProperty(EasingType, 30);
        m_easingRate = EasingRateProperty(85);
    }

    if (m_objectID == 1932) {
        m_targetPlayer1 = BoolProperty(138);
        m_targetPlayer2 = BoolProperty(200);
        m_lockToPlayerX = BoolProperty(58);
        m_lockToPlayerY = BoolProperty(59);
        m_lockToCameraX = BoolProperty(141);
    }

    if (m_objectID == 1935) {
        m_timeWarpTimeMod = FloatProperty(120);
    }

    if (m_objectID == 2066) {
        auto gravityValue = FloatProperty(148);
        m_gravityValue = gravityValue < 0.f
            ? std::min(gravityValue, -0.1f)
            : std::max(gravityValue, 0.1f);
        m_targetPlayer1 = BoolProperty(138);
        m_targetPlayer2 = BoolProperty(200);
        m_followCPP = BoolProperty(201);
    }

    if (m_objectID == 2901) {
        m_moveOffset = PointProperty(28, 29);
        m_lockToPlayerX = BoolProperty(58);
        m_lockToPlayerY = BoolProperty(59);
        m_moveTargetMode = EnumProperty(MoveTargetType, 101);
    }

    if (m_objectID == 2999) {
        m_moveOffset = CCPoint{0.f, FloatProperty(29)};
        m_duration = FloatProperty(10);
        m_easingType = EnumProperty(EasingType, 30);
        m_easingRate = EasingRateProperty(85);
    }

    if (m_objectID == 3033) {
        m_targetGroupID = GroupProperty(51);
        m_centerGroupID = GroupProperty(71);
        m_animationID = IntProperty(76);
    }

    if (m_objectID == 3606 || m_objectID == 3612) {
        m_moveModX = FloatProperty(143);
        m_moveModY = FloatProperty(144);
    }

    if (m_objectID == 3609) {
        m_itemID = IntProperty(80);
        m_itemID2 = IntProperty(95);
        m_targetGroupID = GroupProperty(51);
        m_centerGroupID = GroupProperty(71);
        m_activateGroup = BoolProperty(56);
        m_targetPlayer1 = BoolProperty(138);
        m_targetPlayer2 = BoolProperty(200);
        m_followCPP = BoolProperty(201);
        m_isPost2208Remap = BoolProperty(600);
    }

    if (m_objectID == 3618) {
        m_targetGroupID = GroupProperty(51);
        m_moveModX = FloatProperty(143);
        m_moveModY = FloatProperty(144);
    }

    if (m_objectID == 3640) {
        m_targetGroupID = GroupProperty(51);
        m_centerGroupID = GroupProperty(71);
    }

    if (m_objectID == 3662) {
        m_targetGroupID = GroupProperty(51);
    }
}


void OLEndTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_centerGroupID = GroupProperty(71);
    m_noEffects = BoolProperty(460);
    m_noSFX = BoolProperty(461);
    m_instant = BoolProperty(487);
}

void OLEnhancedGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    m_isMultiActivate = BoolProperty(99);
    m_isNoMultiActivate = BoolProperty(444);
    if (m_hasCustomRotation) {
        m_disableRotation = BoolProperty(98);
        m_rotationSpeed = FloatProperty(97);
    }

    if (!m_hasCustomAnimation) return;

    m_animationRandomizedStart = BoolProperty(106);
    m_animationSpeed = FloatProperty(107);
    m_animateOnTrigger = BoolProperty(123);

    if (!m_animationShouldUseSpeed) {
        m_animationShouldUseSpeed = BoolProperty(122);
    }
    if (m_animateOnTrigger) {
        m_animationTriggered = false;
        m_unk540 = 0.f;
        m_unk544 = 0.f;
        m_animationRandomizedStartValue = 0.f;
        m_animationStart = 0.f;
        m_isDisabled2 = true;
    }
    m_disableDelayedLoop = BoolProperty(126);
    m_animateOnlyWhenActive = BoolProperty(214);
    m_singleFrame = IntProperty(462);
    m_animationOffset = BoolProperty(592);
}

void OLEnhancedTriggerObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_minXID = IntProperty(516);
    m_minYID = IntProperty(517);
    m_maxXID = IntProperty(518);
    m_maxYID = IntProperty(519);
}

void OLEnterEffectObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_enterType = IntProperty(217);
    m_enterChannel = std::min(std::max(IntProperty(344), 0), 100);

    switch (m_objectID) {
        case 3006: case 3007: case 3008: case 3009: case 3010: case 3011: case 3012: case 3013:
        case 3014: case 3015: case 3017: case 3018: case 3019: case 3020: case 3021: case 3023:
        case 3024: {
            m_length = IntProperty(222);
            m_lengthVariance = IntProperty(223);
            m_offset = IntProperty(220);
            m_offsetVariance = IntProperty(221);
            m_offsetY = IntProperty(252);
            m_offsetYVariance = IntProperty(253);
            m_moveDistance = IntProperty(218);
            m_moveDistanceVariance = IntProperty(219);
            m_moveX = IntProperty(237);
            m_moveXVariance = IntProperty(238);
            m_moveY = IntProperty(239);
            m_moveYVariance = IntProperty(240);
            m_easingInType = EnumProperty(EasingType, 242);
            m_easingInRate = static_cast<int>(FloatProperty(243) * 100.f) / 100.f;
            m_easingOutType = EnumProperty(EasingType, 248);
            m_easingOutRate = static_cast<int>(FloatProperty(249) * 100.f) / 100.f;
            m_moveAngle = IntProperty(231);
            m_moveAngleVariance = IntProperty(232);
            m_relative = BoolProperty(287);
            m_relativeFade = FloatProperty(288);
            m_areaScaleX = FloatProperty(233);
            m_areaScaleXVariance = FloatProperty(234);
            m_areaScaleY = FloatProperty(235);
            m_areaScaleYVariance = FloatProperty(236);
            m_tintChannelID = IntProperty(260);
            m_property224 = IntProperty(224);
            m_directionType = IntProperty(262);
            m_targetGroupID = GroupProperty(51);
            m_centerGroupID = GroupProperty(71);
            m_specialTarget = IntProperty(538);
            m_xyMode = BoolProperty(241);
            m_easeOutEnabled = BoolProperty(261);
            m_modFront = FloatProperty(263);
            m_modBack = FloatProperty(264);
            m_areaTint = FloatProperty(265);
            m_property285 = FloatProperty(285);
            m_effectID = IntProperty(225);
            m_areaRotation = FloatProperty(270);
            m_areaRotationVariance = FloatProperty(271);
            m_toOpacity = FloatProperty(275);
            m_fromOpacity = FloatProperty(286);
            m_inbound = BoolProperty(276);
            m_targetPlayer1 = BoolProperty(138);
            m_targetPlayer2 = BoolProperty(200);
            m_followCPP = BoolProperty(201);
            m_pulseMainOnly = BoolProperty(65);
            m_pulseDetailOnly = BoolProperty(66);
            m_hsvEnabled = BoolProperty(278);
            if (m_hsvEnabled) {
                m_hsvValue = HSVProperty(49);
            }
            m_deadzone = FloatProperty(282);
            m_twoDirections = BoolProperty(283);
            m_priority = IntProperty(341);
            m_duration = FloatProperty(10);
            m_useEffectID = BoolProperty(355);
            m_dontEditAreaParent = BoolProperty(539);
            int center = IntProperty(342);
            if (center < 0) {
                m_specialTarget = center;
            }
            else {
                m_centerGroupID = center;
            }

            break;
        }
    }
}

void OLEventLinkTrigger::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_extraID = IntProperty(447);
    m_extraID2 = IntProperty(525);
    m_resetRemap = BoolProperty(431);
    m_eventIDs.clear();
    if (!exists[430] || values[430].empty()) return;

    auto pieces = utils::string::splitView(values[430], ".");
    for (auto str : pieces) {
        m_eventIDs.insert(numFromString<int>(str).unwrapOrDefault());
    }
}

void OLForceBlockGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_force = std::clamp(FloatProperty(149), -10000.f, 10000.f);
    m_minForce = std::clamp(FloatProperty(526), -10000.f, 10000.f);
    m_maxForce = std::clamp(FloatProperty(527), -10000.f, 10000.f);
    m_relativeForce = BoolProperty(528);
    m_forceRange = BoolProperty(529);
    m_forceID = IntProperty(530);
}

void OLGameOptionsTrigger::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_streakAdditive = EnumProperty(GameOptionsSetting, 159);
    m_unlinkDualGravity = EnumProperty(GameOptionsSetting, 160);
    m_hideGround = EnumProperty(GameOptionsSetting, 161);
    m_hideP1 = EnumProperty(GameOptionsSetting, 162);
    m_hideP2 = EnumProperty(GameOptionsSetting, 163);
    m_disableP1Controls = EnumProperty(GameOptionsSetting, 165);
    m_disableP2Controls = EnumProperty(GameOptionsSetting, 199);
    m_hideMG = EnumProperty(GameOptionsSetting, 195);
    m_hideAttempts = EnumProperty(GameOptionsSetting, 532);
    m_editRespawnTime = EnumProperty(GameOptionsSetting, 573);
    m_respawnTime = FloatProperty(574);
    m_audioOnDeath = EnumProperty(GameOptionsSetting, 575);
    m_noDeathSFX = EnumProperty(GameOptionsSetting, 576);
    m_boostSlide = EnumProperty(GameOptionsSetting, 593);
}

void OLGradientTriggerObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_blendingMode = FloatProperty(174);
    m_blendingLayer = std::max(IntProperty(202), 1);
    m_upBottomLeftID = IntProperty(203);
    m_downBottomRightID = IntProperty(204);
    m_leftTopLeftID = IntProperty(205);
    m_rightTopRightID = IntProperty(206);
    m_vertexMode = BoolProperty(207);
    m_disable = BoolProperty(208);
    m_disableAll = BoolProperty(508);
    m_gradientID = IntProperty(209);
    m_previewOpacity = FloatProperty(456);
}

void OLItemTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    if (m_objectID == 3619) {
        m_itemID = IntProperty(80);
        m_itemID2 = IntProperty(95);
        m_item1Mode = IntProperty(476);
        m_item2Mode = IntProperty(477);
        m_targetItemMode = IntProperty(478);
        m_targetGroupID = GroupProperty(51);
        m_mod1 = FloatProperty(479);
        m_resultType1 = IntProperty(480);
        m_resultType2 = IntProperty(481);
        m_resultType3 = IntProperty(482);
        m_roundType1 = IntProperty(485);
        m_roundType2 = IntProperty(486);
        m_signType1 = IntProperty(578);
        m_signType2 = IntProperty(579);
    }
    else if (m_objectID == 3620) {
        m_itemID = IntProperty(80);
        m_itemID2 = IntProperty(95);
        m_targetGroupID = GroupProperty(51);
        m_centerGroupID = GroupProperty(71);
        m_item1Mode = IntProperty(476);
        m_item2Mode = IntProperty(477);
        m_mod1 = FloatProperty(479);
        m_mod2 = FloatProperty(483);
        m_resultType1 = IntProperty(480);
        m_resultType2 = IntProperty(481);
        m_resultType3 = IntProperty(482);
        m_tolerance = FloatProperty(484);
        m_roundType1 = IntProperty(485);
        m_roundType2 = IntProperty(486);
        m_signType1 = IntProperty(578);
        m_signType2 = IntProperty(579);
    }
    else if (m_objectID == 3641) {
        m_itemID = IntProperty(80);
        m_persistent = BoolProperty(491);
        m_targetAll = BoolProperty(492);
        m_reset = BoolProperty(493);
        m_timer = BoolProperty(494);
    }
}

void OLKeyframeAnimTriggerObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_timeMod = FloatProperty(520);
    m_positionXMod = FloatProperty(521);
    m_positionYMod = FloatProperty(545);
    m_rotationMod = FloatProperty(522);
    m_scaleXMod = FloatProperty(523);
    m_scaleYMod = FloatProperty(546);
    if (m_positionYMod == 0.f) {
        m_positionYMod = m_positionXMod;
    }
    if (m_scaleYMod == 0.f) {
        m_scaleYMod = m_scaleXMod;
    }
}

void OLKeyframeGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_keyframeGroup = IntProperty(373);
    m_keyframeIndex = IntProperty(374);
    m_referenceOnly = BoolProperty(375);
    m_easingType = EnumProperty(EasingType, 30);
    m_easingRate = EasingRateProperty(85);
    m_duration = FloatProperty(10);
    m_centerGroupID = GroupProperty(71);
    m_proximity = BoolProperty(377);
    m_spawnDelay = FloatProperty(557);
    float legacyDelay = FloatProperty(63);
    if (legacyDelay != 0.f) {
        m_spawnDelay = legacyDelay;
    }
    m_curve = BoolProperty(378);
    m_timeMode = IntProperty(379);
    m_closeLoop = BoolProperty(376);
    m_previewArt = BoolProperty(380);
    m_autoLayer = BoolProperty(459);
    m_direction = IntProperty(536);
    m_revolutions = IntProperty(537);
    m_lineOpacity = FloatProperty(524);
}

/*
void OLLabelGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    m_itemID = IntProperty(80);
    m_showSecondsOnly = BoolProperty(389);
    m_shownSpecial = IntProperty(390);
    updateTextKerning(IntProperty(488));
    // need binding
    updateLabelAlign(IntProperty(391));
    m_isTimeCounter = BoolProperty(466);
}
*/

void OLObjectControlGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
}

void OLParticleGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EnhancedGameObject::customObjectSetup(values, exists);
    if (exists[145]) {
        m_particleData = values[145];
    }
    m_particleUseObjectColor = BoolProperty(146);
    m_hasUniformObjectColor = BoolProperty(147);
    m_shouldQuickStart = BoolProperty(211);
    if (!m_editorEnabled && !m_particleData.empty()) {
        m_hasParticles = true;
        updateParticleStruct();
        m_hasParticles = true;
    }
}

void OLPlayerControlGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetPlayer1 = BoolProperty(138);
    m_targetPlayer2 = BoolProperty(200);
    m_stopJump = BoolProperty(540);
    m_stopMove = BoolProperty(541);
    m_stopRotation = BoolProperty(542);
    m_stopSlide = BoolProperty(543);
}

void OLRandTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_activateGroup = BoolProperty(56);
    if (!exists[152]) return;

    auto pieces = utils::string::splitView(values[152], ".");
    for (int i = 0; i < pieces.size(); i += 2) {
        int group = numFromString<int>(pieces[i]).unwrapOrDefault();
        int chance = numFromString<int>(pieces[i + 1]).unwrapOrDefault();
        m_chanceObjects.emplace_back(group, chance);
    }
}

void OLRingObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    if (m_objectType != GameObjectType::CustomRing) return;
    m_targetGroupID = GroupProperty(51);
    m_activateGroup = BoolProperty(56);
    m_claimTouch = BoolProperty(445);
    m_isSpawnOnly = BoolProperty(504);
}

void OLRotateGameplayGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_editVelocity = BoolProperty(169);
    m_overrideVelocity = BoolProperty(584);
    m_velocityModX = FloatProperty(582);
    m_velocityModY = FloatProperty(583);
    m_moveDirection = IntProperty(166);
    m_groundDirection = IntProperty(167);
    m_changeChannel = BoolProperty(171);
    m_channelOnly = BoolProperty(172);
    m_targetChannelID = IntProperty(173);
    m_instantOffset = BoolProperty(368);
    m_dontSlide = BoolProperty(585);
}

void OLSequenceTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_minInt = FloatProperty(437);
    m_sequenceMode = IntProperty(436);
    m_resetMode = IntProperty(439);
    m_reset = FloatProperty(438);
    m_uniqueRemap = BoolProperty(505);
    if (exists[435]) {
        auto pieces = utils::string::splitView(values[435], ".");
        for (int i = 0; i < pieces.size(); i += 2) {
            int group = numFromString<int>(pieces[i]).unwrapOrDefault();
            int count = numFromString<int>(pieces[i + 1]).unwrapOrDefault();

            m_chanceObjects.emplace_back(group, count);
        }
    }
    m_sequenceTotalCount = 0;
    int total = 0;
    for (auto& object : m_chanceObjects) {
        total += object.m_chance;
        m_sequenceTotalCount = total;
    }
}

void OLSFXTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_soundID = IntProperty(392);
    m_customSFXID = IntProperty(601);
    m_speed = IntProperty(404);
    m_pitchIndex = IntProperty(405);
    m_volume = FloatProperty(406);
    m_reverb = BoolProperty(407);
    m_fastFourierTransform = BoolProperty(412);
    m_loop = BoolProperty(413);
    m_stopLoop = BoolProperty(414);
    m_unique = BoolProperty(415);
    m_sfxUniqueID = IntProperty(416);
    m_override = BoolProperty(420);
    m_start = IntProperty(408);
    m_fadeIn = IntProperty(409);
    m_end = IntProperty(410);
    m_fadeOut = IntProperty(411);
    m_stop = BoolProperty(417);
    m_changeSpeed = BoolProperty(418);
    m_volumeNear = FloatProperty(421);
    m_volumeMedium = FloatProperty(422);
    m_volumeFar = FloatProperty(423);
    m_proximityMode = IntProperty(458);
    m_targetPlayer1 = BoolProperty(138);
    m_targetPlayer2 = BoolProperty(200);
    m_cameraDistance = BoolProperty(428);
    m_ignoreVolumeTest = BoolProperty(489);
    m_duration = FloatProperty(10);
    m_preload = BoolProperty(433);
    m_minInterval = FloatProperty(434);
    m_sfxGroup = IntProperty(455);
    m_groupID = IntProperty(457);
    m_soundDuration = FloatProperty(490);
    m_reverbPreset = EnumProperty(FMODReverbPreset, 502);
    m_reverbEnabled = BoolProperty(503);
    m_dontReset = BoolProperty(595);
    m_speedVariance = IntProperty(596);
    m_pitchVariance = IntProperty(597);
    m_volumeVariance = FloatProperty(598);
    m_pitchSteps = BoolProperty(599);
    m_changeVolume = BoolProperty(419);
    m_targetGroupID = GroupProperty(51);
    m_centerGroupID = GroupProperty(71);
    m_minDistNear = std::max(0, IntProperty(424));
    m_minDistMedium = std::max(0, IntProperty(425));
    m_minDistFar = std::max(0, IntProperty(426));
}

void OLShaderGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_speed = FloatProperty(175);
    m_strength = FloatProperty(176);
    m_outer = FloatProperty(191);
    m_waveWidth = FloatProperty(179);
    m_targetX = FloatProperty(180);
    m_targetY = FloatProperty(189);
    m_timeOff = FloatProperty(177);
    m_screenOffsetX = FloatProperty(290);
    m_screenOffsetY = FloatProperty(291);
    m_fadeIn = FloatProperty(181);
    m_fadeOut = FloatProperty(182);
    m_inner = FloatProperty(183);
    m_maxSize = FloatProperty(512);
    m_invert = BoolProperty(184);
    m_flip = BoolProperty(185);
    m_rotate = BoolProperty(186);
    m_dual = BoolProperty(187);
    m_useX = BoolProperty(188);
    m_useY = BoolProperty(190);
    m_snapGrid = BoolProperty(194);
    m_hardEdges = BoolProperty(515);
    m_disableAll = BoolProperty(192);
    m_animate = BoolProperty(513);
    m_relative = BoolProperty(514);
    m_editorDisabled = BoolProperty(531);
    m_duration = FloatProperty(10);
    m_easingType = EnumProperty(EasingType, 30);
    m_targetPlayer1 = BoolProperty(138);
    m_targetPlayer2 = BoolProperty(200);
    m_followCPP = BoolProperty(201);
    m_easingRate = EasingRateProperty(85);
    m_targetGroupID = GroupProperty(51);
    m_centerGroupID = GroupProperty(71);
    m_zLayerMin = IntProperty(196);
    m_zLayerMax = IntProperty(197);
}

void OLSmartGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    m_referenceOnly = BoolProperty(157);
}

void OLSongTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    SFXTriggerGameObject::customObjectSetup(values, exists);
    m_prep = BoolProperty(399);
    m_loadPrep = BoolProperty(400);
    m_songChannel = IntProperty(432);
}

void OLSpawnParticleGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_centerGroupID = GroupProperty(71);
    m_offset = PointProperty(547, 548);
    m_offsetVariance = PointProperty(549, 550);
    m_matchRotation = BoolProperty(551);
    m_rotation = FloatProperty(552);
    m_rotationVariance = FloatProperty(553);
    m_scale = FloatProperty(554);
    m_scaleVariance = FloatProperty(555);
}

void OLSpawnTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_spawnDelay = FloatProperty(63);
    m_delayRange = FloatProperty(556);
    m_previewDisable = BoolProperty(102);
    m_spawnOrdered = BoolProperty(441);
    m_resetRemap = BoolProperty(581);
    if (!exists[442] || values[442].empty()) return;

    auto pieces = utils::string::splitView(values[442], ".");
    for (int i = 0; i < pieces.size(); i += 2) {
        int oldID = numFromString<int>(pieces[i]).unwrapOrDefault();
        int newID = numFromString<int>(pieces[i + 1]).unwrapOrDefault();
        m_remapObjects.emplace_back(oldID, newID);
    }
}

void OLSpecialAnimGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EnhancedGameObject::customObjectSetup(values, exists);
    m_disableAnimShine = BoolProperty(127);
}

void OLStartPosObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EnhancedGameObject::customObjectSetup(values, exists);
}

void OLTeleportPortalObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    if (m_objectID != 747 && m_objectID != 2902 && m_objectID != 3022 && m_objectID != 3027) return;

    m_teleportYOffset = FloatProperty(54);
    m_teleportEase = BoolProperty(55);
    m_targetGroupID = GroupProperty(51);
    m_staticForceEnabled = BoolProperty(345);
    m_staticForce = FloatProperty(346);
    m_redirectForceEnabled = BoolProperty(347);
    m_redirectForceMod = FloatProperty(350);
    m_redirectForceMin = FloatProperty(348);
    m_redirectForceMax = FloatProperty(349);
    m_saveOffset = BoolProperty(351);
    m_ignoreX = BoolProperty(352);
    m_ignoreY = BoolProperty(353);
    m_gravityMode = IntProperty(354);
    m_staticForceAdditive = BoolProperty(443);
    m_instantCamera = BoolProperty(464);
    m_snapGround = BoolProperty(510);
    m_redirectDash = BoolProperty(591);
}

void OLTextGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {

}

void OLTimerTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_itemID = IntProperty(80);
    if (m_objectID == 3614) {
        m_startTime = FloatProperty(467);
        m_targetTime = FloatProperty(473);
        m_stopTimeEnabled = BoolProperty(474);
        m_dontOverride = BoolProperty(468);
        m_ignoreTimeWarp = BoolProperty(469);
        m_timeMod = FloatProperty(470);
        m_startPaused = BoolProperty(471);
        m_targetGroupID = GroupProperty(51);
    }
    else if (m_objectID == 3615) {
        m_targetTime = FloatProperty(473);
        m_multiActivate = BoolProperty(475);
        m_targetGroupID = GroupProperty(51);
    }
    else if (m_objectID == 3617) {
        m_controlType = IntProperty(472);
    }
}

void OLTransformTriggerGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    if (m_objectID != 2067) return;

    m_targetGroupID = GroupProperty(51);
    m_centerGroupID = GroupProperty(71);
    m_duration = FloatProperty(10);
    m_easingType = EnumProperty(EasingType, 30);
    m_easingRate = EasingRateProperty(85);
    m_objectScaleX = FloatProperty(150);
    m_objectScaleY = FloatProperty(151);
    m_onlyMove = BoolProperty(133);
    m_relativeRotation = BoolProperty(452);
    m_relativeScale = BoolProperty(577);
    m_divideX = BoolProperty(153);
    m_divideY = BoolProperty(154);

    if (m_objectScaleX == 0.f) {
        m_objectScaleX = 1.f;
    }
    if (m_objectScaleY == 0.f) {
        m_objectScaleY = 1.f;
    }
}

void OLTriggerControlGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_targetControlID = BoolProperty(535);
    m_customTriggerValue = EnumProperty(GJActionCommand, 580);
}

void OLUISettingsGameObject::customObjectSetup(std::vector<std::string>& values, std::vector<void*>& exists) {
    EffectGameObject::customObjectSetup(values, exists);
    m_targetGroupID = GroupProperty(51);
    m_centerGroupID = GroupProperty(71);
    m_xRef = IntProperty(385);
    m_yRef = IntProperty(386);
    m_xRelative = BoolProperty(387);
    m_yRelative = BoolProperty(388);
}


/*#include <Geode/modify/GameObject.hpp>

template <class T>
class ChangeVar {
public:
    ChangeVar() {}

    ChangeVar(T var) : m_var(var), m_origVar(var), m_firstChange(false) {}

    ChangeVar& operator=(T var) {
        if (m_firstChange) {
            m_origVar = var;
            m_firstChange = false;
        }
        m_changed = var != m_origVar;
        m_var = var;

        return *this;
    }

    operator T() const {
        return m_var;
    }

    T get() const {
        return m_var;
    }

    bool isChanged() const {
        return m_changed;
    }

protected:
    T m_var;
    T m_origVar;
    bool m_changed = false;
    bool m_firstChange = true;
};

template <class T, class Var, class U>
struct ChangeListener {
    ChangeListener(T* owner, Var T::* var, U* changeOwner, ChangeVar<Var> U::* changeVar) : 
        m_owner(owner),
        m_var(var),
        
        m_changeOwner(changeOwner),
        m_changeVar(changeVar) 
    {
        if (!m_owner) return;
        m_orig = owner->*var;
        m_changeOwner->*m_changeVar = m_orig;
    }

    ~ChangeListener() {
        if (!m_owner) return;
        m_changeOwner->*m_changeVar = m_owner->*m_var;
    }

    T* m_owner;
    Var T::* m_var;
    Var m_orig;

    U* m_changeOwner;
    ChangeVar<Var> U::* m_changeVar;
};

template <class T, class Var, class U>
ChangeListener(std::type_identity_t<T>*, Var T::*, std::type_identity_t<U>*, ChangeVar<Var> U::*) -> ChangeListener<T, Var, U>;

struct CustomChildData {
    std::string frameName;
    CCPoint offset;
    int zOrder;

    CCSprite* owner;
};

struct InternalCustomColorChildData {
    std::string frameName;
    CCPoint offset;
    int zOrder;

    CCSprite* owner;
};

struct CustomColorChildData {
    std::string frameName;

    CCSprite* owner;
};

struct InternalCustomGlowChildData {
    std::string frameName;
    CCPoint offset;

    CCSprite* owner;
};

struct ObjectData {
    ChangeVar<bool> isBlack;
    ChangeVar<bool> isColorSpriteBlack;
    ChangeVar<bool> isDontDraw;
    ChangeVar<bool> isDontDrawColorSprite;
    ChangeVar<bool> isDontDrawGlowSprite;
    ChangeVar<bool> cantColorGlow;
    ChangeVar<bool> colorZLayerRelated;
    ChangeVar<bool> ignoreEnter;
    ChangeVar<bool> ignoreFade;
    ChangeVar<bool> unk3FD;
    ChangeVar<bool> hasContentSize;

    ChangeVar<bool> useObjectRect;
    ChangeVar<float> width;
    ChangeVar<float> height;
    ChangeVar<CCPoint> customBoxOffset;
    ChangeVar<bool> blackChildOpacityLocked;
    ChangeVar<bool> colorSpriteLocked;
    ChangeVar<float> opacityMod2;

    ChangeVar<CCSize> contentSize;
    ChangeVar<ccColor3B> color;
    ChangeVar<ccColor3B> glowColor;
    ChangeVar<int> defaultMainColor;
    ChangeVar<int> defaultSecondaryColor;
    ChangeVar<int> defaultZOrder;
    ChangeVar<float> backChildOpacity;

    ChangeVar<bool> useVertexMod;
    ChangeVar<float> tlVertexMod;
    ChangeVar<float> trVertexMod;
    ChangeVar<float> blVertexMod;
    ChangeVar<float> brVertexMod;

    ChangeVar<bool> csUseVertexMod;
    ChangeVar<float> csTlVertexMod;
    ChangeVar<float> csTrVertexMod;
    ChangeVar<float> csBlVertexMod;
    ChangeVar<float> csBrVertexMod;

    ChangeVar<GameObjectType> gameObjectType;
    ChangeVar<ZLayer> defaultZLayer;

    bool hasGlowSprite = false;
    bool hasLabel = false;

    std::string labelText = "";
    CCPoint labelPosition{};

    std::vector<CustomChildData> customChildData{};
    std::vector<InternalCustomColorChildData> internalCustomColorChildData{};
    std::vector<CustomColorChildData> customColorChildData{};
    std::vector<InternalCustomGlowChildData> internalCustomGlowChildData{};
};

std::map<int, ObjectData> objectData{};

#include <any>

class $modify(GameObject) {

    void setupCustomSprites(std::string frameName) {
        auto objData = ObjectData{};

        std::vector<std::any> _ = {
            ChangeListener(this, &GameObject::m_isColorSpriteBlack, &objData, &ObjectData::isColorSpriteBlack),
            ChangeListener(this, &GameObject::m_isObjectBlack, &objData, &ObjectData::isBlack),
            ChangeListener(this, &GameObject::m_bDontDraw, &objData, &ObjectData::isDontDraw),
            ChangeListener(m_colorSprite, &CCSprite::m_bDontDraw, &objData, &ObjectData::isDontDrawColorSprite),
            ChangeListener(m_glowSprite, &CCSprite::m_bDontDraw, &objData, &ObjectData::isDontDrawGlowSprite),
            ChangeListener(this, &GameObject::m_cantColorGlow, &objData, &ObjectData::cantColorGlow),
            ChangeListener(m_glowSprite, &CCNodeRGBA::_realColor, &objData, &ObjectData::glowColor),
            ChangeListener(this, &CCNodeRGBA::_realColor, &objData, &ObjectData::color),
            ChangeListener(m_baseColor, &GJSpriteColor::m_defaultColorID, &objData, &ObjectData::defaultMainColor),
            ChangeListener(m_detailColor, &GJSpriteColor::m_defaultColorID, &objData, &ObjectData::defaultSecondaryColor),
            ChangeListener(this, &GameObject::m_colorZLayerRelated, &objData, &ObjectData::colorZLayerRelated),
            ChangeListener(this, &GameObject::m_blackChildOpacity, &objData, &ObjectData::backChildOpacity),
            ChangeListener(this, &GameObject::m_ignoreEnter, &objData, &ObjectData::ignoreEnter),
            ChangeListener(this, &GameObject::m_ignoreFade, &objData, &ObjectData::ignoreFade),
            ChangeListener(this, &GameObject::m_defaultZOrder, &objData, &ObjectData::defaultZOrder),
            ChangeListener(this, &GameObject::m_unk3FD, &objData, &ObjectData::unk3FD),
            ChangeListener(this, &GameObject::m_objectType, &objData, &ObjectData::gameObjectType),
            ChangeListener(this, &GameObject::m_defaultZLayer, &objData, &ObjectData::defaultZLayer),
            ChangeListener(this, &GameObject::m_hasContentSize, &objData, &ObjectData::hasContentSize),
            ChangeListener(this, &GameObject::m_contentSize, &objData, &ObjectData::contentSize),
            ChangeListener(this, &GameObject::m_useObjectRect, &objData, &ObjectData::useObjectRect),
            ChangeListener(this, &GameObject::m_width, &objData, &ObjectData::width),
            ChangeListener(this, &GameObject::m_height, &objData, &ObjectData::height),
            ChangeListener(this, &GameObject::m_customBoxOffset, &objData, &ObjectData::customBoxOffset),
            ChangeListener(this, &GameObject::m_blackChildOpacityLocked, &objData, &ObjectData::blackChildOpacityLocked),
            ChangeListener(this, &GameObject::m_colorSpriteLocked, &objData, &ObjectData::colorSpriteLocked),
            ChangeListener(this, &GameObject::m_opacityMod2, &objData, &ObjectData::opacityMod2),
            
            ChangeListener(this, &GameObject::m_bUseVertexMod, &objData, &ObjectData::useVertexMod),
            ChangeListener(this, &GameObject::m_fTlVertexMod, &objData, &ObjectData::tlVertexMod),
            ChangeListener(this, &GameObject::m_fTrVertexMod, &objData, &ObjectData::trVertexMod),
            ChangeListener(this, &GameObject::m_fBlVertexMod, &objData, &ObjectData::blVertexMod),
            ChangeListener(this, &GameObject::m_fBrVertexMod, &objData, &ObjectData::brVertexMod),

            ChangeListener(m_colorSprite, &CCSprite::m_bUseVertexMod, &objData, &ObjectData::csUseVertexMod),
            ChangeListener(m_colorSprite, &CCSprite::m_fTlVertexMod, &objData, &ObjectData::csTlVertexMod),
            ChangeListener(m_colorSprite, &CCSprite::m_fTrVertexMod, &objData, &ObjectData::csTrVertexMod),
            ChangeListener(m_colorSprite, &CCSprite::m_fBlVertexMod, &objData, &ObjectData::csBlVertexMod),
            ChangeListener(m_colorSprite, &CCSprite::m_fBrVertexMod, &objData, &ObjectData::csBrVertexMod),
        };

        GameObject::setupCustomSprites(frameName);

        if (auto effect = typeinfo_cast<EffectGameObject*>(this)) {
            if (effect->m_objectLabel) {
                objData.hasLabel = true;
            }
        }

        _.clear();

        objectData[m_objectID] = std::move(objData);
    }

    cocos2d::CCSprite* addCustomChild(std::string frame, cocos2d::CCPoint offset, int zOrder) {
        auto ret = GameObject::addCustomChild(frame, offset, zOrder);

        objectData[m_objectID].customChildData.push_back(CustomChildData{frame, offset, zOrder, ret});
        return ret;
    }

    cocos2d::CCSprite* addInternalCustomColorChild(std::string frame, cocos2d::CCPoint offset, int zOrder) {
        auto ret = GameObject::addInternalCustomColorChild(frame, offset, zOrder);

        objectData[m_objectID].internalCustomColorChildData.push_back(InternalCustomColorChildData{frame, offset, zOrder, ret});
        return ret;
    }

    cocos2d::CCSprite* addCustomColorChild(std::string frame) {
        auto ret = GameObject::addCustomColorChild(frame);

        objectData[m_objectID].customColorChildData.push_back(CustomColorChildData{frame, ret});
        return ret;
    }

    cocos2d::CCSprite* addInternalGlowChild(std::string frame, cocos2d::CCPoint offset) {
        auto ret = GameObject::addInternalGlowChild(frame, offset);

        objectData[m_objectID].internalCustomGlowChildData.push_back(InternalCustomGlowChildData{frame, offset, ret});
        return ret;
    }
};

#define SetVar(json, id, name) \
    if (data. name .isChanged()) { \
        json[id] = data. name .get(); \
    }

class $modify(LevelEditorLayer) {
    void createObjectsFromSetup(std::string& setup) {
        LevelEditorLayer::createObjectsFromSetup(setup);

        matjson::Value objDataJson{};
        for (const auto& [id, data] : objectData) {
            matjson::Value objJson{};

            SetVar(objJson, "black", isBlack)
            SetVar(objJson, "dont-draw", isDontDraw)
            SetVar(objJson, "color-z-layer-related", colorZLayerRelated)
            SetVar(objJson, "ignore-enter", ignoreEnter)
            SetVar(objJson, "ignore-fade", ignoreFade)
            SetVar(objJson, "unk3FD", unk3FD)
            SetVar(objJson, "has-content-size", hasContentSize)
            SetVar(objJson, "use-object-rect", useObjectRect)
            SetVar(objJson, "width", width)
            SetVar(objJson, "height", height)
            SetVar(objJson, "black-child-opacity-locked", blackChildOpacityLocked)
            SetVar(objJson, "opacity-mod-2", opacityMod2)
            SetVar(objJson, "color", color)
            SetVar(objJson, "default-main-color", defaultMainColor)
            SetVar(objJson, "default-secondary-color", defaultSecondaryColor)
            SetVar(objJson, "default-z-order", defaultZOrder)
            SetVar(objJson, "back-child-opacity", backChildOpacity)
            SetVar(objJson, "use-vertex-mod", useVertexMod)
            SetVar(objJson, "tl-vertex-mod", tlVertexMod)
            SetVar(objJson, "tr-vertex-mod", trVertexMod)
            SetVar(objJson, "bl-vertex-mod", blVertexMod)
            SetVar(objJson, "br-vertex-mod", brVertexMod)

            matjson::Value colorSprite{};

            SetVar(colorSprite, "dont-draw", isDontDrawColorSprite)
            SetVar(colorSprite, "locked", colorSpriteLocked)
            SetVar(colorSprite, "black", isColorSpriteBlack)
            SetVar(colorSprite, "use-vertex-mod", csUseVertexMod)
            SetVar(colorSprite, "tl-vertex-mod", csTlVertexMod)
            SetVar(colorSprite, "tr-vertex-mod", csTrVertexMod)
            SetVar(colorSprite, "bl-vertex-mod", csBlVertexMod)
            SetVar(colorSprite, "br-vertex-mod", csBrVertexMod)

            matjson::Value glowSprite{};

            SetVar(glowSprite, "dont-draw", isDontDrawGlowSprite)
            SetVar(glowSprite, "color", glowColor)
            SetVar(glowSprite, "cant-color", cantColorGlow)

            if (data.gameObjectType.isChanged()) { 
                objJson["game-object-type"] = static_cast<int>(data.gameObjectType.get());
            }

            if (data.defaultZLayer.isChanged()) { 
                objJson["default-z-layer"] = static_cast<int>(data.defaultZLayer.get());
            }
        
            if (data.customBoxOffset.isChanged()) { 
                auto customBoxOffset = matjson::Value{};
                customBoxOffset["x"] = data.customBoxOffset.get().x;
                customBoxOffset["y"] = data.customBoxOffset.get().y;
                objJson["custom-box-offset"] = customBoxOffset;
            }

            if (data.contentSize.isChanged()) { 
                auto contentSize = matjson::Value{};
                contentSize["width"] = data.contentSize.get().width;
                contentSize["height"] = data.contentSize.get().height;
                objJson["content-size"] = contentSize;
            }

            if (colorSprite.size() != 0) {
                objJson["color-sprite"] = colorSprite;
            }
            if (glowSprite.size() != 0) {
                objJson["glow-sprite"] = glowSprite;
            }

            std::vector<matjson::Value> values{};

            for (const auto& cData : data.customChildData) {
                auto data = matjson::Value{};
                data["frame-name"] = cData.frameName;
            
                auto offset = matjson::Value{};
                offset["x"] = cData.offset.x;
                offset["y"] = cData.offset.y;

                data["offset"] = offset;
                data["z-order"] = cData.zOrder;
                if (cData.owner) {
                    data["scale-x"] = cData.owner->getScaleX();
                    data["scale-y"] = cData.owner->getScaleY();
                    data["rotation"] = cData.owner->getRotation();
                    data["flip-x"] = cData.owner->isFlipX();
                    data["flip-y"] = cData.owner->isFlipY();
                    data["color"] = cData.owner->getColor();
                    data["opacity"] = cData.owner->getOpacity();
                    data["tag"] = cData.owner->getTag();

                    auto position = matjson::Value{};
                    position["x"] = cData.owner->getPosition().x;
                    position["y"] = cData.owner->getPosition().y;
                    data["position"] = position;

                    data["use-vertex-mod"] = cData.owner->getUseVertexMod();
                    data["tl-vertex-mod"] = cData.owner->getTlVertexMod();
                    data["tr-vertex-mod"] = cData.owner->getTrVertexMod();
                    data["bl-vertex-mod"] = cData.owner->getBlVertexMod();
                    data["br-vertex-mod"] = cData.owner->getBrVertexMod();
                }
                values.push_back(data);
            }

            if (!data.customChildData.empty()) {
                objJson["custom-child-data"] = values;
            }
            
            values.clear();

            for (const auto& cData : data.internalCustomColorChildData) {
                auto data = matjson::Value{};
                data["frame-name"] = cData.frameName;
            
                auto offset = matjson::Value{};
                offset["x"] = cData.offset.x;
                offset["y"] = cData.offset.y;

                data["offset"] = offset;
                data["z-order"] = cData.zOrder;
                if (cData.owner) {
                    data["scale-x"] = cData.owner->getScaleX();
                    data["scale-y"] = cData.owner->getScaleY();
                    data["rotation"] = cData.owner->getRotation();
                    data["flip-x"] = cData.owner->isFlipX();
                    data["flip-y"] = cData.owner->isFlipY();
                    data["color"] = cData.owner->getColor();
                    data["opacity"] = cData.owner->getOpacity();
                    data["tag"] = cData.owner->getTag();

                    auto position = matjson::Value{};
                    position["x"] = cData.owner->getPosition().x;
                    position["y"] = cData.owner->getPosition().y;
                    data["position"] = position;

                    data["use-vertex-mod"] = cData.owner->getUseVertexMod();
                    data["tl-vertex-mod"] = cData.owner->getTlVertexMod();
                    data["tr-vertex-mod"] = cData.owner->getTrVertexMod();
                    data["bl-vertex-mod"] = cData.owner->getBlVertexMod();
                    data["br-vertex-mod"] = cData.owner->getBrVertexMod();
                }

                values.push_back(data);
            }

            if (!data.internalCustomColorChildData.empty()) {
                objJson["internal-custom-color-child-data"] = values;
            }

            values.clear();

            for (const auto& cData : data.customColorChildData) {
                auto data = matjson::Value{};
                data["frame-name"] = cData.frameName;

                if (cData.owner) {
                    data["z-order"] = cData.owner->getZOrder();
                    data["scale-x"] = cData.owner->getScaleX();
                    data["scale-y"] = cData.owner->getScaleY();
                    data["rotation"] = cData.owner->getRotation();
                    data["flip-x"] = cData.owner->isFlipX();
                    data["flip-y"] = cData.owner->isFlipY();
                    data["color"] = cData.owner->getColor();
                    data["opacity"] = cData.owner->getOpacity();
                    data["tag"] = cData.owner->getTag();

                    auto position = matjson::Value{};
                    position["x"] = cData.owner->getPosition().x;
                    position["y"] = cData.owner->getPosition().y;
                    data["position"] = position;

                    data["use-vertex-mod"] = cData.owner->getUseVertexMod();
                    data["tl-vertex-mod"] = cData.owner->getTlVertexMod();
                    data["tr-vertex-mod"] = cData.owner->getTrVertexMod();
                    data["bl-vertex-mod"] = cData.owner->getBlVertexMod();
                    data["br-vertex-mod"] = cData.owner->getBrVertexMod();
                }

                values.push_back(data);
            }

            if (!data.customColorChildData.empty()) {
                objJson["custom-color-child-data"] = values;
            }

            values.clear();

            for (const auto& cData : data.internalCustomGlowChildData) {
                auto data = matjson::Value{};
                data["frame-name"] = cData.frameName;

                auto offset = matjson::Value{};
                offset["x"] = cData.offset.x;
                offset["y"] = cData.offset.y;

                data["offset"] = offset;
                if (cData.owner) {
                    data["z-order"] = cData.owner->getZOrder();
                    data["scale-x"] = cData.owner->getScaleX();
                    data["scale-y"] = cData.owner->getScaleY();
                    data["rotation"] = cData.owner->getRotation();
                    data["flip-x"] = cData.owner->isFlipX();
                    data["flip-y"] = cData.owner->isFlipY();
                    data["color"] = cData.owner->getColor();
                    data["opacity"] = cData.owner->getOpacity();
                    data["tag"] = cData.owner->getTag();

                    auto position = matjson::Value{};
                    position["x"] = cData.owner->getPosition().x;
                    position["y"] = cData.owner->getPosition().y;
                    data["position"] = position;

                    data["use-vertex-mod"] = cData.owner->getUseVertexMod();
                    data["tl-vertex-mod"] = cData.owner->getTlVertexMod();
                    data["tr-vertex-mod"] = cData.owner->getTrVertexMod();
                    data["bl-vertex-mod"] = cData.owner->getBlVertexMod();
                    data["br-vertex-mod"] = cData.owner->getBrVertexMod();
                }

                values.push_back(data);
            }

            if (!data.internalCustomGlowChildData.empty()) {
                objJson["internal-custom-glow-child-data"] = values;
            }

            if (objJson.size() != 0) {
                objDataJson[numToString(id)] = objJson;
            }
        }

        (void) utils::file::writeString(dirs::getGameDir() / "customSpritesSetup.json", objDataJson.dump());
    }
};*/