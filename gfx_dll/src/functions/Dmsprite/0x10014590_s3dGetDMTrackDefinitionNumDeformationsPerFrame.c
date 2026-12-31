/* 0x10014590 s3dGetDMTrackDefinitionNumDeformationsPerFrame: how many points a frame moves. s3dGetDMSpriteDefinitionNumVertices has the same
   code; the linker kept one copy. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMTrackDefinitionNumDeformationsPerFrame(DMTrackDefinition* definition)   /* 0x10014590 */
{
    if (definition->data)
        return definition->data->numDeformationsPerFrame;
    return definition->data2->numDeformationsPerFrame;
}
