/* Pcloud.h -- the particle clouds of the world, 0x1005a4a0..0x1005c84f. "Pcloud" is a hint from the Mac client's file list
   (SRC/render/pcloud.c); nothing in this DLL names the file.
   A cloud is an object of the world (type 0x4d) around the part all clouds have (Pcloudbase.h). */
#ifndef PCLOUD_H
#define PCLOUD_H

#include "Pcloudbase.h"
#include "BSprite.h"
#include "Ssprite.h"
#include "Zoneapi.h"
#include "Raycoll.h"

typedef struct PCloudDag {                  /* our name: a part of a hierarchical sprite (type 0x3b; Hsprite.h's T3D_DAG) as
                                               t3dBindParticleCloudSpawn 0x1005aa40 uses it; only what is used here */
    char pad_00[0x10];
    struct T3D_HIERARCHICALSPRITEINSTANCE* hierarchicalSprite;     /* 0x10 the whole */
} PCloudDag;

typedef struct PCloudDef {              /* a particle cloud definition; our name */
    int type;                           /* 0x00 always 0x4c */
    int number;                         /* 0x04 its place in the world's list */
    char* tag;                          /* 0x08 */
    unsigned int flags;                 /* 0x0C 1: in the dictionary; 0x10: as in Object.h */
    int shareCount;                     /* 0x10 1 for a new one, and one more for each that uses it */
    PCloudDefBase base;                 /* 0x14 */
    BlitSpriteDefinition* blitSpriteDefinition;     /* 0x90 the blit sprite its particles are drawn with */
} PCloudDef;

typedef struct T3D_PARTICLECLOUDINSTANCE {      /* 0x120 bytes; the name is the Mac and PPC clients' (CDisplay::DeleteParticleCloudInstance) */
    int type;                           /* 0x00 always 0x4d */
    int number;                         /* 0x04 its place in the world's list */
    char* tag;                          /* 0x08 */
    unsigned int flags;                 /* 0x0C 1: in the dictionary; 0x40: not drawn (t3dRenderPartialScene) */
    int shareCount;                     /* 0x10 how many use it: 0 for a new one */
    T3D_PARTICLECLOUDINSTANCE_BASE base;                /* 0x14 */
    PCloudWorld worldInfo;              /* 0x108 base.worldInfo points here */
    BlitSprite* blitSprite;             /* 0x110 its particles' */
    struct T3D_PARTICLECLOUDINSTANCE* childInstance;    /* 0x114 the cloud base.childCloud belongs to */
    struct T3D_PARTICLECLOUDINSTANCE* childInstance2;   /* 0x118 the cloud base.childCloud2 belongs to */
    PCloudDef* definition;              /* 0x11C */
} T3D_PARTICLECLOUDINSTANCE;

extern float g_fPCloudDensityMultiplier;    /* 0x100f6a00: scales the number of particles of new clouds, 1.0 at the start;
                                               name as in the Mac symbols */

int __cdecl t3dSetPCloudBaseSpawnNormal(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_XYZ* normal);                /* 0x1005ccb0 */
int __cdecl t3dBindParticleCloudSpawn(T3D_PARTICLECLOUDINSTANCE* cloud, T3D_OBJECT* object);                    /* 0x1005aa40 */
int __cdecl t3dBindParticleCloudGravity(T3D_PARTICLECLOUDINSTANCE* cloud, T3D_OBJECT* object);                  /* 0x1005aac0 */
BlitSprite* __cdecl t3dCreateBlitSprite(T3D_WORLD* world, BlitSpriteDefinition* definition);                    /* 0x100110e0 */
int __cdecl t3dDestroyBlitSprite(T3D_WORLD* world, BlitSprite* sprite);                                         /* 0x100111c0 */
int __cdecl t3dComputeLinearParticleCollisionActorFilter_T3D(T3D_ACTORINSTANCE* actor, unsigned long* data);    /* 0x1005c6a0 */
/* 0x1005c6e0 */
int __cdecl t3dComputeLinearParticleCollisionRenderMethodFilter_T3D(T3D_ACTORINSTANCE* actor, unsigned long method, unsigned long* data);
/* 0x10005420 */
int __cdecl s3dCollideRaySegmentWithWorld(T3D_WORLD* world, struct _T3D_tagRENDERCONTEXT* context, T3D_XYZ* start, T3D_XYZ* end,
    int stopFlags, int testAllFaces, int (__cdecl *actorFilter)(T3D_ACTORINSTANCE* actor, unsigned long* data),
    int (__cdecl *renderMethodFilter)(T3D_ACTORINSTANCE* actor, unsigned long method, unsigned long* data), unsigned long* data,
    S3D_RAYCOLLISION* collision);
int __cdecl t3dAddObjectToActorRefSet(T3D_ACTORINSTANCE* actor, void* object);                                  /* 0x1000ce00 */
int __cdecl t3dRemoveObjectFromActorRefSet(T3D_ACTORINSTANCE* actor, void* object);                             /* 0x1000ceb0 */
int __cdecl t3dAddObjectToHSpriteRefSet(struct T3D_HIERARCHICALSPRITEINSTANCE* sprite, void* object);           /* 0x10019580 */
int __cdecl t3dRemoveObjectFromHSpriteRefSet(struct T3D_HIERARCHICALSPRITEINSTANCE* sprite, void* object);      /* 0x10019610 */

#endif
