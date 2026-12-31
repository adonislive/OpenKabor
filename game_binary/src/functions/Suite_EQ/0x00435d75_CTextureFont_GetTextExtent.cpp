
// 0x00435d75 CTextureFont_GetTextExtent
// Mac (__Z26CTextureFont_GetTextExtent11EFontStyles5CXStr) and PPC (CTextureFont_GetTextExtent__F11EFontStyles5CXStr),
// as its siblings CTextureFont_GetWidth 0x00435dc3, _GetName 0x00435dd4, _GetHeight 0x00435e3d and _GetKerning 0x00435e49
// are named; ours: GetTextExtentWrapper. A C name. It returns t3dGetCachedTextExtentW's extent (the pointer at 0x007f9bfc).
// Caller: CTextureFont::GetTextExtent 0x005a48b0. One of the Suite_EQ module's free functions.
// Apply f131 discovery: inline two-load copy ctor + ~CXStr() declaration
#include "Interlocked.h"

#include "CXStr.h"
#include "EQGfx_Dx8.h"   // t3dGetCachedTextExtentW

extern "C" int (__cdecl *g_0x007f9bfc)(int fontId, CXStr str);

extern "C" int __cdecl CTextureFont_GetTextExtent(int fontId, CXStr textString)   // 0x00435d75
{
    return t3dGetCachedTextExtentW(fontId, textString);   // 0x007f9bfc
}
