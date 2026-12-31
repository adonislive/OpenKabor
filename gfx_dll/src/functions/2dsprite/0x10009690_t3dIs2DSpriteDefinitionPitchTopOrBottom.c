/* 0x10009690 t3dIs2DSpriteDefinitionPitchTopOrBottom: 1 when one pitch (from 0) of a 2D sprite definition is a view from the top or the
   bottom, where the picture lies flat; else 0, also when there is no such pitch. */
#include "2dsprite.h"

int __cdecl t3dIs2DSpriteDefinitionPitchTopOrBottom(Sprite2DDefinition* definition, unsigned int pitch)   /* 0x10009690 */
{
    int result = 0;

    if (pitch < definition->numPitchViews)
        result = definition->pitchViews[pitch].topOrBottom;
    return result;
}
