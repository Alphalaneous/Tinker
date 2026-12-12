#pragma once

#include <Geode/utils/ZStringView.hpp>
#include <Geode/utils/function.hpp>
#include <Geode/cocos/base_nodes/CCNode.h>

namespace tinker::ui {

class TemporaryAlert : public cocos2d::CCNode {
public:
    static TemporaryAlert* create(geode::Function<void()> onConfirm, std::string alertID, std::string labelText, geode::ZStringView yes, geode::ZStringView no, std::string yesNotif, std::string noNotif);

    void setVisible(bool visible) override;

protected:
    bool init(geode::Function<void()> onConfirm, std::string alertID, std::string labelText, geode::ZStringView yes, geode::ZStringView no, std::string yesNotif, std::string noNotif);

    std::string m_alertID = "";
    std::string m_yesNotif = "";
    std::string m_noNotif = "";

    geode::Function<void()> m_onConfirm = nullptr;
};

}