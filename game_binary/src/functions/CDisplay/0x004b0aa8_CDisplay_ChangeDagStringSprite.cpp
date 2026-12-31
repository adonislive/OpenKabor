#include <string.h>  // strcmp (the real C runtime header)
extern const float g_0x005e85a0;   // 0x005e85a0 .rdata 70.0f (const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
#include "EQGfx_Dx8.h"   // t3dSetDagSprite, s3dCreateStringSprite, s3dSetStringSpriteMaxScaleFactor, s3dSetStringSpriteYonClip, s3dSetStringSpriteTint, s3dDestroyStringSprite

// 0x004b0aa8 CDisplay_ChangeDagStringSprite
#include "CDisplay.h"
extern "C" int g_0x005e85a4;

// 0x004b0aa8
int CDisplay::ChangeDagStringSprite(int dagNode, int spriteId, char* spriteText) {
    int color;
    int newSprite = 0;
    if (spriteId == newSprite)
        return 0;
    int curSprite = _imp__t3dGetDagSprite(dagNode);   // 0x007f99fc
    if (spriteText && *spriteText) {
        if (curSprite && *(int*)curSprite == 0x51) {
            if (strcmp(spriteText, *(char**)(curSprite + 0x18)) == 0)  // 0x005c6940
                return curSprite;
        }
        newSprite = s3dCreateStringSprite(World, 0, spriteId, spriteText, (int)0x80000019);   // 0x007f9808
        if (!newSprite)
            return 0;
        s3dSetStringSpriteMaxScaleFactor(newSprite, 1, *(float*)&g_0x005e85a4);   // 0x007f987c
        s3dSetStringSpriteYonClip(newSprite, 1, g_0x005e85a0);   // 0x007f9884
        ((char*)&color)[2] |= (char)0xFF;
        ((char*)&color)[1] |= (char)0xFF;
        ((char*)&color)[0] |= (char)0xFF;
        s3dSetStringSpriteTint(newSprite, (char*)&color);   // 0x007f9880
    }
    t3dSetDagSprite(dagNode, newSprite);   // 0x007f9b14
    if (curSprite && *(int*)curSprite == 0x51)
        s3dDestroyStringSprite(World, curSprite);   // 0x007f9814
    return newSprite;
}
