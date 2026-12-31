/* 0x10009670 t3dGet2DSpriteDefinitionPitchLastAngle: the angle that one pitch (from 0) of a 2D sprite definition ends at (128: seen
   straight from above, -128 from below); 0 when there is no such pitch. */
#include "2dsprite.h"

float __cdecl t3dGet2DSpriteDefinitionPitchLastAngle(Sprite2DDefinition* definition, unsigned int pitch)   /* 0x10009670 */
{
    if (pitch >= definition->numPitchViews)
        return 0.0f;
    return definition->pitchViews[pitch].lastAngle;
}
