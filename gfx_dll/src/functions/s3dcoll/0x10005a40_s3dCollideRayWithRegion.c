// COMPILE_FLAGS: /O2
/* 0x10005a40 s3dCollideRayWithRegion: a ray against what is in one region. With the ray's testActors set, each actor that touches the
   region (its contents' list, by number into the world's actors) and has not been tested in this search (lastCollisionSearch, the search
   stamps unExcludeKey / unCollisionKey) is tested by its first sprite: a DM sprite (0x48) by its faces or mesh in its own space (the ray
   moved there into ActorRayInfo), a hierarchical sprite (0x14) part by part, a 2D sprite (0xa) or a blit sprite (8) as a sphere. The ray's
   filter (actorFilter) can turn an actor away (0) or ask for the sphere test only (2). Then the region's own mesh (its render info's
   sprite). A nearer hit than the ray's nearest so far becomes that hit (hitFraction, the actor or region in hitActor, the sprite in
   hitSprite, the face in hitFace) and 1 comes back, else 0. Called by s3dCollideRaySegmentWithWorldEx 0x10005460 for each region the ray
   passes through.
   The DLL's own mistake: for a DM sprite whose center is 0, 0, 0, on an actor without flag 0x10000000, the actor's matrices are not brought
   up to date first (transformPointToWorldSpace 0x100052d0 does it for another center only). If the actor has turned since they were
   last worked out, the ray meets it as it stood before; if they never were, they are all 0 and it isn't hit. Written like its twin
   s3dCollideMovingSphereWithRegion 0x10002480. What the match depends on: some ways to the next actor have their
   own `id++; continue;`, the others `goto next;`; the region's end restores the ray in both arms and returns in one place; and hitActor is
   stored before hitSprite there. It also must not be the first function of its file (the two notFirst lines), or the region's two arms
   aren't merged into one. */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Hsprite.h"

__inline void notFirst(void) { }
extern void notFirst(void);

extern S3D_COLLRAY_INFO ActorRayInfo;           /* 0x10103790: the ray moved into the space of the actor being tested */

int __cdecl t3dGetSpriteCenterOffset(void* sprite, T3D_XYZ* offset);                    /* 0x10021fb0 */
int __cdecl _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);   /* 0x10047820 */
int __cdecl t3dHierarchicalSpriteUpdateAllTransformations(void* sprite, T3D_WORLD* world, T3D_ACTORINSTANCE* actor);   /* 0x10044790 */
void __cdecl s3dFillActorSpaceRay(T3D_ACTORINSTANCE* actor, T3D_XYZ* center, S3D_COLLRAY_INFO* ray, S3D_COLLRAY_INFO* result);   /* 0x100034f0 */
void __cdecl transformPointToWorldSpace(T3D_ACTORINSTANCE* actor, T3D_XYZ* point, T3D_XYZ* result);   /* 0x100052d0 */
int __cdecl s3dCollideRayWithSphere(S3D_COLLRAY_INFO* ray, T3D_XYZ* center, float radius);   /* 0x10007d40 */
int __cdecl s3dCullRayWithSphere(S3D_COLLRAY_INFO* ray, T3D_XYZ* center, float radius);      /* 0x10007e20 */
int __cdecl s3dCullRayWithDMSpriteBoundingBox(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);            /* 0x10007ee0 */
int __cdecl s3dCullRayWithHSpriteBoundingBox(S3D_COLLRAY_INFO* ray, T3D_HIERARCHICALSPRITEINSTANCE* sprite);          /* 0x10008090 */
int __cdecl s3dCollideRayWithDMSprite(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);               /* 0x10006350 */
int __cdecl s3dCollideRayWithDynamicDMSprite(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);      /* 0x10006550 */
int __cdecl s3dCollideRayWithDynamicDMSprite2(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);      /* 0x10006fa0 */
int __cdecl s3dCollideRayWithDynamicDMSpriteWithTrack2(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite);  /* 0x10007430 */
int __cdecl s3dCollideRayWithDMSprite2(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEDEFINITION* definition,
    struct S3D_MATERIALPALETTE* palette);   /* 0x10006d40 */
int __cdecl s3dCollideRayWithHSprite(S3D_COLLRAY_INFO* ray, T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* sprite);   /* 0x10006130 */

