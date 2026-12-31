/* 0x10001000 t3dUpdateTouchedRegions: works out again which regions an actor touches; `region` is the one it was in. An actor with flag
   0x10000000 whose DM sprite or hierarchical sprite has a bounding box (flag 0x400000 of the definition) goes by that box, any other by
   its bounding sphere. Gives 1, -49858 or -1, as s3dUpdateTouchedRegionsForBoundingBox 0x10008b60 and
   _t3dUpdateTouchedRegionsForSphere 0x100087d0 do. */
#include "Actor.h"
#include "Dmsprite.h"
#include "Sphrupdt.h"

T3D_OBJECT* __cdecl t3dGetActorSprite(T3D_ACTORINSTANCE* actor, unsigned int action, unsigned int level);     /* 0x1000d260 */

int __cdecl t3dUpdateTouchedRegions(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, unsigned int region)   /* 0x10001000 */
{
    T3D_OBJECT* sprite;
    S3D_DMSPRITEDEFINITION* definition;
    float radius;

    if (actor->flags & 0x10000000) {
        sprite = t3dGetActorSprite(actor, 0, 0);
        if (sprite->type == 0x48 && (((S3D_DMSPRITEINSTANCE*)sprite)->definition->flags & 0x400000)) {
            definition = ((S3D_DMSPRITEINSTANCE*)sprite)->definition;
            if (definition->data)
                return s3dUpdateTouchedRegionsForBoundingBox(world, actor, &((S3D_DMSPRITEINSTANCE*)sprite)->centerOffset,
                    &definition->data->boundingBoxMin, region);
            else
                return s3dUpdateTouchedRegionsForBoundingBox(world, actor, &((S3D_DMSPRITEINSTANCE*)sprite)->centerOffset,
                    &definition->data2->boundingBoxMin, region);
        }
        if (sprite->type == 0x14 && (((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->definition->flags & 0x400000))
            return s3dUpdateTouchedRegionsForBoundingBox(world, actor, &((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->centerOffset,
                ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->definition->boundingBox, region);
    }
    radius = actor->boundingRadius * actor->scaleFactor;
    return _t3dUpdateTouchedRegionsForSphere(world, actor, radius, region);
}
