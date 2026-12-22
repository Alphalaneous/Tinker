#include "nodes/SearchField.hpp"
#include "modules/StatusBar.hpp"
#include "modules/UIScaling.hpp"
#include <alphalaneous.alphas-ui-pack/Utils.hpp>
//#include <smjs.object-collab/object_collab_optional.hpp>
#define FTS_FUZZY_MATCH_IMPLEMENTATION
#include <Geode/external/fts/fts_fuzzy_match.h>
#include "utils/String.hpp"
#include "modules/ObjectSearch.hpp"
#include "modules/ScrollableObjects.hpp"
#include "misc/ObjectNames.hpp"

using namespace geode::prelude;

namespace tinker::ui {

Result<SearchField::ItemInformation&> SearchField::infoForID(unsigned int id) {
    auto objectSearch = ObjectSearch::get();
    auto iter = objectSearch->m_items.find(id);
    if (iter == objectSearch->m_items.end()) return geode::Err("item not found");

    return geode::Ok(iter->second);
}

ZStringView SearchField::nameForInfo(ItemInformation& item) {
    if (!item.name.empty()) return item.name;

    if (item.id >= 100000000) {
        /*auto registryRes = object_collab::getOptionalRegister();
        if (registryRes) {
            auto registry = registryRes.unwrap();
            auto& info = registry[item.id];

            item.name = ObjectNames::get()->deduceFromID(info.id);
        }
        else {*/
            item.name = "Unknown";
        //}
    }
    else {
        item.name = ObjectNames::get()->getName(item.id).unwrapOrDefault();
    }

    return item.name;
}

CCArray* SearchField::generateItemArrayForSearch(const std::string& search) {
    auto objectSearch = ObjectSearch::get();
    auto arr = CCArray::createWithCapacity(objectSearch->m_orderedItems.size());

    auto lower = geode::utils::string::toLower(search);
    geode::utils::string::trimIP(lower);

    if (lower.empty()) {
        for (const auto& item : objectSearch->m_orderedItems) {
            if (!item->item) continue;
            arr->addObject(item->item);
        }
        return arr;
    }

    if (lower.starts_with("id:")) {
        auto parts = tinker::utils::string::split(lower, ":");
        if (parts.size() == 2) {
            auto numRes = numFromString<int>(geode::utils::string::trim(parts[1]));
            if (numRes.isOk()) {
                int id = numRes.unwrap();

                auto info = infoForID(id);
                if (info) arr->addObject(info.unwrap().item);
            }
            else {
                /*auto registryRes = object_collab::getOptionalRegister();
                if (registryRes) {
                    auto registry = registryRes.unwrap();
                    for (auto& [k, v] : registry) {
                        if (v.id == parts[1]) {
                            auto info = infoForID(k);
                            if (info) arr->addObject(info.unwrap().item);
                        }
                    }
                }*/
            }
        }
    }
    else if (lower.starts_with("exact:")) {
        auto parts = tinker::utils::string::split(lower, ":", 2);
        if (parts.size() == 2) {
            for (auto& [k, v] : objectSearch->m_items) {
                auto lowerV = geode::utils::string::toLower(nameForInfo(v));
                if (lowerV == geode::utils::string::trim(parts[1])) {
                    auto info = infoForID(k);
                    if (info) arr->addObject(info.unwrap().item);
                }
            }
        }
    }
    else {
        struct NameScore {
            unsigned int id = 0;
            std::string name = "";
            int score = 0;
        };

        std::vector<NameScore> nameScores{};

        auto queryWords = geode::utils::string::split(lower, " ");

        for (auto& [k, v] : objectSearch->m_items) {
            auto nameWords = geode::utils::string::split(geode::utils::string::toLower(nameForInfo(v)), " ");

            int totalScore = 0;
            bool matches = true;

            for (const auto& queryWord : queryWords) {
                bool found = false;
                int bestScore = INT_MIN;

                for (const auto& nameWord : nameWords) {
                    int score = 0;

                    if (fts::fuzzy_match(queryWord.c_str(), nameWord.c_str(), score)) {
                        found = true;
                        bestScore = std::max(bestScore, score);
                    }
                }

                if (!found) {
                    matches = false;
                    break;
                }

                totalScore += bestScore;
            }

            if (matches) {
                nameScores.push_back({k, nameForInfo(v), totalScore});
            }
        }

        std::unordered_map<unsigned int, std::vector<ItemInformation>> sections{};
        std::vector<std::vector<ItemInformation>*> sectionsVec{};

        if (!nameScores.empty()) {
            std::sort(nameScores.begin(), nameScores.end(), [&](const auto& a, const auto& b) {
                return a.score > b.score;
            });

            for (const auto& score : nameScores) {
                auto infoRes = infoForID(score.id);
                if (infoRes) {
                    auto& info = infoRes.unwrap();
                    auto& section = sections[info.tabIndex];
                    section.push_back(info);
                }
            }

            for (auto& [k, v] : sections) {
                sectionsVec.push_back(&v);
            }

            std::sort(sectionsVec.begin(), sectionsVec.end(), [&](const auto& a, const auto& b) {
                return a->size() > b->size();
            });

            for (const auto& section : sectionsVec) {
                for (const auto& item : *section) {
                    arr->addObject(item.item);
                }
            }
        }
    }
    return arr;
}

SearchField* SearchField::create() {
    auto ret = new SearchField();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool SearchField::init() {
    if (!CCNode::init()) return false;

    auto objectSearch = ObjectSearch::get();

    setAnchorPoint({0.5f, 0.f});
    setContentSize({300.f, 45.f});

    m_searchInput = geode::TextInput::create(getContentWidth() - 55.f, "Search...");
    m_searchInput->setCommonFilter(CommonFilter::Any);
    m_searchInput->setPosition({6.f + m_searchInput->getContentWidth() / 2.f, getContentHeight() / 2.f});
    m_searchInput->setID("search-input"_spr);
    m_searchInput->setCallback([this, objectSearch] (const std::string& str) {
        auto arr = generateItemArrayForSearch(str);

        auto cols = GameManager::get()->getIntGameVariable(GameVar::EditorButtonsPerRow);
        auto rows = GameManager::get()->getIntGameVariable(GameVar::EditorButtonRows);

        objectSearch->m_searchBar->loadFromItems(arr, cols, rows, false);
    });

    m_searchInput->setKeyboardOffsetCallback([this] (float offset) {
        m_yPosition = m_searchInput->getParent()->convertToWorldSpace(m_searchInput->getPosition()).y + offset;
    }); 

    m_searchInput->setFocusCallback([this] (geode::TextInput::FocusState state) {
        m_inputFocused = state == geode::TextInput::FocusState::Focused;
        if (!m_inputFocused) {
            m_yPosition = 0.f;
        }
    });

    m_searchBG = geode::NineSlice::create("GJ_square02.png");
    m_searchBG->setAnchorPoint({0.f, 0.f});
    m_searchBG->setContentSize(getContentSize());
    m_searchBG->setID("background"_spr);

    addChild(m_searchBG);

    m_searchBG->addChild(m_searchInput);

    setScale(0.6f);

    m_clearButton = geode::Button::createWithSpriteFrameName("GJ_longBtn07_001.png", [this] (auto sender) {
        m_lockClose = true;
        m_searchInput->setString("", true);
        m_searchInput->focus();
    });
    m_clearButton->setID("clear-button"_spr);

    m_clearButton->setSelectCallback([this] (auto sender) {
        m_lockClose = true;
        m_searchInput->focus();
    });

    m_clearButton->setPosition({getContentWidth() - 6.f - m_clearButton->getContentWidth() / 2.f, getContentHeight() / 2.f});
    m_searchBG->addChild(m_clearButton);

    m_tabBG = geode::NineSlice::create("square02b_001.png");
    m_tabBG->setOpacity(127);
    m_tabBG->setColor({0, 0, 0});
    m_tabBG->setID("floating-tab-background"_spr);

    return true;
}

void SearchField::unfocus() {
    m_searchInput->unfocus();
    m_inputFocused = false;
    m_yPosition = 0.f;
}

void SearchField::focus() {
    m_searchInput->focus();
    m_inputFocused = true;
}

void SearchField::onEnter() {
    CCNode::onEnter();
    CCTouchDispatcher::get()->addTargetedDelegate(this, -120, true);
    scheduleUpdate();
}

void SearchField::onExit() {
    CCNode::onExit();
    CCTouchDispatcher::get()->removeDelegate(this);
    unscheduleUpdate();
}

void SearchField::update(float dt) {
    float yPos = 0.f;

    if (auto node = EditorUI::get()->getChildByID("build-tabs-menu")) {
        yPos = node->boundingBox().getMaxY() + 5.f * UIScaling::getToolbarScale();
    }

    if (m_inputFocused) {
        yPos = std::max(m_yPosition, yPos);
    }

    setPositionY(yPos);
    offsetTab(m_inputFocused && m_yPosition > 0.f);
}

bool SearchField::touchBegan(Touch* touch) {
    if (m_inputFocused) return true;
    if (!nodeIsVisible(this) || !alpha::utils::isPointInsideNode(this, touch->getLocation())) return false;
    return true;
}

void SearchField::offsetTab(bool offset) {
    if (m_tabOffset == offset) return;
    m_tabOffset = offset;

    auto tab = ObjectSearch::get()->m_searchBar;
    
    if (offset) {
        auto winSize = CCDirector::get()->getWinSize();

        float heightOffset = 2.f;
        if (ScrollableObjects::isEnabled()) {
            heightOffset = ScrollableObjects::getSetting<float, "y-offset">();
        }

        tab->setPositionY(winSize.height - tab->getScaledContentHeight() - 10.f);
        
        m_tabBG->setContentSize(tab->getScaledContentSize() + CCSize{0.f, 10.f - heightOffset * tab->getScale() + 2.f});
        m_tabBG->setPosition(tab->getPosition() + CCPoint{0.f, tab->getScaledContentHeight() / 2.f});
        tab->setZOrder(20);
        m_tabBG->setZOrder(19);

        m_tabBG->removeFromParent();

        EditorUI::get()->addChild(m_tabBG);
    }
    else {
        if (m_lockClose) return;

        float toolbarOffset = 0.f;
        if (::StatusBar::isEnabled()) {
            toolbarOffset = ::StatusBar::get()->m_toolbarOffset;
        }

        tab->setPositionY(toolbarOffset);

        m_tabBG->removeFromParent();

        tab->setZOrder(10);
    }
}

}