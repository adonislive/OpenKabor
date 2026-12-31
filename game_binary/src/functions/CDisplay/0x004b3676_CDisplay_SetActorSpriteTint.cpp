#include "EQGfx_Dx8.h"   // t3dGetActorSprite, t3dSetBlitSpriteTint
#include "CDisplay.h"
// 0x004b3676 CDisplay_SetActorSpriteTint
#pragma optimize("y", off)

// 0x004b3676
void CDisplay::SetActorSpriteTint(char* colorValues, int actorId) {
    int* sprite = (int*)t3dGetActorSprite(actorId, 0, 0);   // 0x007f99cc
    if (*sprite == 8) {
        char rgb[3];
        rgb[2] = colorValues[0];
        rgb[1] = colorValues[1];
        rgb[0] = colorValues[2];
        t3dSetBlitSpriteTint(RenderContext, sprite, rgb);   // 0x007f9ad8
    }
}
#pragma optimize("y", on)
