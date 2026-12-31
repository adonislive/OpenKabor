/* 0x1000af50 t3dGetTrackDefinition: a track's definition. t3dGet3DSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Track.h"

T3D_TRACKDEFINITION* __cdecl t3dGetTrackDefinition(T3D_TRACKINSTANCE* track)   /* 0x1000af50 */
{
    return track->definition;
}
