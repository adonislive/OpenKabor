/* 0x10015040 s3dGetDMTrackDefinitionNumFrames: how many frames it has. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMTrackDefinitionNumFrames(DMTrackDefinition* definition)   /* 0x10015040 */
{
    if (definition->data)
        return definition->data->numFrames;
    return definition->data2->numFrames;
}
