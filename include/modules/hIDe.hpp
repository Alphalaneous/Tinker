#pragma once

#include "module/Module.hpp"
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/modify/InfoLayer.hpp>
#include <Geode/modify/CommentCell.hpp>

class $module(hIDe, true) {
    bool onToggled(bool state);
    bool onSettingChanged(std::string_view key, const matjson::Value& value);
};

class $modify(HDEditLevelLayer, EditLevelLayer) {
    $registerHooks(hIDe, true)

    struct Fields {
        std::string m_origText = "";
        cocos2d::CCLabelBMFont* m_label = nullptr;
        bool m_visible = false;
    };

    static void _onModify(auto& self) {
        (void) self.setHookPriority("EditLevelLayer::init", -10000);
    }
    
    bool init(GJGameLevel* level);
    void setIDVisible(bool visible);
    void checkShift(float dt);
};

class $modify(HDLevelCell, LevelCell) {
    $registerHooks(hIDe)

    struct Fields {
        std::string m_origText = "";
        cocos2d::CCLabelBMFont* m_label = nullptr;
        bool m_visible = false;
    };

    void loadFromLevel(GJGameLevel* level);
    void setIDVisible(bool visible);
    void checkShift(float dt);
};

class $modify(HDInfoLayer, InfoLayer) {
    $registerHooks(hIDe)

    struct Fields {
        std::string m_origText = "";
        cocos2d::CCLabelBMFont* m_label = nullptr;
        bool m_visible = false;
    };

    bool init(GJGameLevel* p0, GJUserScore* p1, GJLevelList* p2, GJEditorSoundConfig* p3);
    void setIDVisible(bool visible);
    void checkShift(float dt);
};

class $modify(HDCommentCell, CommentCell) {
    $registerHooks(hIDe)

    struct Fields {
        std::string m_origText = "";
        ButtonSprite* m_labelButtonSpr = nullptr;
        bool m_visible = false;
    };

    void loadFromComment(GJComment* comment);
    void setIDVisible(bool visible);
    void checkShift(float dt);
};