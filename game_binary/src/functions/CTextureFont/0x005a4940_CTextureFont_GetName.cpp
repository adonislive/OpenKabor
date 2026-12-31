#include "CXStr.h"
#include "CTextureFont.h"
CXStr __cdecl CTextureFont_GetName(int fontId);   // definer's C++ declaration (was extern "C" void ()) // 0x00435dd4

// 0x005a4940 CTextureFont::GetName (Mac, MMOBUGS; our earlier name: GetFontName): the font DLL's name for FontId (CTextureFont_GetName 0x00435dd4); was the stand-in stub_005a4940::g_0x005a4940(void* result), the out-pointer form)
#pragma optimize("t", on)
CXStr CTextureFont::GetName() const {   // 0x005a4940
    return CTextureFont_GetName(FontId);   // 0x00435dd4
}
#pragma optimize("", on)
