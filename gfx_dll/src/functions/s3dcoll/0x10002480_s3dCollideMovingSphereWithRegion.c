// COMPILE_FLAGS: /O2
/* 0x10002480 s3dCollideMovingSphereWithRegion: tests the moving sphere with what is in one region: the actors listed there (when testActors
   is 1), then the region's own mesh. An actor is passed over when this walk through the world has been to it already (its
   lastCollisionSearch is unCollisionKey) or the search has ruled it out (unExcludeKey), which happens here when the actor filter answers
   0, the sphere's line misses it, or its sprite's box isn't touched. The filter's 2 asks for a test with the actor's bounding sphere only.
   Otherwise its collision volume decides: a sphere, a sphere off its origin, a polyhedron, or (0x2e) the volume of the sprite it shows,
   which can also be that sprite's mesh, face by face (0x52), or its hierarchical sprite (0x54). Faces are tested in the actor's own space
   (ActorSphereInfo), and the hit's normal is turned back into the world's. Gives 1 if something was hit nearer than the nearest hit so
   far, else 0. For an actor whose own volume is a sphere off its origin (0x2b), the actor's place is not added to the sphere's center: the
   DLL's own mistake; for such a sphere of the sprite it shows it is. We found nothing in the DLL or in eqgame that gives an actor a volume
   of that kind, so it should not show in the game. */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Object.h"
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Polyhdrn.h"
#include "Sprite.h"

extern S3D_COLLSPHERE_INFO ActorSphereInfo;    /* 0x10103720: the sphere moved into the space of the actor being tested */
extern T3D_XYZ xyzNoCenterOffset;              /* 0x101037f8: 0, 0, 0: nothing sets it */

T3D_OBJECT* __cdecl t3dGetActorSprite(T3D_ACTORINSTANCE* actor, unsigned int action, unsigned int level);     /* 0x1000d260 */
int __cdecl t3dGetSpriteCenterOffset(T3D_OBJECT* sprite, T3D_XYZ* offset);             /* 0x10021fb0 */
int __cdecl t3dGetSpriteCollisionVolume(T3D_OBJECT* sprite, Volume** volume);         /* 0x10021ef0 */
int __cdecl _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);   /* 0x10047820 */
int __cdecl t3dHierarchicalSpriteUpdateAllTransformations(void* sprite, T3D_WORLD* world, T3D_ACTORINSTANCE* actor);   /* 0x10044790 */
void __cdecl s3dFillActorSpaceSphere(T3D_ACTORINSTANCE* actor, T3D_XYZ* center, S3D_COLLSPHERE_INFO* sphere,
    S3D_COLLSPHERE_INFO* result);                                                                   /* 0x10003090 */
void __cdecl transformPointToWorldSpace(T3D_ACTORINSTANCE* actor, T3D_XYZ* point, T3D_XYZ* result);   /* 0x100052d0 */
int __cdecl s3dCollideMovingSphereWithSphere(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* center, float radius);     /* 0x100037a0 */
int __cdecl s3dCullMovingSphereWithSphere(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* center, float radius);        /* 0x10003930 */
int __cdecl s3dCullMovingSphereWithDMSpriteBoundingBox(S3D_COLLSPHERE_INFO* sphere, S3D_DMSPRITEINSTANCE* sprite);      /* 0x10008140 */
int __cdecl s3dCullMovingSphereWithHSpriteBoundingBox(S3D_COLLSPHERE_INFO* sphere, T3D_HIERARCHICALSPRITEINSTANCE* sprite);        /* 0x10008350 */
int __cdecl s3dCollideMovingSphereWithEdgePolygon(S3D_COLLSPHERE_INFO* sphere, T3D_EDGEPOLYGON* polygon);         /* 0x10003a20 */
int __cdecl s3dCollideMovingSphereWithDMFace(S3D_COLLSPHERE_INFO* sphere, S3D_DMSPRITEDEFINITION* definition, unsigned long number); /* 0x10004450 */
int __cdecl s3dCollideMovingSphereWithDMFace2(S3D_COLLSPHERE_INFO* sphere, S3D_DMSPRITEDEFINITION* definition, unsigned long number); /* 0x10004760 */
int __cdecl s3dCollideMovingSphereWithHSprite(S3D_COLLSPHERE_INFO* sphere, T3D_ACTORINSTANCE* actor,
    T3D_HIERARCHICALSPRITEINSTANCE* sprite);   /* 0x10002ea0 */

