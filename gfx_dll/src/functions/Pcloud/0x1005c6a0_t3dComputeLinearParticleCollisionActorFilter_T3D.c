// COMPILE_FLAGS: /O2
/* 0x1005c6a0 t3dComputeLinearParticleCollisionActorFilter_T3D: says whether a particle can hit an actor; t3dComputeLinearParticleCollision_T3D
   0x1005c6f0 hands it to s3dCollideRaySegmentWithWorld. Gives 1 when the actor's first sprite is a DM sprite (type 0x48) whose faces
   have their planes worked out, else 0. data is not used. */
#include "Zoneapi.h"
#include "Dmsprite.h"

int __cdecl t3dComputeLinearParticleCollisionActorFilter_T3D(T3D_ACTORINSTANCE* actor, unsigned long* data)
{
    S3D_DMSPRITEINSTANCE* sprite = (S3D_DMSPRITEINSTANCE*)actor->sprites[0];
    S3D_DMSPRITEDEFINITION* definition;

    if (sprite == NULL || sprite->type != 0x48)
        return 0;
    definition = sprite->definition;
    if (definition->data != NULL && definition->data->planes == NULL)
        return 0;
    if (definition->data2 != NULL && definition->data2->planes == NULL)
        return 0;
    return 1;
}
