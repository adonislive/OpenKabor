/* 0x1000af50 s3dGetDMRGBTrackDefinitionNumDeformationsPerFrame: how many colors a frame has. t3dGet3DSpriteCollisionVolume has the same
   code; the linker kept one copy. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMRGBTrackDefinitionNumDeformationsPerFrame(DMRGBTrackDefinition* definition)   /* 0x1000af50 */
{
    return definition->numDeformationsPerFrame;
}
