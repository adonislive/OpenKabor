// 0x005a1030 CXWndManager::SetSystemFont (Mac, MMOBUGS EQClasses.h:5132 void SetSystemFont(CTextureFont*)): adds the font (AddFont 0x005a0e10)
// and makes it the system font
#include "CXWndManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CXWndManager::SetSystemFont(CTextureFont* font) {   // 0x005a1030
    AddFont(font);   // 0x005a0e10
    SystemFont = font;
}
