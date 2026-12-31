/* 0x10009650 t3dGet2DSpriteDefinitionPitchNumHeadingViews: how many headings one pitch (from 0) of a 2D sprite definition has pictures
   for; 0 when there is no such pitch. */
#include "2dsprite.h"

unsigned int __cdecl t3dGet2DSpriteDefinitionPitchNumHeadingViews(Sprite2DDefinition* definition, unsigned int pitch)   /* 0x10009650 */
{
    if (pitch >= definition->numPitchViews)
        return 0;
    return definition->pitchViews[pitch].numHeadingViews;
}
