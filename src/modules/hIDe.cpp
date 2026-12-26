#include "modules/hIDe.hpp"

using namespace geode::prelude;

bool hIDe::onToggled(bool state) {
    return true;
}

bool hIDe::onSettingChanged(std::string_view key, const matjson::Value& value) {
    return true;
}

bool HDEditLevelLayer::init(GJGameLevel* level) {
    if (!EditLevelLayer::init(level)) return false;
    auto fields = m_fields.self();

    fields->m_label = static_cast<CCLabelBMFont*>(getChildByID("level-id-label"));

    auto menu = getChildByID("cvolton.betterinfo/level-id-menu");
    if (menu) {
        auto btn = menu->getChildByType<CCMenuItemSpriteExtra>();
        fields->m_label = btn->getChildByType<CCLabelBMFont>();
    }

    if (!fields->m_label || (fields->m_label && std::string_view(fields->m_label->getString()) == "ID: na")) {
        return true;
    }

    fields->m_origText = fields->m_label->getString();
    fields->m_label->setString("ID: ---------");

    schedule(schedule_selector(HDEditLevelLayer::checkShift));

    return true;
}

void HDEditLevelLayer::setIDVisible(bool visible) {
    auto fields = m_fields.self();
    if (fields->m_visible == visible) return;
    fields->m_visible = visible;

    std::string str = visible ? fields->m_origText : "ID: ---------";
    fields->m_label->setString(str.c_str());
}

void HDEditLevelLayer::checkShift(float dt) {
    setIDVisible(CCKeyboardDispatcher::get()->getShiftKeyPressed());
}

void HDLevelCell::loadFromLevel(GJGameLevel* level) {
    LevelCell::loadFromLevel(level);

    if (hIDe::getSetting<bool, "only-on-edit-level-layer">()) return;

    if (level->m_accountID != GJAccountManager::get()->m_accountID) return;
    if (level->m_stars > 0) return;

    auto fields = m_fields.self();

    fields->m_label = typeinfo_cast<CCLabelBMFont*>(m_mainLayer->getChildByID("cvolton.betterinfo/level-id-label"));
    if (!fields->m_label) return;

    fields->m_origText = fields->m_label->getString();
    fields->m_label->setString("#---------");
    
    schedule(schedule_selector(HDLevelCell::checkShift));
}

void HDLevelCell::setIDVisible(bool visible) {
    auto fields = m_fields.self();
    if (fields->m_visible == visible) return;
    fields->m_visible = visible;

    std::string str = visible ? fields->m_origText : "#---------";
    fields->m_label->setString(str.c_str());
}

void HDLevelCell::checkShift(float dt) {
    setIDVisible(CCKeyboardDispatcher::get()->getShiftKeyPressed());
}

bool HDInfoLayer::init(GJGameLevel* level, GJUserScore* user, GJLevelList* list, GJEditorSoundConfig* sounds) {
    if (!InfoLayer::init(level, user, list, sounds)) return false;

    if (hIDe::getSetting<bool, "only-on-edit-level-layer">()) return true;

    if (!level) return true;
    if (level->m_accountID != GJAccountManager::get()->m_accountID) return true;
    if (level->m_stars > 0) return true;

    auto fields = m_fields.self();

    auto menu = m_mainLayer->getChildByID("id-menu");
    if (!menu) return true;

    auto btn = menu->getChildByType<CCMenuItemSpriteExtra>();
    if (!btn) return true;

    fields->m_label = btn->getChildByType<CCLabelBMFont>();
    if (!fields->m_label) return true;

    fields->m_origText = fields->m_label->getString();
    fields->m_label->setString("ID: ---------");

    schedule(schedule_selector(HDInfoLayer::checkShift));

    return true;
}

void HDInfoLayer::setIDVisible(bool visible) {
    auto fields = m_fields.self();
    if (fields->m_visible == visible) return;
    fields->m_visible = visible;

    std::string str = visible ? fields->m_origText : "ID: ---------";
    fields->m_label->setString(str.c_str());
}

void HDInfoLayer::checkShift(float dt) {
    setIDVisible(CCKeyboardDispatcher::get()->getShiftKeyPressed());
}

void HDCommentCell::loadFromComment(GJComment* comment) {
    CommentCell::loadFromComment(comment);

    if (hIDe::getSetting<bool, "only-on-edit-level-layer">()) return;

    if (!comment) return;
    if (comment->m_accountID != GJAccountManager::get()->m_accountID) return;

    auto saved = GameLevelManager::get()->getSavedLevel(comment->m_levelID);
    if (!saved || (saved && saved->m_accountID != GJAccountManager::get()->m_accountID || saved->m_stars > 0)) return;

    auto fields = m_fields.self();
    auto mainMenu = m_mainLayer->getChildByID("main-menu");
    if (!mainMenu) return;

    auto btn = static_cast<CCMenuItemSpriteExtra*>(mainMenu->getChildByID("level-id-button"));
    if (!btn) return;

    fields->m_labelButtonSpr = typeinfo_cast<ButtonSprite*>(btn->getNormalImage());
    if (!fields->m_labelButtonSpr) return;

    fields->m_origText = fields->m_labelButtonSpr->m_label->getString();
    fields->m_labelButtonSpr->setString("---------");
    btn->setContentSize(fields->m_labelButtonSpr->getScaledContentSize());
    fields->m_labelButtonSpr->setPosition(fields->m_labelButtonSpr->getScaledContentSize() / 2.f);

    schedule(schedule_selector(HDCommentCell::checkShift));
}

void HDCommentCell::setIDVisible(bool visible) {
    auto fields = m_fields.self();
    if (fields->m_visible == visible) return;
    fields->m_visible = visible;

    std::string str = visible ? fields->m_origText : "---------";
    fields->m_labelButtonSpr->setString(str.c_str());
    fields->m_labelButtonSpr->getParent()->setContentSize(fields->m_labelButtonSpr->getScaledContentSize());
    fields->m_labelButtonSpr->setPosition(fields->m_labelButtonSpr->getScaledContentSize() / 2.f);
}

void HDCommentCell::checkShift(float dt) {
    setIDVisible(CCKeyboardDispatcher::get()->getShiftKeyPressed());
}