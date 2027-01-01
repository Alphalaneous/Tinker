#pragma once

#include "module/Module.hpp"
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <unordered_map>
#include <unordered_set>

class $module(FixCulling) {
    FixCulling();
    std::unordered_set<GameObject*>* getSection(int x, int y, bool create = false);

    std::unordered_map<GameObject*, std::vector<std::pair<int, int>>> m_spannedSections;
    // mm british wrench, need me a bo'le o' wa'er and a sarnie after this
    std::vector<std::vector<std::unique_ptr<std::unordered_set<GameObject*>>>> m_sectionSpanners;
    int m_sectionSizeX = 0;
    int m_sectionSizeY = 0;

    std::unordered_set<GameObject*> m_lastActiveObjects{};
    cocos2d::CCRect m_objectRect{};

    bool m_useBoundingBox = false;
};

class $modify(FCGJBaseGameLayer, GJBaseGameLayer) {
    $registerHooks(FixCulling)

    void updateSpannedSections(GameObject* object);
    void removeFromSpannedSections(GameObject* object);
    void addToSection(GameObject* object);
    void removeObjectFromSection(GameObject* object);
    void preUpdateVisibility(float dt);
};

class $modify(FCGameObject, GameObject) {
    $registerHooks(FixCulling)

    cocos2d::CCRect const& getObjectTextureRect();
};