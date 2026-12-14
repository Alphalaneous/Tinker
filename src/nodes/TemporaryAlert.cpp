#include "nodes/TemporaryAlert.hpp"
#include "nodes/AnimatedNotification.hpp"

using namespace geode::prelude;

namespace tinker::ui {

TemporaryAlert* TemporaryAlert::create(geode::Function<void()> onConfirm, std::string alertID, std::string labelText, geode::ZStringView yes, geode::ZStringView no, std::string yesNotif, std::string noNotif) {
    auto ret = new TemporaryAlert();
    if (ret->init(std::move(onConfirm), std::move(alertID), std::move(labelText), yes, no, std::move(yesNotif), std::move(noNotif))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void TemporaryAlert::dismissAlert(geode::ZStringView id) {
    Mod::get()->setSavedValue(fmt::format("TemporaryAlert/{}/dismissed", id), true);
    Dismissed(id).send();
}

bool TemporaryAlert::init(geode::Function<void()> onConfirm, std::string alertID, std::string labelText, geode::ZStringView yes, geode::ZStringView no, std::string yesNotif, std::string noNotif) {
    m_onConfirm = std::move(onConfirm);
    m_alertID = std::move(alertID);
    m_yesNotif = std::move(yesNotif);
    m_noNotif = std::move(noNotif);

    setVisible(false);
    
    auto bg = geode::NineSlice::create("simple-popup-square.png"_spr);
    bg->setLayout(SimpleColumnLayout::create()
        ->setGap(5.f)
        ->setPadding({7.f, 7.f, 7.f, 7.f})
        ->setMainAxisScaling(AxisScaling::Fit)
        ->setCrossAxisScaling(AxisScaling::Fit)
    );
    bg->setID("background"_spr);
    bg->setZOrder(500);

    auto label = geode::Label::create(std::move(labelText), "bigFont.fnt");
    label->setScale(0.4f);
    label->setID("info-label"_spr);

    bg->addChild(label);

    auto buttonContainer = CCNode::create();
    buttonContainer->setLayout(SimpleRowLayout::create()
        ->setGap(5.f)
        ->setMainAxisScaling(AxisScaling::Fit)
        ->setCrossAxisScaling(AxisScaling::Fit)
    );
    buttonContainer->setID("button-container"_spr);

    auto yesBtnSpr = ButtonSprite::create(yes.c_str(), 150.f, 50.f, 0.8f, false, "bigFont.fnt", "GJ_button_01.png", 32.f);
    auto yesBtn = geode::Button::createWithNode(yesBtnSpr, [this] (auto sender) {
        tinker::ui::AnimatedNotification::create(m_yesNotif, 3.f)->show();
        if (m_onConfirm) {
            m_onConfirm();
        }

        tinker::ui::TemporaryAlert::dismissAlert(m_alertID);
    });
    yesBtn->setScale(0.5f);
    yesBtn->setID("yes-button"_spr);

    buttonContainer->addChild(yesBtn);

    auto noBtnSpr = ButtonSprite::create(no.c_str(), 150.f, 50.f, 0.8f, false, "bigFont.fnt", "GJ_button_04.png", 32.f);
    auto noBtn = geode::Button::createWithNode(noBtnSpr, [this] (auto sender) {
        tinker::ui::AnimatedNotification::create(m_noNotif, 3.f)->show();
        
        tinker::ui::TemporaryAlert::dismissAlert(m_alertID);
    });
    noBtn->setScale(0.5f);
    noBtn->setID("no-button"_spr);

    buttonContainer->addChild(noBtn);

    buttonContainer->updateLayout();

    bg->addChild(buttonContainer);

    bg->updateLayout();

    addChild(bg);

    setContentSize(bg->getContentSize());
    setZOrder(1000);
    
    bg->setPosition(getContentSize() / 2.f);

    addEventListener(Dismissed(m_alertID), [this] {
        setVisible(false);
    });

    return true;
}

void TemporaryAlert::setVisible(bool visible) {
    if (visible) {
        bool dismissedAlert = Mod::get()->getSavedValue<bool>(fmt::format("TemporaryAlert/{}/dismissed", m_alertID), false);
        if (dismissedAlert) {
            CCNode::setVisible(false);
            return;
        }
    }
    CCNode::setVisible(visible);
}

}