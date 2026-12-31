/* 0x10009a40 t3dSet2DSpriteConstantIntensity: sets the constant intensity of a 2D sprite: how bright it is, from 0 to 1, when its render
   method lights it evenly. Gives 0. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpriteConstantIntensity(Sprite2D* sprite, float intensity)   /* 0x10009a40 */
{
    sprite->renderInfo.constantIntensity = intensity;
    return 0;
}
