// 0x005a4a30 CTextureFont::DrawWrappedText, the rect form (Mac, MMOBUGS, Zeal game_ui.h:814-816; our earlier name: DrawFormattedText):
// the font DLL draws the text in textRect, clipped (CCachedFont_DrawWrappedText 0x00435d02)

#include "CXStr.h"
#include "CXRect.h"
#include "CTextureFont.h"

struct CXRect_d02 {   // the definer's parameter type (0x00435d02)
    int left, top, right, bottom;
};
int __cdecl CCachedFont_DrawWrappedText(int p1, CXStr str, CXRect_d02 r1, CXRect_d02 r2, int p5, int p6, int p7);   // the definer's declaration (?CCachedFont_DrawWrappedText@@YAHHVCXStr@@UCXRect_d02@@1HHH@Z, 0x00435d02)

#pragma optimize("t", on)
int CTextureFont::DrawWrappedText(CXStr text, CXRect textRect, CXRect clipRect, unsigned long color, unsigned short flags, int alpha) const   // 0x005a4a30
{
    text.SetEncoding(1);
    return ((int (__cdecl*)(int, CXStr, CXRect, CXRect, unsigned long, unsigned short, int))CCachedFont_DrawWrappedText)(FontId, text, textRect, clipRect, color, flags, alpha);   // 0x00435d02 (its definer takes CXRect_d02, the same 16 bytes; colour and flags typed as Mac's CCachedFont_DrawWrappedText takes them, unsigned long and unsigned short: with int the code differs, measured)
}
#pragma optimize("", on)
