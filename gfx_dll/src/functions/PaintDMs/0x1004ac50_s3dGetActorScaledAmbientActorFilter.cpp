/* 0x1004ac50 (named as in the Mac and PPC clients, UNKNOWN_0x1004ac50 here before): the actor filter that s3dGetActorScaledAmbient
   0x1004ac80 gives to s3dCollideRaySegmentWithWorld: 1 for an actor that counts, one whose first sprite is a DM sprite (0x48) and that
   has a DM RGB track, else 0. data is not used. */
// COMPILE_FLAGS: /O2
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
}

extern "C" int __cdecl s3dGetActorScaledAmbientActorFilter(T3D_ACTORINSTANCE* actor, unsigned long* data)
{
    S3D_DMSPRITEINSTANCE* sprite = (S3D_DMSPRITEINSTANCE*)actor->sprites[0];

    if (sprite != NULL && sprite->type == 0x48 && actor->dmrgbTrack != NULL)
        return 1;
    return 0;
}