int __cdecl s3dCollideMovingSphereWithRegion(S3D_COLLSPHERE_INFO* sphere, T3D_REGION* region, int testActors)   /* 0x10002480 */
{
    int result = 0;
    T3D_WORLD* world = sphere->world;
    T3D_REGIONDYNAMICINFO* contents;
    unsigned int* id;
    unsigned int* end;
    T3D_ACTORINSTANCE* actor;
    Volume* volume;                     /* the actor's sprite, until t3dGetSpriteCollisionVolume fills it */
    T3D_XYZ point;
    T3D_XYZ savedStart;
    T3D_XYZ savedEnd;
    T3D_XYZ center;
    T3D_OBJECT* object;
    S3D_DMSPRITEDEFINITION* definition;
    T3D_EDGEPOLYGON* polygon;
    T3D_EDGEPOLYGON* last;
    T3D_POLYHEDRONINSTANCE* polyhedron;
    unsigned int i;
    int hit, found;
    float radius, x, y, z;
    RegionRenderInfo* renderInfo;

    if (testActors == 1) {
        contents = region->dynamicInfo;
        id = contents->actorNumbers;
        end = id + contents->numActors;
        while (id < end) {
            actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[*id];
            if (actor->lastCollisionSearch == unExcludeKey || actor->lastCollisionSearch == unCollisionKey)
                goto next;
            actor->lastCollisionSearch = unCollisionKey;
            if (sphere->actorFilter) {
                hit = sphere->actorFilter(actor, sphere->filterData);
                if (!hit) {
                    actor->lastCollisionSearch = unExcludeKey;
                    id++;
                    continue;
                }
                if (hit == 2) {
                    radius = actor->boundingRadius * actor->scaleFactor;
                    hit = s3dCollideMovingSphereWithSphere(sphere, &actor->location.position, radius);
                    if (hit) {
                        if (hit == 1) {
                            sphere->hitObject = (T3D_OBJECT*)actor;
                            sphere->hitDag = 0;
                            result = 1;
                        } else
                            actor->lastCollisionSearch = unExcludeKey;
                    }
                    id++;
                    continue;
                }
            }
            switch (actor->collisionVolume->type) {
            case 0x2a:   /* a sphere */
                radius = ((Sphere*)actor->collisionVolume)->radius * actor->scaleFactor;
                hit = s3dCollideMovingSphereWithSphere(sphere, &actor->location.position, radius);
                if (hit) {
                    if (hit == 1) {
                        sphere->hitObject = (T3D_OBJECT*)actor;
                        sphere->hitDag = 0;
                        result = 1;
                    } else
                        actor->lastCollisionSearch = unExcludeKey;
                }
                break;
            case 0x2b: {   /* a sphere off its origin */
                T3D_XYZSPHERE* ball = (T3D_XYZSPHERE*)actor->collisionVolume;

                radius = ball->radius * actor->scaleFactor;
                point.x = ball->center.x * actor->scaleFactor;
                point.y = ball->center.y * actor->scaleFactor;
                point.z = ball->center.z * actor->scaleFactor;
                hit = s3dCollideMovingSphereWithSphere(sphere, &point, radius);
                if (hit) {
                    if (hit == 1) {
                        sphere->hitObject = (T3D_OBJECT*)actor;
                        sphere->hitDag = 0;
                        result = 1;
                    } else
                        actor->lastCollisionSearch = unExcludeKey;
                }
                break;
            }
            case 2:   /* a polyhedron */
                polyhedron = (T3D_POLYHEDRONINSTANCE*)actor->collisionVolume;
                radius = polyhedron->definition->boundingRadius * actor->scaleFactor;
                hit = s3dCullMovingSphereWithSphere(sphere, &actor->location.position, radius);
                if (hit == 1) {
                    _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
                    s3dFillActorSpaceSphere(actor, &xyzNoCenterOffset, sphere, &ActorSphereInfo);
                    found = 0;
                    polygon = polyhedron->definition->edgePolygons;
                    last = polygon + polyhedron->definition->numEdgePolygons;
                    for (; polygon < last; polygon++) {
                        if (s3dCollideMovingSphereWithEdgePolygon(&ActorSphereInfo, polygon))
                            found = 1;
                    }
                    if (found) {
                        sphere->hitObject = (T3D_OBJECT*)actor;
                        sphere->hitDag = 0;
                        sphere->hitFraction = ActorSphereInfo.hitFraction;
                        x = ActorSphereInfo.hitNormal.x;
                        y = ActorSphereInfo.hitNormal.y;
                        z = ActorSphereInfo.hitNormal.z;
                        sphere->hitNormal.x = ActorSphereInfo.hitNormal.x * actor->axes[0][0]
                            + ActorSphereInfo.hitNormal.y * actor->axes[1][0] + ActorSphereInfo.hitNormal.z * actor->axes[2][0];
                        sphere->hitNormal.y = x * actor->axes[0][1] + y * actor->axes[1][1] + z * actor->axes[2][1];
                        sphere->hitNormal.z = x * actor->axes[0][2] + y * actor->axes[1][2] + z * actor->axes[2][2];
                        result = 1;
                    }
                } else if (hit == 2)
                    actor->lastCollisionSearch = unExcludeKey;
                break;
            case 0x2e:   /* the volume of the sprite it shows */
                volume = (Volume*)t3dGetActorSprite(actor, actor->currentAction, 0);
                t3dGetSpriteCenterOffset((T3D_OBJECT*)volume, &center);
                t3dGetSpriteCollisionVolume((T3D_OBJECT*)volume, &volume);
                polyhedron = (T3D_POLYHEDRONINSTANCE*)volume;
                if (!polyhedron)
                    break;
                switch (polyhedron->type) {
                case 0x2a:   /* a sphere */
                    transformPointToWorldSpace(actor, &center, &point);
                    radius = ((Sphere*)polyhedron)->radius * actor->scaleFactor;
                    hit = s3dCollideMovingSphereWithSphere(sphere, &point, radius);
                    if (hit) {
                        if (hit == 1) {
                            sphere->hitObject = (T3D_OBJECT*)actor;
                            sphere->hitDag = 0;
                            result = 1;
                        } else
                            actor->lastCollisionSearch = unExcludeKey;
                    }
                    break;
                case 0x2b:   /* a sphere off its origin */
                    transformPointToWorldSpace(actor, &center, &point);
                    radius = ((T3D_XYZSPHERE*)polyhedron)->radius * actor->scaleFactor;
                    point.x += ((T3D_XYZSPHERE*)polyhedron)->center.x * actor->scaleFactor;
                    point.y += ((T3D_XYZSPHERE*)polyhedron)->center.y * actor->scaleFactor;
                    point.z += ((T3D_XYZSPHERE*)polyhedron)->center.z * actor->scaleFactor;
                    hit = s3dCollideMovingSphereWithSphere(sphere, &point, radius);
                    if (hit) {
                        if (hit == 1) {
                            sphere->hitObject = (T3D_OBJECT*)actor;
                            sphere->hitDag = 0;
                            result = 1;
                        } else
                            actor->lastCollisionSearch = unExcludeKey;
                    }
                    break;
                case 2:   /* a polyhedron */
                    transformPointToWorldSpace(actor, &center, &point);
                    radius = polyhedron->definition->boundingRadius * actor->scaleFactor;
                    hit = s3dCullMovingSphereWithSphere(sphere, &point, radius);
                    if (hit == 1) {
                        _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
                        s3dFillActorSpaceSphere(actor, &center, sphere, &ActorSphereInfo);
                        if (actor->flags & 0x10000000) {   /* it goes by its sprite's bounding box */
                            object = actor->sprites[0];
                            if (object) {
                                if (object->type == 0x48) {
                                    if (s3dCullMovingSphereWithDMSpriteBoundingBox(&ActorSphereInfo, (S3D_DMSPRITEINSTANCE*)object)) {
                                        actor->lastCollisionSearch = unExcludeKey;
                                        break;
                                    }
                                } else if (object->type == 0x14 && (object->flags & 0x400000)) {    /* it has a box */
                                    if (s3dCullMovingSphereWithHSpriteBoundingBox(&ActorSphereInfo, (T3D_HIERARCHICALSPRITEINSTANCE*)object)) {
                                        actor->lastCollisionSearch = unExcludeKey;
                                        break;
                                    }
                                }
                            }
                        }
                        found = 0;
                        polygon = polyhedron->definition->edgePolygons;
                        last = polygon + polyhedron->definition->numEdgePolygons;
                        for (; polygon < last; polygon++) {
                            if (s3dCollideMovingSphereWithEdgePolygon(&ActorSphereInfo, polygon))
                                found = 1;
                        }
                        if (found) {
                            sphere->hitObject = (T3D_OBJECT*)actor;
                            sphere->hitDag = 0;
                            sphere->hitFraction = ActorSphereInfo.hitFraction;
                            x = ActorSphereInfo.hitNormal.x;
                            y = ActorSphereInfo.hitNormal.y;
                            z = ActorSphereInfo.hitNormal.z;
                            sphere->hitNormal.x = ActorSphereInfo.hitNormal.x * actor->axes[0][0]
                                + ActorSphereInfo.hitNormal.y * actor->axes[1][0] + ActorSphereInfo.hitNormal.z * actor->axes[2][0];
                            sphere->hitNormal.y = x * actor->axes[0][1] + y * actor->axes[1][1] + z * actor->axes[2][1];
                            sphere->hitNormal.z = x * actor->axes[0][2] + y * actor->axes[1][2] + z * actor->axes[2][2];
                            result = 1;
                        }
                    } else if (hit == 2)
                        actor->lastCollisionSearch = unExcludeKey;
                    break;
                case 0x52:   /* that sprite's mesh */
                    volume = (Volume*)t3dGetActorSprite(actor, actor->currentAction, 0);
                    object = (T3D_OBJECT*)volume;
                    if (object->type != 0x48)
                        break;
                    definition = ((S3D_DMSPRITEINSTANCE*)object)->definition;
                    transformPointToWorldSpace(actor, &center, &point);
                    radius = (definition->data ? definition->data->boundingRadius : definition->data2->boundingRadius)
                        * actor->scaleFactor;
                    hit = s3dCullMovingSphereWithSphere(sphere, &point, radius);
                    if (hit == 1) {
                        _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
                        s3dFillActorSpaceSphere(actor, &center, sphere, &ActorSphereInfo);
                        if (s3dCullMovingSphereWithDMSpriteBoundingBox(&ActorSphereInfo, (S3D_DMSPRITEINSTANCE*)object)) {
                            actor->lastCollisionSearch = unExcludeKey;
                            break;
                        }
                        found = 0;
                        if (definition->data) {
                            for (i = 0; i < definition->data->numFaces; i++) {
                                if (s3dCollideMovingSphereWithDMFace(&ActorSphereInfo, definition, i))
                                    found = 1;
                            }
                        } else if (definition->data2->numFaces) {
                            for (i = 0; i < definition->data2->numFaces; i++) {
                                if (s3dCollideMovingSphereWithDMFace2(&ActorSphereInfo, definition, i))
                                    found = 1;
                            }
                        }
                        if (found) {
                            sphere->hitObject = (T3D_OBJECT*)actor;
                            sphere->hitDag = 0;
                            sphere->hitFraction = ActorSphereInfo.hitFraction;
                            x = ActorSphereInfo.hitNormal.x;
                            y = ActorSphereInfo.hitNormal.y;
                            z = ActorSphereInfo.hitNormal.z;
                            sphere->hitNormal.x = ActorSphereInfo.hitNormal.x * actor->axes[0][0]
                                + ActorSphereInfo.hitNormal.y * actor->axes[1][0] + ActorSphereInfo.hitNormal.z * actor->axes[2][0];
                            sphere->hitNormal.y = x * actor->axes[0][1] + y * actor->axes[1][1] + z * actor->axes[2][1];
                            sphere->hitNormal.z = x * actor->axes[0][2] + y * actor->axes[1][2] + z * actor->axes[2][2];
                            result = 1;
                        }
                    } else if (hit == 2)
                        actor->lastCollisionSearch = unExcludeKey;
                    break;
                case 0x54:   /* that sprite's parts */
                    volume = (Volume*)t3dGetActorSprite(actor, actor->currentAction, 0);
                    object = (T3D_OBJECT*)volume;
                    if (object->type != 0x14)
                        break;
                    radius = actor->boundingRadius * actor->scaleFactor;
                    hit = s3dCullMovingSphereWithSphere(sphere, &actor->location.position, radius);
                    if (hit == 1) {
                        t3dHierarchicalSpriteUpdateAllTransformations(object, sphere->world, actor);
                        if (s3dCollideMovingSphereWithHSprite(sphere, actor, (T3D_HIERARCHICALSPRITEINSTANCE*)object)) {
                            result = 1;
                            sphere->hitObject = (T3D_OBJECT*)actor;
                        }
                    } else if (hit == 2)
                        actor->lastCollisionSearch = unExcludeKey;
                    break;
                }
                break;
            }
        next:
            id++;
        }
    }
    renderInfo = region->renderInfo;
    if (renderInfo->sprite) {
        object = (T3D_OBJECT*)renderInfo->sprite;
        if (object->type == 0x48) {
            definition = ((S3D_DMSPRITEINSTANCE*)object)->definition;
            if (definition->data) {
                for (i = 0; i < definition->data->numFaces; i++) {
                    if (s3dCollideMovingSphereWithDMFace(sphere, definition, i)) {
                        sphere->hitObject = (T3D_OBJECT*)region;
                        sphere->hitDag = 0;
                        result = 1;
                    }
                }
            } else if (definition->data2->numFaces) {
                savedStart = sphere->start;
                savedEnd = sphere->end;
                sphere->start.x -= definition->data2->centerOffset.x;
                sphere->start.y -= definition->data2->centerOffset.y;
                sphere->start.z -= definition->data2->centerOffset.z;
                sphere->end.x -= definition->data2->centerOffset.x;
                sphere->end.y -= definition->data2->centerOffset.y;
                sphere->end.z -= definition->data2->centerOffset.z;
                for (i = 0; i < definition->data2->numFaces; i++) {
                    if (s3dCollideMovingSphereWithDMFace2(sphere, definition, i)) {
                        sphere->hitObject = (T3D_OBJECT*)region;
                        sphere->hitDag = 0;
                        result = 1;
                    }
                }
                sphere->start = savedStart;
                sphere->end = savedEnd;
            }
        } else {
            definition = (S3D_DMSPRITEDEFINITION*)object;
            if (definition->data2->numFaces) {
                savedStart = sphere->start;
                savedEnd = sphere->end;
                sphere->start.x -= definition->data2->centerOffset.x;
                sphere->start.y -= definition->data2->centerOffset.y;
                sphere->start.z -= definition->data2->centerOffset.z;
                sphere->end.x -= definition->data2->centerOffset.x;
                sphere->end.y -= definition->data2->centerOffset.y;
                sphere->end.z -= definition->data2->centerOffset.z;
                for (i = 0; i < definition->data2->numFaces; i++) {
                    if (s3dCollideMovingSphereWithDMFace2(sphere, definition, i)) {
                        sphere->hitObject = (T3D_OBJECT*)region;
                        sphere->hitDag = 0;
                        result = 1;
                    }
                }
                sphere->start = savedStart;
                sphere->end = savedEnd;
            }
        }
    }
    return result;
}
