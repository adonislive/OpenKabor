
// 0x00435e49 CTextureFont_GetKerning
// Mac (__Z23CTextureFont_GetKerning11EFontStylesww) and PPC (CTextureFont_GetKerning__F11EFontStylesww); the file was
// CallGetCharacterWidthFunction. One of the Suite_EQ module's free functions.
#include "EQGfx_Dx8.h"   // t3dGetCachedFontKerning
int __cdecl CTextureFont_GetKerning(int fontStyle, int firstChar, int secondChar) {   // 0x00435e49
    return t3dGetCachedFontKerning(fontStyle, firstChar, secondChar);   // 0x007f9c0c
}
