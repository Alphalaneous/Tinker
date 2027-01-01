#include "modules/fixes/FixCulling.hpp"

using namespace geode::prelude;

std::unordered_set<GameObject*>* FixCulling::getSection(int x, int y, bool create) {
    if (x < 0 || y < 0) return nullptr;

    if (x >= m_sectionSizeX || y >= m_sectionSizeY) {
        if (!create) return nullptr;

        if (x >= m_sectionSizeX) {
            m_sectionSpanners.resize(x + 1);
            m_sectionSizeX = x + 1;
        }

        for (auto& column : m_sectionSpanners) {
            if (y >= column.size()) {
                column.resize(y + 1);
                m_sectionSizeY = y + 1;
            }
        }
    }

    auto& section = m_sectionSpanners[x][y];

    if (!section && create) {
        section = std::make_unique<std::unordered_set<GameObject*>>();
    }

    return section.get();
}

FixCulling::FixCulling() {
    m_lastActiveObjects.reserve(500);
}

cocos2d::CCRect const& FCGameObject::getObjectTextureRect() {
    auto module = FixCulling::get();
    if (!FixCulling::get()->m_useBoundingBox) {
        return GameObject::getObjectTextureRect();
    }
    
    module->m_objectRect = boundingBox();
    return module->m_objectRect;
}

void FCGJBaseGameLayer::updateSpannedSections(GameObject* object) {
    auto module = FixCulling::get();

    removeFromSpannedSections(object);

    auto column = object->m_outerSectionIndex;
    auto row = object->m_middleSectionIndex;

    auto bounds = object->boundingBox();

    int left = std::max(bounds.getMinX(), 0.f) * m_sectionXFactor;
    int right = std::max(bounds.getMaxX(), 0.f) * m_sectionXFactor;
    int bottom = std::max(bounds.getMinY(), 0.f) * m_sectionYFactor;
    int top = std::max(bounds.getMaxY() + 90.f, 0.f) * m_sectionYFactor;

    auto& sections = module->m_spannedSections[object];

    for (int x = left; x <= right; x++) {
        for (int y = bottom; y <= top; y++) {
            if (x == column && y == row) continue;

            sections.push_back({x, y});

            auto section = module->getSection(x, y, true);
            section->insert(object);
        }
    }

    if (sections.empty()) {
        module->m_spannedSections.erase(object);
    }
}

void FCGJBaseGameLayer::removeFromSpannedSections(GameObject* object) {
    auto module = FixCulling::get();

    auto it = module->m_spannedSections.find(object);
    if (it == module->m_spannedSections.end()) return;

    for (auto [x, y] : it->second) {
        auto section = module->getSection(x, y);
        if (!section) continue;

        section->erase(object);
    }

    module->m_spannedSections.erase(it);
}

void FCGJBaseGameLayer::addToSection(GameObject* object) {
    GJBaseGameLayer::addToSection(object);
    updateSpannedSections(object);
}

void FCGJBaseGameLayer::removeObjectFromSection(GameObject* object) {
    removeFromSpannedSections(object);
    GJBaseGameLayer::removeObjectFromSection(object);
}

void pushCounted(std::vector<GameObject*>& objects, int& count, int& index, GameObject* object){
    if (count < index) {
        objects[count] = object;
    }
    else {
        objects.push_back(object);
        index++;
    }
    count++;
}

void FCGJBaseGameLayer::preUpdateVisibility(float dt) {
    if (m_isEditor) {
        auto editor = static_cast<LevelEditorLayer*>(static_cast<GJBaseGameLayer*>(this));
        if (editor->m_playbackMode == PlaybackMode::Playing) {
            GJBaseGameLayer::preUpdateVisibility(dt);
            return;
        }
    }

    auto module = FixCulling::get();

    bool objectsDeactivated = m_objectsDeactivated;
    m_objectsDeactivated = false;

    auto batchNodes = m_batchNodes;
    m_batchNodes = CCArray::create();

    module->m_useBoundingBox = true;
    GJBaseGameLayer::preUpdateVisibility(dt);
    module->m_useBoundingBox = false;

    m_batchNodes = batchNodes;

    auto start = -m_objectLayer->getPosition() * (1.f / m_objectLayer->getScale());
    auto view = CCRect{start, {m_cameraWidth, m_cameraHeight}};

    for (auto object : module->m_lastActiveObjects) {
        object->m_shouldDeactivate = true;
    }

    module->m_lastActiveObjects.clear();

    for (int x = m_leftSectionIndex; x <= m_rightSectionIndex; x++) {
        for (int y = m_bottomSectionIndex; y <= m_topSectionIndex; y++) {
            auto section = module->getSection(x, y);
            if (!section) continue;

            for (auto object : *section) {
                bool sectionActive =
                    object->m_outerSectionIndex >= m_leftSectionIndex &&
                    object->m_outerSectionIndex <= m_rightSectionIndex &&
                    object->m_middleSectionIndex >= m_bottomSectionIndex &&
                    object->m_middleSectionIndex <= m_topSectionIndex;

                if (sectionActive || object->m_skipVisibilityCulling || !object->m_shouldDeactivate) {
                    continue;
                }

                if (object->m_isGroupDisabled) {
                    object->m_shouldDeactivate = true;
                    continue;
                }

                auto rect = object->boundingBox();

                bool rectVisible = !(
                    view.getMaxX() < rect.getMinX() ||
                    rect.getMaxX() < view.getMinX() ||
                    view.getMaxY() < rect.getMinY() ||
                    rect.getMaxY() + 90.f < view.getMinY()
                );

                if (!rectVisible) {
                    object->m_shouldDeactivate = true;
                    continue;
                }

                object->m_shouldDeactivate = false;
                pushCounted(m_activeObjects, m_activeObjectsCount, m_activeObjectsIndex, object);
                module->m_lastActiveObjects.insert(object);
            }
        }
    }

    for (auto node : m_batchNodes->asExt<CCNode>()) {
        node->updateChildIndexes();
    }
}