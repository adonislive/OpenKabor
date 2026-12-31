#include "CSkillsSelectWnd.h"
int __cdecl CTextureFont_GetHeight(int fontId);   // definer's C++ declaration; 0x00435e3d

// 0x005a4930 CTextureFont::GetHeight (Mac, MMOBUGS, Zeal): the font DLL's height for FontId (CTextureFont_GetHeight 0x00435e3d)
#include "CTextureFont.h"
#pragma optimize("t", on)
int CTextureFont::GetHeight() const {   // 0x005a4930
    return CTextureFont_GetHeight(FontId);   // 0x00435e3d
}
#pragma optimize("s", on)
