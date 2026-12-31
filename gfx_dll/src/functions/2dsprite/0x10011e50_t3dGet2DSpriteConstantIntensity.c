/* 0x10011e50 t3dGet2DSpriteConstantIntensity: the constant intensity of a 2D sprite: how bright it is, from 0 to 1, when its render
   method lights it evenly. t3dGetCompositeSpriteDefinitionBoundingRadius has the same code; the linker kept one copy. */
#include "2dsprite.h"

float __cdecl t3dGet2DSpriteConstantIntensity(Sprite2D* sprite)   /* 0x10011e50 */
{
    return sprite->renderInfo.constantIntensity;
}
