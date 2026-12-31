/* 0x10011cc0 s3dGetDMRGBTrackDefinitionNumFrames: how many frames it has. t3dGetCompositeSpriteCurrentFrame has the same code; the linker
   kept one copy. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMRGBTrackDefinitionNumFrames(DMRGBTrackDefinition* definition)   /* 0x10011cc0 */
{
    return definition->numFrames;
}
