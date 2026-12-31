/* 0x10021250 s3dCheckFontTextureCharRange: gives 0 when the font has every character of the text, else -49858. A character above 127 always
   counts as missing, and the font's last one as there, though it has no picture. When text is drawn with the font manager it looks at
   nothing and gives 0. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" int s3dCheckFontTextureCharRange(S3D_FONTTEXTURE* font, const char* text)   /* 0x10021250 */
{
    if (!g_pFontManager) {   /* 0x10646550 */
        unsigned char first = (unsigned char)font->firstChar;
        unsigned char last = (unsigned char)font->lastChar;
        int i;

        for (i = 0; text[i]; i++) {
            if (text[i] < first || text[i] > last)
                return -49858;
        }
    }
    return 0;
}
