/* 0x10011cc0 t3dGet2DSpriteDefinitionNumPitchViews: how many pitches a 2D sprite definition has pictures for.
   t3dGetCompositeSpriteCurrentFrame has the same code; the linker kept one copy. */
#include "2dsprite.h"

unsigned int __cdecl t3dGet2DSpriteDefinitionNumPitchViews(Sprite2DDefinition* definition)   /* 0x10011cc0 */
{
    return definition->numPitchViews;
}
