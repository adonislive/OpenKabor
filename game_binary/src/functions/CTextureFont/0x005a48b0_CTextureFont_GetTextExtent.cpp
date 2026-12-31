// 0x005a48b0 CTextureFont::GetTextExtent (Mac, MMOBUGS): the font DLL's width of a string (CTextureFont_GetTextExtent 0x00435d75)
#include "Interlocked.h"

#include "CXStr.h"
#include "CTextureFont.h"

extern "C" int __cdecl CTextureFont_GetTextExtent(int fontId, CXStr text);   // the definer's declaration (_CTextureFont_GetTextExtent, 0x00435d75, a C name; ours was GetTextExtentWrapper, once a C++ name)

#pragma optimize("t", on)
int CTextureFont::GetTextExtent(CXStr text) const {   // 0x005a48b0
    int (__cdecl* f)(int, CXStr) = CTextureFont_GetTextExtent;   // 0x00435d75: the definer's C name through a pointer, so /GX keeps the call as may-throw
    return f(FontId, text);
}
#pragma optimize("", on)
