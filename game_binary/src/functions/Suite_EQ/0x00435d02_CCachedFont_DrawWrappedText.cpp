
// 0x00435d02 CCachedFont_DrawWrappedText
// Mac (__Z27CCachedFont_DrawWrappedText11EFontStyles5CXStr6CXRectS1_mti) and PPC
// (CCachedFont_DrawWrappedText__F11EFontStyles5CXStr6CXRect6CXRectUlUsi), seven parameters as ours; ours:
// DrawFormattedTextImpl. It hands the text to t3dDeferCachedTextW (the pointer at 0x007f9bf8).
// Caller: CTextureFont::DrawWrappedText 0x005a4a30. One of the Suite_EQ module's free functions.
// Wrapper that forwards params to indirect call, with CXStr copy + SEH
#pragma optimize("s", on)

struct CXRect_d02 {
    int left, top, right, bottom;
};

#include "CXStr.h"
#include "EQGfx_Dx8.h"   // t3dDeferCachedTextW

extern "C" int (__cdecl *g_0x007f9bf8)(int, CXStr, CXRect_d02, CXRect_d02, int, int, int);

int __cdecl CCachedFont_DrawWrappedText(int p1, CXStr str, CXRect_d02 r1, CXRect_d02 r2, int p5, int p6, int p7)   // 0x00435d02
{
    return t3dDeferCachedTextW(p1, str, r1, r2, p5, p6, p7);   // 0x007f9bf8
}
