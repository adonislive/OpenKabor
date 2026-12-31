/* 0x1000afa0 t3dGet2DSpriteDefinitionDepthScale: half the length of the picture of a 2D sprite definition when it is seen from the top
   or the bottom, for an actor of scale 1. t3dGet3DSpriteDefinitionBoundingRadius has the same code; the linker kept one copy. */
#include "2dsprite.h"

float __cdecl t3dGet2DSpriteDefinitionDepthScale(Sprite2DDefinition* definition)   /* 0x1000afa0 */
{
    return definition->depthScale;
}