int __cdecl s3dCollideRayWithRegion(S3D_COLLRAY_INFO* ray, T3D_REGION* region)   /* 0x10005a40 */
{
    int result = 0;
    T3D_WORLD* world = ray->world;
    unsigned int* last;
    T3D_XYZ savedStart;
    T3D_XYZ savedEnd;
    T3D_XYZ center;
    T3D_XYZ worldCenter;
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;
    unsigned int* id;
    T3D_ACTORINSTANCE* actor;
    int hit;
    float radius;
    S3D_DMSPRITEINSTANCE* sprite;
    S3D_DMSPRITEINSTANCE* object;

    if (ray->testActors) {
        id = contents->actorNumbers;
        last = id + contents->numActors;
        while (id < last) {
            actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[*id];
            if (actor->lastCollisionSearch == unExcludeKey || actor->lastCollisionSearch == unCollisionKey)
                goto next;
            actor->lastCollisionSearch = unCollisionKey;
            if (ray->actorFilter) {
                hit = ray->actorFilter(actor, ray->filterData);
                if (!hit) {
                    actor->lastCollisionSearch = unExcludeKey;
                    id++;
                    continue;
                }
                if (hit == 2) {
                    radius = actor->boundingRadius * actor->scaleFactor;
                    hit = s3dCollideRayWithSphere(ray, &actor->location.position, radius);
                    if (hit == 1) {
                        ray->hitActor = actor;
                        ray->hitSprite = 0;
                        result = 1;
                    } else if (hit == 2)
                        actor->lastCollisionSearch = unExcludeKey;
                    id++;
                    continue;
                }
            }
            sprite = (S3D_DMSPRITEINSTANCE*)actor->sprites[0];
            if (!sprite)
                goto next;
            if (sprite->type == 0x48) {
                S3D_DMSPRITEDEFINITION* definition = sprite->definition;

                t3dGetSpriteCenterOffset(sprite, &center);
                if (actor->flags & 0x10000000) {   /* it goes by its sprite's bounding box */
                    _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
                    s3dFillActorSpaceRay(actor, &center, ray, &ActorRayInfo);
                    if (!s3dCullRayWithDMSpriteBoundingBox(&ActorRayInfo, sprite)) {
                        if (sprite->definition->data) {
                            if (sprite->definition->data->planes && !sprite->dmTrack) {
                                if (s3dCollideRayWithDMSprite(&ActorRayInfo, sprite)) {
                                    ray->hitFraction = ActorRayInfo.hitFraction;
                                    ray->hitActor = actor;
                                    ray->hitSprite = sprite;
                                    ray->hitFace = ActorRayInfo.hitFace;
                                    result = 1;
                                }
                            } else if (s3dCollideRayWithDynamicDMSprite(&ActorRayInfo, sprite)) {
                                ray->hitFraction = ActorRayInfo.hitFraction;
                                ray->hitActor = actor;
                                ray->hitSprite = sprite;
                                ray->hitFace = ActorRayInfo.hitFace;
                                result = 1;
                            }
                        } else if (sprite->definition->data2) {
                            if (sprite->definition->data2->planes && !sprite->dmTrack) {
                                if (s3dCollideRayWithDMSprite2(&ActorRayInfo, sprite->definition, sprite->materialPalette)) {
                                    ray->hitFraction = ActorRayInfo.hitFraction;
                                    ray->hitActor = actor;
                                    ray->hitSprite = sprite;
                                    ray->hitFace = ActorRayInfo.hitFace;
                                    result = 1;
                                }
                            } else if (!sprite->dmTrack) {
                                if (s3dCollideRayWithDynamicDMSprite2(&ActorRayInfo, sprite)) {
                                    ray->hitFraction = ActorRayInfo.hitFraction;
                                    ray->hitActor = actor;
                                    ray->hitSprite = sprite;
                                    ray->hitFace = ActorRayInfo.hitFace;
                                    result = 1;
                                }
                            } else if (s3dCollideRayWithDynamicDMSpriteWithTrack2(&ActorRayInfo, sprite)) {
                                ray->hitFraction = ActorRayInfo.hitFraction;
                                ray->hitActor = actor;
                                ray->hitSprite = sprite;
                                ray->hitFace = ActorRayInfo.hitFace;
                                result = 1;
                            }
                        }
                    } else
                        actor->lastCollisionSearch = unExcludeKey;
                } else {
                    transformPointToWorldSpace(actor, &center, &worldCenter);
                    radius = (definition->data ? definition->data->boundingRadius : definition->data2->boundingRadius) * actor->scaleFactor;
                    hit = s3dCullRayWithSphere(ray, &worldCenter, radius);
                    if (hit == 1) {
                        s3dFillActorSpaceRay(actor, &center, ray, &ActorRayInfo);
                        if (sprite->definition->data) {
                            if (sprite->definition->data->planes && !sprite->dmTrack) {
                                if (s3dCollideRayWithDMSprite(&ActorRayInfo, sprite)) {
                                    ray->hitFraction = ActorRayInfo.hitFraction;
                                    ray->hitActor = actor;
                                    ray->hitSprite = sprite;
                                    ray->hitFace = ActorRayInfo.hitFace;
                                    result = 1;
                                }
                            } else if (s3dCollideRayWithDynamicDMSprite(&ActorRayInfo, sprite)) {
                                ray->hitFraction = ActorRayInfo.hitFraction;
                                ray->hitActor = actor;
                                ray->hitSprite = sprite;
                                ray->hitFace = ActorRayInfo.hitFace;
                                result = 1;
                            }
                        } else if (sprite->definition->data2) {
                            if (sprite->definition->data2->planes && !sprite->dmTrack) {
                                if (s3dCollideRayWithDMSprite2(&ActorRayInfo, sprite->definition, sprite->materialPalette)) {
                                    ray->hitFraction = ActorRayInfo.hitFraction;
                                    ray->hitActor = actor;
                                    ray->hitSprite = sprite;
                                    ray->hitFace = ActorRayInfo.hitFace;
                                    result = 1;
                                }
                            } else if (!sprite->dmTrack) {
                                if (s3dCollideRayWithDynamicDMSprite2(&ActorRayInfo, sprite)) {
                                    ray->hitFraction = ActorRayInfo.hitFraction;
                                    ray->hitActor = actor;
                                    ray->hitSprite = sprite;
                                    ray->hitFace = ActorRayInfo.hitFace;
                                    result = 1;
                                }
                            } else if (s3dCollideRayWithDynamicDMSpriteWithTrack2(&ActorRayInfo, sprite)) {
                                ray->hitFraction = ActorRayInfo.hitFraction;
                                ray->hitActor = actor;
                                ray->hitSprite = sprite;
                                ray->hitFace = ActorRayInfo.hitFace;
                                result = 1;
                            }
                        }
                        goto next;
                    } else if (hit == 2) {
                        actor->lastCollisionSearch = unExcludeKey;
                        id++;
                        continue;
                    }
                }
            } else if (sprite->type == 0x14) {
                T3D_HIERARCHICALSPRITEINSTANCE* parts;

                radius = actor->boundingRadius * actor->scaleFactor;
                hit = s3dCullRayWithSphere(ray, &actor->location.position, radius);
                if (hit == 1) {
                    parts = (T3D_HIERARCHICALSPRITEINSTANCE*)actor->sprites[0];
                    if (actor->flags & 0x10000000) {   /* it goes by its sprite's bounding box */
                        t3dGetSpriteCenterOffset(parts, &center);
                        _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
                        s3dFillActorSpaceRay(actor, &center, ray, &ActorRayInfo);
                        if (s3dCullRayWithHSpriteBoundingBox(&ActorRayInfo, parts)) {
                            actor->lastCollisionSearch = unExcludeKey;
                            goto next;
                        }
                    }
                    t3dHierarchicalSpriteUpdateAllTransformations(parts, ray->world, actor);
                    if (s3dCollideRayWithHSprite(ray, actor, parts)) {
                        result = 1;
                        ray->hitActor = actor;
                    }
                } else if (hit == 2)
                    actor->lastCollisionSearch = unExcludeKey;
            } else if (sprite->type == 0xa || sprite->type == 8) {
                radius = actor->boundingRadius * actor->scaleFactor;
                hit = s3dCollideRayWithSphere(ray, &actor->location.position, radius);
                if (hit == 1) {
                    ray->hitActor = actor;
                    ray->hitSprite = 0;
                    result = 1;
                } else if (hit == 2)
                    actor->lastCollisionSearch = unExcludeKey;
                id++;
                continue;
            }
next:
            id++;
        }
    }

    object = (S3D_DMSPRITEINSTANCE*)region->renderInfo->sprite;
    if (object) {
        if (object->type == 0x48) {
            S3D_DMSPRITEDEFINITION* definition = object->definition;

            if (definition->data) {
                if (s3dCollideRayWithDMSprite(ray, object)) {
                    ray->hitActor = (T3D_ACTORINSTANCE*)region;
                    ray->hitSprite = object;
                    result = 1;
                }
            } else {
                savedStart = ray->start;
                savedEnd = ray->end;
                ray->start.x -= definition->data2->centerOffset.x;
                ray->start.y -= definition->data2->centerOffset.y;
                ray->start.z -= definition->data2->centerOffset.z;
                ray->end.x -= definition->data2->centerOffset.x;
                ray->end.y -= definition->data2->centerOffset.y;
                ray->end.z -= definition->data2->centerOffset.z;
                if (s3dCollideRayWithDMSprite2(ray, object->definition, object->materialPalette)) {
                    ray->hitActor = (T3D_ACTORINSTANCE*)region;
                    ray->hitSprite = object;
                    result = 1;
                }
                ray->start = savedStart;
                ray->end = savedEnd;
            }
        } else {
            S3D_DMSPRITEDEFINITION* definition = (S3D_DMSPRITEDEFINITION*)object;

            savedStart = ray->start;
            savedEnd = ray->end;
            ray->start.x -= definition->data2->centerOffset.x;
            ray->start.y -= definition->data2->centerOffset.y;
            ray->start.z -= definition->data2->centerOffset.z;
            ray->end.x -= definition->data2->centerOffset.x;
            ray->end.y -= definition->data2->centerOffset.y;
            ray->end.z -= definition->data2->centerOffset.z;
            if (s3dCollideRayWithDMSprite2(ray, definition, definition->data2->materialPalette)) {
                ray->hitActor = (T3D_ACTORINSTANCE*)region;
                ray->hitSprite = object;
                result = 1;
            }
            ray->start = savedStart;
            ray->end = savedEnd;
        }
    }
    return result;
}
