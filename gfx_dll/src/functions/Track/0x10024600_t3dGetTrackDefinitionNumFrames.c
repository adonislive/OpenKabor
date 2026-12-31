/* 0x10024600 t3dGetTrackDefinitionNumFrames: how many frames a definition has; 0 without a definition. */
#include "Track.h"

unsigned int __cdecl t3dGetTrackDefinitionNumFrames(T3D_TRACKDEFINITION* definition)   /* 0x10024600 */
{
    if (definition) {
        if (definition->frames)
            return definition->frames->numFrames;
        if (definition->packedFrames)
            return definition->packedFrames->numFrames;
    }
    return 0;
}
