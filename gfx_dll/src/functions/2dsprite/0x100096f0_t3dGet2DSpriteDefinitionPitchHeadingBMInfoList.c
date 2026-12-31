/* 0x100096f0 t3dGet2DSpriteDefinitionPitchHeadingBMInfoList: copies the frames for one pitch and one heading (both from 0) to `list`,
   which must have room for all of them (t3dGet2DSpriteDefinitionNumFrames 0x1000af50). Each is the place of a bitmap in the world's
   bmInfoList. Gives 0, or -49858 when there is no such pitch or heading. */
#include "2dsprite.h"

int __cdecl t3dGet2DSpriteDefinitionPitchHeadingBMInfoList(Sprite2DDefinition* definition, unsigned int pitch,
    unsigned int heading, T3D_OBJECT*** list)   /* 0x100096f0 */
{
    int result = 0;
    SpritePitch* views;

    if (pitch >= definition->numPitchViews)
        result = -49858;
    else {
        views = &definition->pitchViews[pitch];
        if (heading >= views->numHeadingViews)
            result = -49858;
        else
            memcpy(list, views->headingViews[heading].bmInfoList, definition->numFrames * sizeof(T3D_OBJECT**));
    }
    return result;
}
