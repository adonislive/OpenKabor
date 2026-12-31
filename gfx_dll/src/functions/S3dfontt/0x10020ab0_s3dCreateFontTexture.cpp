/* 0x10020ab0 s3dCreateFontTexture: makes a font texture: the characters first to last of the Windows font `name`, `height` pixels high, in
   one texture. tag: its name in the world's dictionary, or NULL. Gives the font texture, or 0 when the picture can't be made
   (s3dCreateFontTextureBMInfo says when). The character `last` gets a place but no picture (s3dCreateFontTextureBMInfo 0x10020c40).
   upperLeft gets twice the memory it needs: the DLL's own mistake, which does no harm. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" S3D_FONTTEXTURE* s3dCreateFontTexture(T3D_WORLD* world, const char* tag, const char* name, int height,
                                                 unsigned int first, unsigned int last)   /* 0x10020ab0 */
{
    S3D_FONTTEXTURE* font;
    unsigned int count;

    font = (S3D_FONTTEXTURE*)t3dAllocateMemory(sizeof(S3D_FONTTEXTURE));
    if (!font)
        return 0;
    font->type = 0x50;
    font->number = 0;
    font->tag = 0;
    font->flags = 0;
    font->shareCount = 0;
    font->firstChar = first;
    font->lastChar = last;
    font->height = height;
    font->upperLeft = 0;
    font->lowerRight = 0;
    font->bitmap = 0;
    if (tag) {
        font->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!font->tag)
            goto failed;
        strcpy(font->tag, tag);
    }
    count = last - first + 1;
    font->upperLeft = (T3D_UV*)t3dAllocateMemory(count * 16);       /* twice what it needs: a T3D_UV has 8 bytes */
    if (!font->upperLeft)
        goto failed;
    font->lowerRight = (T3D_UV*)t3dAllocateMemory(count * sizeof(T3D_UV));
    if (!font->lowerRight)
        goto failed;
    font->charWidths = (int*)t3dAllocateMemory(count * sizeof(int));
    if (!font->charWidths)
        goto failed;
    if (s3dCreateFontTextureBMInfo(world, font, name, height))
        goto failed;
    if (_t3dAddItemToList(world, font))
        goto failed;
    if (tag && t3dAddEntryToDictionary(world, font) < 0) {
        _t3dRemoveItemFromList(world, font);
        goto failed;
    }
    t3dShareObject(*font->bitmap);
    return font;

failed:
    if (font->tag)
        t3dFreeMemory(font->tag);
    if (font->charWidths)
        t3dFreeMemory(font->charWidths);
    if (font->upperLeft)
        t3dFreeMemory(font->upperLeft);
    if (font->lowerRight)
        t3dFreeMemory(font->lowerRight);
    t3dFreeMemory(font);
    return 0;
}
