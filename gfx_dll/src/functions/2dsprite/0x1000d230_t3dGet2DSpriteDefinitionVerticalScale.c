/* 0x1000d230 t3dGet2DSpriteDefinitionVerticalScale: half the height of the picture of a 2D sprite definition, for an actor of scale 1.
   t3dGetActorRoll has the same code; the linker kept one copy. */
#include "2dsprite.h"

float __cdecl t3dGet2DSpriteDefinitionVerticalScale(Sprite2DDefinition* definition)   /* 0x1000d230 */
{
    return definition->verticalScale;
}
