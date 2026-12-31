/* 0x10009a50 t3dSet2DSpriteAmbientScaler: sets the ambient scaler of a 2D sprite: how much of the ambient light it takes (1: all of it),
   when its render method uses that light. Gives 0. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpriteAmbientScaler(Sprite2D* sprite, float scaler)   /* 0x10009a50 */
{
    sprite->renderInfo.ambientScaler = scaler;
    return 0;
}
