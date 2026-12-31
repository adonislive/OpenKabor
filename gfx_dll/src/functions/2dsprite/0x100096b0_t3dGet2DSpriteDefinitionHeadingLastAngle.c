/* 0x100096b0 t3dGet2DSpriteDefinitionHeadingLastAngle: the angle (512 to the circle) that one heading (from 0) of one pitch (from 0)
   ends at; 0 when there is no such pitch or heading. */
#include "2dsprite.h"

float __cdecl t3dGet2DSpriteDefinitionHeadingLastAngle(Sprite2DDefinition* definition, unsigned int pitch,
    unsigned int heading)   /* 0x100096b0 */
{
    if (pitch >= definition->numPitchViews)
        return 0.0f;
    if (heading >= definition->pitchViews[pitch].numHeadingViews)
        return 0.0f;
    return definition->pitchViews[pitch].headingViews[heading].lastAngle;
}
