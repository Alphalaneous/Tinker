#pragma once

#include <Geode/ui/Button.hpp>
#include <Geode/ui/SimpleAxisLayout.hpp>
#include <vector>

namespace tinker::ui {

class PageLayer : public cocos2d::CCNode {
public:
    using CCNode::addChild;
    using CCNode::removeChild;

    static PageLayer* create();

    void addChild(CCNode* child, int zOrder, int tag) override;
    void removeChild(CCNode* child, bool cleanup) override;
    void removeAllChildrenWithCleanup(bool cleanup) override;

    void setContentSize(const cocos2d::CCSize& size) override;
    void onEnter() override;
    void onExit() override;

    void updateFit();
    void goToPage(int page);
    void setArrowScale(float scale);
    void setPageButtonOffset(float offset);
    void setGap(float gap);

protected:
    bool init() override;

    int m_page = 0;
    bool m_initialized = false;
    float m_widthOffset = 0.f;
    float m_pageButtonsOffset = 0.f;
    float m_gap = 5.f;

    CCNode* m_contentContainer = nullptr;
    CCNode* m_navigationContainer = nullptr;
    geode::Ref<geode::SimpleAxisLayout> m_layout = nullptr;

    geode::Button* m_prevButton = nullptr;
    geode::Button* m_nextButton = nullptr;

    std::unordered_map<int, std::vector<CCNode*>> m_pages{};
};


}