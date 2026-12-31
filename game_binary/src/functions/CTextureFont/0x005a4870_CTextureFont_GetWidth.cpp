#include "CSkillsSelectWnd.h"
int __cdecl CTextureFont_GetWidth(int fontId, int character);   // definer's C++ declaration; 0x00435dc3

// 0x005a4870 CTextureFont::GetWidth (Mac, MMOBUGS; our earlier name: getCachedFontWidth): the font DLL's cached width of one character (CTextureFont_GetWidth 0x00435dc3)
#include "CTextureFont.h"
// The second name below stays on purpose: nothing calls it, but without it the link-time UI library loads its members in
// another order and ~CGaugeDrawTemplate's copy moves from 0x00570af0 (measured; the same cleanup on GetHeight
// 0x005a4930 did not). It is the real class under another name (no fields of its own), and the same code.
struct stub_0x005a4870 : public CTextureFont {
    int getCachedFontWidth(int charCode);   // 0x005a4870
};
#pragma optimize("t", on)
int stub_0x005a4870::getCachedFontWidth(int charCode) {   // 0x005a4870
    return CTextureFont_GetWidth(FontId, charCode);   // 0x00435dc3
}
int CTextureFont::GetWidth(unsigned short charCode) const {   // 0x005a4870
    return ((int (__cdecl*)(int, unsigned short))CTextureFont_GetWidth)(FontId, charCode);   // 0x00435dc3, through Mac's types (CTextureFont_GetWidth(EFontStyles, wchar_t)): with the int-typed call this function is longer (measured)
}
#pragma optimize("s", on)
