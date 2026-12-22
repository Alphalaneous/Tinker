#pragma once

#include <Geode/cocos/cocoa/CCArray.h>
#include <Geode/ui/Button.hpp>
#include <Geode/ui/NineSlice.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/utils/ZStringView.hpp>
#include <Geode/utils/cocos.hpp>
#include <Geode/Result.hpp>
#include <Geode/binding/CCTextInputNode.hpp>
#include <Geode/binding/CreateMenuItem.hpp>
#include <Geode/cocos/base_nodes/CCNode.h>
#include <alphalaneous.alphas-ui-pack/API.hpp>

using namespace alpha::prelude;

namespace tinker::ui {

class SearchField : public cocos2d::CCNode, public TouchDelegate {
public:
    struct ItemInformation {
        geode::Ref<CreateMenuItem> item = nullptr;
        int id = 0;
        int tabIndex = 0;
        std::string name = "";
    };
    
    static SearchField* create();

    void onEnter() override;
    void onExit() override;
    void update(float dt) override;
    bool touchBegan(Touch* touch) override;

    void unfocus();
    void focus();

    void offsetTab(bool offset);

    geode::ZStringView nameForInfo(ItemInformation& item);
    cocos2d::CCArray* generateItemArrayForSearch(const std::string& search);

protected:
    bool init() override;

    geode::Result<ItemInformation&> infoForID(unsigned int id);

    geode::TextInput* m_searchInput = nullptr;
    geode::Ref<geode::NineSlice> m_searchBG = nullptr;
    geode::Button* m_clearButton = nullptr;
    geode::Ref<geode::NineSlice> m_tabBG = nullptr;

    float m_yPosition = 0.f;
    bool m_lockClose = false;
    bool m_inputFocused = false;
    bool m_tabOffset = false;
};

}