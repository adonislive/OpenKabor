/* 0x10021470 s3dCreateStringSprite: makes a string sprite, a line of text in the world, in white and in the size s3d_gfFontToWorldSpaceScale
   (0.05: 20 pixels of the font are 1 in the world). tag: its name in the world's dictionary, or NULL; renderMethod: see S3dfontt.h.
   Gives the sprite, or 0 without a text or, when there is no font manager, for a text with characters the font does not have. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" float __cdecl t3dFloatSqrt(float x);                                         /* 0x1007c220 */
extern "C" float s3d_gfFontToWorldSpaceScale;                                           /* 0x100db1a8: the scale of a new string sprite, 0.05 */

static inline int checkCharRange(S3D_FONTTEXTURE* font, const char* text)   /* as s3dCheckFontTextureCharRange 0x10021250 */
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

extern "C" S3D_STRINGSPRITE* s3dCreateStringSprite(T3D_WORLD* world, const char* tag, S3D_FONTTEXTURE* font, const char* text,
                                                   int renderMethod)   /* 0x10021470 */
{
    S3D_STRINGSPRITE* sprite;

    if (!text)
        return 0;
    if (checkCharRange(font, text))
        return 0;
    sprite = (S3D_STRINGSPRITE*)t3dAllocateMemory(sizeof(S3D_STRINGSPRITE));
    if (!sprite)
        return 0;
    sprite->type = 0x51;
    sprite->number = 0;
    sprite->tag = 0;
    sprite->flags = 0;
    sprite->shareCount = 0;
    sprite->font = 0;
    sprite->scale = s3d_gfFontToWorldSpaceScale;   /* 0x100db1a8 */
    sprite->renderMethod = renderMethod;
    sprite->text = 0;
    sprite->length = 0;
    sprite->tint.r = 0xff;
    sprite->tint.b = 0xff;
    sprite->tint.g = 0xff;
    sprite->text = (char*)t3dAllocateMemory(strlen(text) + 1);
    if (!sprite->text)
        goto failed;
    strcpy(sprite->text, text);
    sprite->length = strlen(text);
    sprite->font = font;
    if (s3dCalcStringSpriteDimensions(sprite))
        goto failed;
    sprite->radius = t3dFloatSqrt((float)(unsigned int)(sprite->width * sprite->width + sprite->height * sprite->height)) * sprite->scale * 0.5f;
    if (tag) {
        sprite->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!sprite->tag)
            goto failed;
        strcpy(sprite->tag, tag);
    }
    if (_t3dAddItemToList(world, sprite))
        goto failed;
    if (tag && t3dAddEntryToDictionary(world, sprite) < 0) {
        _t3dRemoveItemFromList(world, sprite);
        goto failed;
    }
    t3dShareObject(sprite->font);
    return sprite;

failed:
    if (sprite->text)
        t3dFreeMemory(sprite->text);
    if (sprite->tag)
        t3dFreeMemory(sprite->tag);
    t3dFreeMemory(sprite);
    return 0;
}
