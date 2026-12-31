/* 0x10024920 t3dGetTrackDefinitionDefaultInstance: the track that a definition holds itself; the others are copied from it. */
#include "Track.h"

T3D_TRACKINSTANCE* __cdecl t3dGetTrackDefinitionDefaultInstance(T3D_TRACKDEFINITION* definition)   /* 0x10024920 */
{
    return definition->frames ? definition->frames->defaultInstance : definition->packedFrames->defaultInstance;
}
