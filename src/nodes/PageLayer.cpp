#include "nodes/PageLayer.hpp"
#include "modules/RepeatingEditorButtons.hpp"

using namespace geode::prelude;

namespace tinker::ui {

PageLayer* PageLayer::create() {
    auto ret = new PageLayer();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool PageLayer::init() {
    setAnchorPoint({0.5f, 0.5f});

    m_layout = SimpleRowLayout::create()
        ->setGap(m_gap)
        ->setMainAxisScaling(AxisScaling::Fit)
        ->setCrossAxisScaling(AxisScaling::Fit);

    m_contentContainer = CCNode::create();
    m_contentContainer->setAnchorPoint({0.5f, 0.5f});
    m_contentContainer->setLayout(m_layout);
    m_contentContainer->setID("content-container"_spr);

    CCNode::addChild(m_contentContainer, 0, -1);

    m_navigationContainer = CCNode::create();
    m_navigationContainer->setAnchorPoint({0.5f, 0.5f});
    m_navigationContainer->setLayout(SimpleRowLayout::create()
        ->setMainAxisAlignment(MainAxisAlignment::Between)
        ->setMainAxisScaling(AxisScaling::None)
        ->setCrossAxisScaling(AxisScaling::Fit)
    );

    m_prevButton = geode::Button::createWithSpriteFrameName("GJ_arrow_02_001.png", [this] (auto sender) {
        m_page--;
        if (m_page <= -1) {
            m_page = m_pages.size() - 1;
        }
        goToPage(m_page);
    });
    m_prevButton->setID("previous-button"_spr);

    m_nextButton = geode::Button::createWithSpriteFrameName("GJ_arrow_02_001.png", [this] (auto sender) {
        m_page++;
        if (m_page >= m_pages.size()) {
            m_page = 0;
        }
        goToPage(m_page);
    });
    static_cast<CCSprite*>(m_nextButton->getDisplayNode())->setFlipX(true);
    m_nextButton->setID("next-button"_spr);

    RepeatingEditorButtons::setRepeatable(m_prevButton, true);
    RepeatingEditorButtons::setRepeatable(m_nextButton, true);

    m_widthOffset = m_prevButton->getScaledContentWidth() + m_nextButton->getScaledContentHeight();

    m_navigationContainer->addChild(m_prevButton);
    m_navigationContainer->addChild(m_nextButton);
    m_navigationContainer->setID("navigation-container"_spr);

    CCNode::addChild(m_navigationContainer, 1, -1);

    m_initialized = true;

    return true;
}

void PageLayer::addChild(CCNode* child, int zOrder, int tag) {
    m_contentContainer->addChild(child, zOrder, tag);

    updateFit();
}

void PageLayer::removeChild(CCNode* child, bool cleanup) {
    m_contentContainer->removeChild(child, cleanup);

    updateFit();
}

void PageLayer::removeAllChildrenWithCleanup(bool cleanup) {
    m_contentContainer->removeAllChildrenWithCleanup(cleanup);
    
    updateFit();
}

void PageLayer::setArrowScale(float scale) {
    m_prevButton->setScale(scale);
    m_nextButton->setScale(scale);

    m_widthOffset = m_prevButton->getScaledContentWidth() + m_nextButton->getScaledContentHeight();
    updateFit();
}

void PageLayer::goToPage(int page) {
    if (m_pages.empty()) return;

    m_page = std::clamp(page, 0, static_cast<int>(m_pages.size() - 1));

    for (auto child : m_contentContainer->getChildrenExt()) {
        child->setVisible(false);
    }

    for (auto node : m_pages[m_page]) {
        node->setVisible(true);
    }

    m_contentContainer->updateLayout();
}

void PageLayer::setPageButtonOffset(float offset) {
    m_pageButtonsOffset = offset;
    m_navigationContainer->setPositionY(getContentHeight() / 2.f + offset);
}

void PageLayer::setGap(float gap) {
    m_gap = gap;
    m_layout->setGap(gap);

    updateFit();
}

void PageLayer::updateFit() {
    m_pages.clear();

    float availableWidth = getContentWidth() - m_widthOffset - m_gap * 2.f;

    float usedWidth = 0.f;
    int idx = 0;

    for (auto child : m_contentContainer->getChildrenExt()) {
        if ((usedWidth - m_gap) + child->getScaledContentWidth() > availableWidth) {
            idx++;
            usedWidth = 0.f;
        }

        usedWidth += (child->getScaledContentWidth() + m_gap);
        m_pages[idx].push_back(child);
    }

    m_navigationContainer->setVisible(m_pages.size() > 1);

    goToPage(m_page);
}

void PageLayer::setContentSize(const cocos2d::CCSize& size) {
    CCNode::setContentSize(size);
    if (!m_initialized) return;

    m_navigationContainer->setContentSize(size);
    m_navigationContainer->setPosition(size / 2.f + CCPoint{0.f, m_pageButtonsOffset});

    m_navigationContainer->updateLayout();

    m_contentContainer->setContentSize(size);
    m_contentContainer->setPosition(size / 2.f);

    updateFit();
}

void PageLayer::onEnter() {
    CCNode::onEnter();
}

void PageLayer::onExit() {
    CCNode::onExit();
}


}