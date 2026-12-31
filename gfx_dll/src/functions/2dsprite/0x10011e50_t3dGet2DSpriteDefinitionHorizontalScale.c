/* 0x10011e50 t3dGet2DSpriteDefinitionHorizontalScale: half the width of the picture of a 2D sprite definition, for an actor of scale 1.
   t3dGetCompositeSpriteDefinitionBoundingRadius has the same code; the linker kept one copy. */
#include "2dsprite.h"

float __cdecl t3dGet2DSpriteDefinitionHorizontalScale(Sprite2DDefinition* definition)   /* 0x10011e50 */
{
    return definition->horizontalScale;
}
