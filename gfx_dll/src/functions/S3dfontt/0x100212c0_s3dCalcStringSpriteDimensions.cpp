/* 0x100212c0 s3dCalcStringSpriteDimensions (named as in the Mac and PPC clients, calculateStringDimensions here before): sets the width and
   the height of a string sprite's text, in pixels: from the font manager (its font style 5) when there is one, else from the widths in the
   sprite's font texture. Always 0. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" {
int t3dGetCachedTextExtentW(EFontStyles style, CXStr text);                             /* 0x10070af0 */
int t3dGetCachedFontHeight(EFontStyles style);                                          /* 0x10070be0 */
}

int s3dCalcStringSpriteDimensions(S3D_STRINGSPRITE* sprite)   /* 0x100212c0 */
{
    if (g_pFontManager) {   /* 0x10646550 */
        CXStr text(sprite->text);

        text.SetEncoding(StringEncodingUnicode);
        sprite->width = t3dGetCachedTextExtentW((EFontStyles)5, text);
        sprite->height = t3dGetCachedFontHeight((EFontStyles)5);
    } else {
        S3D_FONTTEXTURE* font = sprite->font;
        unsigned int first = font->firstChar;
        const char* p;

        sprite->height = font->height;
        sprite->width = 0;
        for (p = sprite->text; *p; p++)
            sprite->width += font->charWidths[*p - first];
    }
    return 0;
}
