#include "modules/SelectionLineFix.hpp"

void SLFEditorUI::draw() {
    if (m_swipeActive) glLineWidth(1);
    EditorUI::draw();
}