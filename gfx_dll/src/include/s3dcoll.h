/* s3dcoll.h -- collision tests with the world: rays and moving spheres against regions, actors and their sprites. "s3dcoll" is a
   hint from the Mac client's file list (SRC/collsn/s3dcoll.c); nothing in this DLL names the file. */
#ifndef S3DCOLL_H
#define S3DCOLL_H

#include "World.h"
#include "Raycoll.h"
#include "RenderFunctions.h"                /* t3dFloatInvSqrt */

struct T3D_tagACTORINSTANCE;                /* Zoneapi.h's */
struct T3D_DAG;                             /* Hsprite.h's */
struct _T3D_OBJECT;                         /* Object.h's */

typedef struct CollisionContext {           /* our name: the render context (T3ddev.h's T3D_RENDERCONTEXT) as the functions here use it; only
                                               what they use, with T3ddev.h's names */
    char pad_000[0x184];
    unsigned int time;                      /* 0x184 */
    char pad_188[0x224 - 0x188];
    float worldToEye[3][3];                 /* 0x224 from the world's directions to the camera's; column 2 is the one it looks along */
    char pad_248[0x3DC - 0x248];
    unsigned int* userDefinedRenderMethods; /* 0x3DC the render methods of the user's own */
    char pad_3E0[0x5F8 - 0x3E0];
    T3D_XYZ* points;                        /* 0x5F8 the points of the mesh that is being tested */
} CollisionContext;

/* the filters: 0 leaves the actor, or the faces drawn with the render method, out; 2 from an actor's filter asks for a test with its bounding
   sphere only. The names of these types are ours */
typedef int (__cdecl *ActorFilterFunc)(struct T3D_tagACTORINSTANCE* actor, unsigned long* data);
typedef int (__cdecl *RenderMethodFilterFunc)(struct T3D_tagACTORINSTANCE* actor, unsigned long method, unsigned long* data);

/* The names of the next three records are the Mac and PPC clients' (s3dCollideRayWithRegion, s3dCollideMovingSphereWithRegion and
   s3dReorientActorFromCollision take one); those of their fields are ours. */
typedef struct S3D_COLLRAY_INFO {           /* the ray s3dCollideRaySegmentWithWorldEx 0x10005460 tests (a local of it), and s3dCollideRayWithRegion
                                               0x10005a40 in an actor's space (ActorRayInfo); 0x64 */
    T3D_XYZ start;                          /* 0x00 */
    T3D_XYZ end;                            /* 0x0C */
    T3D_XYZ delta;                          /* 0x18 the end less the start */
    T3D_XYZ direction;                      /* 0x24 its direction, of length 1 */
    float invLength;                        /* 0x30 1 / its length: a distance along it times this is how far along it, 0..1 */
    T3D_WORLD* world;                       /* 0x34 */
    CollisionContext* context;              /* 0x38 */
    int testActors;                         /* 0x3C 0: only the regions' own meshes are tested */
    ActorFilterFunc actorFilter;            /* 0x40 or 0: every actor is tested */
    RenderMethodFilterFunc renderMethodFilter;      /* 0x44 or 0: every face is tested */
    unsigned long* filterData;              /* 0x48 what the filters are handed */
    int testAllFaces;                       /* 0x4C 1: faces left out at this detail (flag 0x01) and passable ones (0x10) can be hit too */
    struct T3D_tagACTORINSTANCE* actor;     /* 0x50 the actor being tested */
    float hitFraction;                      /* 0x54 how far along it the nearest hit is so far, 0..1 */
    struct T3D_tagACTORINSTANCE* hitActor;  /* 0x58 that hit's actor, or the region for its own mesh (s3dCollideRayWithRegion 0x10005a40) */
    void* hitSprite;                        /* 0x5C that hit's sprite; the part (T3D_DAG) instead for some parts of a hierarchical sprite
                                               (s3dCollideRayWithHSprite 0x10006130), a sprite definition for some regions' meshes,
                                               and 0 for an actor of which only the sphere was tested */
    int hitFace;                            /* 0x60 that hit's face, plus 1; 0: none, only a sphere was tested */
} S3D_COLLRAY_INFO;

typedef struct S3D_COLLSPHERE_INFO {        /* the moving sphere s3dCollideMovingSphereWithRegion 0x10002480 tests, and in an actor's space
                                               ActorSphereInfo; 0x68 */
    T3D_WORLD* world;                       /* 0x00 */
    CollisionContext* context;              /* 0x04 */
    T3D_XYZ start;                          /* 0x08 */
    T3D_XYZ end;                            /* 0x14 */
    T3D_XYZ delta;                          /* 0x20 its end less its start */
    T3D_XYZ direction;                      /* 0x2C its direction, of length 1 */
    float invLength;                        /* 0x38 as the ray's */
    float radius;                           /* 0x3C */
    float radiusSquared;                    /* 0x40 */
    float invRadius;                        /* 0x44 1 / its radius */
    ActorFilterFunc actorFilter;            /* 0x48 or 0: every actor is tested */
    unsigned long* filterData;              /* 0x4C what the filter is handed */
    float hitFraction;                      /* 0x50 how far along it the nearest hit is so far, 0..1 */
    struct _T3D_OBJECT* hitObject;          /* 0x54 what that hit is on: an actor, or the region itself for its own mesh */
    struct T3D_DAG* hitDag;                 /* 0x58 the part of that actor's hierarchical sprite, else 0 */
    T3D_XYZ hitNormal;                      /* 0x5C that hit's normal, of length 1 */
} S3D_COLLSPHERE_INFO;

typedef struct S3D_COLLISION {              /* what s3dCollideMovingSphereWithWorld 0x10001e50 reports; 0x2C */
    struct _T3D_OBJECT* object;             /* 0x00 what was hit, 0: nothing */
    struct T3D_DAG* dag;                    /* 0x04 its part (the sphere's hitDag) */
    float fraction;                         /* 0x08 how far along the way it was hit, 0..1 (1: nothing hit) */
    float distance;                         /* 0x0C the distance to it */
    T3D_XYZ slideDirection;                 /* 0x10 the way on from there, along what was hit, of length 1; 0 when
                                               nothing was hit, when the sphere doesn't move and when it runs straight at the surface */
    float slideDistance;                    /* 0x1C how far on along it */
    T3D_XYZ normal;                         /* 0x20 the normal of what was hit */
} S3D_COLLISION;

typedef int (__cdecl *CollisionCallbackFunc)(struct _T3D_OBJECT* object, unsigned long* data, float distance);      /* our name */

/* the names are those of the Mac client's variables in its s3dcoll.c, as are ActorSphereInfo, ActorRayInfo and xyzNoCenterOffset in
   s3dcoll_data.c */
extern int unCollisionKey;                  /* 0x100da080 counts the collision searches */
extern int unExcludeKey;                    /* 0x10103788 the collision search under way: what unCollisionKey was when it began; an actor with
                                               this number is left out for the rest of it */

float t3dFloatSqrt(float x);                                                            /* 0x1007c220 */
int __cdecl s3dCollideRaySegmentWithWorldEx(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start, T3D_XYZ* end,
    int stopFlags, int testAllFaces, int testActors, ActorFilterFunc actorFilter, RenderMethodFilterFunc renderMethodFilter,
    unsigned long* data, struct S3D_RAYCOLLISION* collision);                                              /* 0x10005460 */

#endif
