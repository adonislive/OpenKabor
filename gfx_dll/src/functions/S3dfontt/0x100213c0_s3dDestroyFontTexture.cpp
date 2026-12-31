/* 0x100213c0 s3dDestroyFontTexture: frees a font texture, its bitmap too, and takes it out of the world's list and dictionary. Gives 0, also
   for NULL, or -49858 as long as a string sprite uses it. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" {
int __cdecl t3dUnshareBMInfo(T3D_tagBMINFO** info);                                /* 0x10010a80 */
int __cdecl t3dUndefineBMInfo(T3D_WORLD* world, T3D_tagBMINFO** handle);           /* 0x10010680 */
}

extern "C" int s3dDestroyFontTexture(T3D_WORLD* world, S3D_FONTTEXTURE* font)   /* 0x100213c0 */
{
    int result = 0;

    if (font) {
        if (font->shareCount) {
            result = -49858;
            goto done;
        }
        if (font->charWidths)
            t3dFreeMemory(font->charWidths);
        if (font->upperLeft)
            t3dFreeMemory(font->upperLeft);
        if (font->lowerRight)
            t3dFreeMemory(font->lowerRight);
        if (font->bitmap) {
            t3dUnshareBMInfo(font->bitmap);
            t3dUndefineBMInfo(world, font->bitmap);
        }
        if (font->flags & 1)
            t3dRemoveEntryFromDictionary(world, font->tag);
        result = _t3dRemoveItemFromList(world, font);
        if (font->tag)
            t3dFreeMemory(font->tag);
        t3dFreeMemory(font);
    }
done:
    return result;
}
