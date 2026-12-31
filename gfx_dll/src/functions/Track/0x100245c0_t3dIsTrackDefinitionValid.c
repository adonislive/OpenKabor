/* 0x100245c0 t3dIsTrackDefinitionValid: 1 when this is a track definition with a default instance, else 0. */
#include "Track.h"

int __cdecl t3dIsTrackDefinitionValid(T3D_TRACKDEFINITION* definition)   /* 0x100245c0 */
{
    if (!definition)
        return 0;
    if (definition->type != 0x15)
        return 0;
    if (definition->frames) {
        if (!definition->frames->defaultInstance)
            return 0;
        if (definition->frames->defaultInstance->type != 0x16)
            return 0;
    } else {
        if (!definition->packedFrames->defaultInstance)
            return 0;
        if (definition->packedFrames->defaultInstance->type != 0x16)
            return 0;
    }
    return 1;
}
