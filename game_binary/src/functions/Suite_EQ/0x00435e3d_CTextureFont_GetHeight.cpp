
// 0x00435e3d CTextureFont_GetHeight
// Mac (__Z22CTextureFont_GetHeight11EFontStyles) and PPC (CTextureFont_GetHeight__F11EFontStyles); the file was
// CallGetFontHeight. One of the Suite_EQ module's free functions.
#include "EQGfx_Dx8.h"   // t3dGetCachedFontHeight
int __cdecl CTextureFont_GetHeight(int fontId) {   // 0x00435e3d
    return t3dGetCachedFontHeight(fontId); // 0x007f9c08
}
