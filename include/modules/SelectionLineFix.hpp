#pragma once

#include <Geode/modify/EditorUI.hpp>

/*
    Fix line width leak causing wide selection lines in the editor.
    Added by StarryDawn72
*/
class $modify(SLFEditorUI, EditorUI) {
    void draw();
};