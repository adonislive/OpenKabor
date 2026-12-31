/* 0x1000d230 t3dGet2DSpriteAmbientScaler: the ambient scaler of a 2D sprite: how much of the ambient light it takes (1: all of it), when
   its render method uses that light. t3dGetActorRoll has the same code; the linker kept one copy. */
#include "2dsprite.h"

float __cdecl t3dGet2DSpriteAmbientScaler(Sprite2D* sprite)   /* 0x1000d230 */
{
    return sprite->renderInfo.ambientScaler;
}
