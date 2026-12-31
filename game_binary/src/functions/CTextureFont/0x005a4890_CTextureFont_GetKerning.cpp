#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"
int __cdecl CTextureFont_GetKerning(int a, int b, int c);   // definer's C++ declaration; 0x00435e49

// 0x005a4890 CTextureFont::GetKerning (MMOBUGS; our earlier name: GetCharacterWidth): the font DLL's kerning (CTextureFont_GetKerning 0x00435e49), passed the first character twice; the second argument is not read
#include "CTextureFont.h"
#pragma optimize("t", on)
int CTextureFont::GetKerning(unsigned short charCode, unsigned short unused) const {   // 0x005a4890
    return ((int (__cdecl*)(int, unsigned short, unsigned short))CTextureFont_GetKerning)(FontId, charCode, charCode);   // 0x00435e49, through Mac's types (CTextureFont_GetKerning(EFontStyles, wchar_t, wchar_t)): with the int-typed call this function is longer (measured)
}
#pragma optimize("s", on)
