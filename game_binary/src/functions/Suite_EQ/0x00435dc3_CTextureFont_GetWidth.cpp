
// 0x00435dc3 CTextureFont_GetWidth
// Mac (__Z21CTextureFont_GetWidth11EFontStylesw) and PPC (CTextureFont_GetWidth__F11EFontStylesw); the file was
// getCachedFontWidth. One of the Suite_EQ module's free functions.
#include "EQGfx_Dx8.h"   // t3dGetCachedFontWidth
int __cdecl CTextureFont_GetWidth(int fontId, int character) {   // 0x00435dc3
    return t3dGetCachedFontWidth(fontId, character);   // 0x007f9c00
}
