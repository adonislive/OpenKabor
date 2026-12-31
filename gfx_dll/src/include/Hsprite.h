/* Hsprite.h -- hierarchical sprites: a tree of parts (DAGs), each with a sprite and a track of its own, and the skins that
   are drawn over them. "Hsprite" is a hint from the Mac client's file list (SRC/database/Hsprite.c); nothing in this DLL names the
   file. The messages of _t3dDefineHierarchicalSprite 0x10017440 have the words "default instance", "skins" and "sub dag list"; the
   other meanings, and most of the fields' names, come from the exported functions that use a field (t3dDagHasPendingTrack,
   t3dGetDagNumInSubDagList ...). T3D_DAG and T3D_HIERARCHICALSPRITEINSTANCE are the names of the Mac and PPC clients
   (_t3dSetBackPointers, here 0x100182d0, takes both); neither client names the
   definition's struct, so that name is ours. The bits of `flags` that all objects have in common: T3D_OBJECT in Object.h. */
#ifndef HSPRITE_H
#define HSPRITE_H

#include "Object.h"
#include "Track.h"
#include "Volume.h"

typedef struct T3D_HIERARCHICALSPRITEINSTANCE T3D_HIERARCHICALSPRITEINSTANCE;

typedef struct HierarchicalSpriteDefinition {
    int type;                               /* 0x00 always 0x13 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x400000: it has a bounding box */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int numDags;                   /* 0x14 */
    float boundingRadius;                   /* 0x18 */
    T3D_HIERARCHICALSPRITEINSTANCE* defaultInstance;    /* 0x1C a new sprite starts as a copy of it */
    T3D_XYZ boundingBox[2];                 /* 0x20 the smallest corner, the largest (s3dCullMovingSphereWithHSpriteBoundingBox 0x10008350) */
} HierarchicalSpriteDefinition;

typedef struct T3D_DAG {                    /* one part; 0x144 bytes */
    int type;                               /* 0x00 always 0x3b */
    char* tag;                              /* 0x04 */
    T3D_OBJECT* sprite;                     /* 0x08 of any type */
    struct T3D_DAG* parent;                 /* 0x0C the part it hangs on, 0: none */
    T3D_HIERARCHICALSPRITEINSTANCE* hierarchicalSprite; /* 0x10 the whole */
    T3D_TRACKINSTANCE* track;               /* 0x14 the track it plays */
    T3D_TRACKINSTANCE* pendingTrack;        /* 0x18 the track it fades to, 0: none */
    T3D_FRAMETRANSFORM frameTransform;      /* 0x1C the frame it shows */
    int dynamic;                            /* 0x3C not 0: its tracks do not change frameTransform, the caller sets it */
    T3D_QUATERNION rotation;                /* 0x40 its rotation in the sprite */
    float inverseScale;                     /* 0x50 1 / scale */
    float inverseScaleSquared;              /* 0x54 */
    float objectToWorld[3][3];              /* 0x58 its scaled axes: in the sprite after _t3dHierarchicalSpriteProcessDags 0x10016730, in
                                               the world after _t3dHierarchicalSpriteBuildTransforms 0x10043b90 */
    T3D_XYZ position;                       /* 0x7C its place, the same way */
    float worldToObject[3][3];              /* 0x88 with worldToObjectOffset, takes a point in the world into its own space
                                               (s3dFillDAGSpaceDMSpriteRay 0x10003640) */
    T3D_XYZ worldToObjectOffset;            /* 0xAC */
    float axes[3][3];                       /* 0xB8 its axes in the world without the scale: turns a direction in the world into its own axes
                                               (s3dTransformDominantLightsToDAGSpace 0x1004b750) */
    char pad_DC[0xE8 - 0xDC];               /* 0xDC nothing in the DLL uses it; the clients only clear it (_t3dHierarchicalSpriteBuildTransforms) */
    unsigned int numSubDags;                /* 0xE8 how many parts hang on it */
    struct T3D_DAG** subDagList;            /* 0xEC */
    int field_F0;                           /* 0xF0 set to 0 by _t3dHierarchicalSpriteBuildTransforms 0x10043b90; nothing reads it, in the
                                               clients either */
    int field_F4;                           /* 0xF4 the same */
    struct T3D_DAG* next;                   /* 0xF8 the part that comes after it when the whole tree is gone through (0x10043b90) */
    T3D_TRACKTIMING timing;                 /* 0xFC how far track has been played */
    unsigned int fadeStartTime;             /* 0x11C the world's time when the fade to pendingTrack began */
    unsigned int fadeDuration;              /* 0x120 how long it lasts, in milliseconds */
    T3D_TRACKTIMING pendingTiming;          /* 0x124 how far pendingTrack has been played */
} T3D_DAG;

struct T3D_HIERARCHICALSPRITEINSTANCE {
    int type;                               /* 0x00 always 0x14 */
    int number;                             /* 0x04 its place in the world's list; -1: in none */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    Volume* collisionVolume;                /* 0x14 */
    T3D_DAG* parentDag;                     /* 0x18 when it hangs on a part of another sprite: that part's parent
                                               (_t3dSetBackPointers), else 0 */
    struct T3D_tagACTORINSTANCE* actor;     /* 0x1C the actor it was given to (t3dSetActorSprite 0x1000d4a0) */
    unsigned int numDags;                   /* 0x20 */
    T3D_DAG* dags;                          /* 0x24 */
    T3D_XYZ centerOffset;                   /* 0x28 how far its middle is from the place of its actor */
    int userFrameControl;                   /* 0x34 not 0: the user controls the frames; the parts do not move on with the time */
    unsigned int updateTime;                /* 0x38 the world's time when its parts were last put in their places */
    void* palette;                          /* 0x3C nothing in the DLL draws with it */
    unsigned int numSkins;                  /* 0x40 */
    unsigned int maxSkins;                  /* 0x44 room in skins */
    void** skins;                           /* 0x48 DM sprites */
    int* linkUpdatesToDagIndex;             /* 0x4C for each skin: the DAG up to which it wants the updates; the DLL only hands it out */
    unsigned int numRefObjects;             /* 0x50 how many objects are in its reference set (t3dAddObjectToHSpriteRefSet) */
    unsigned int maxRefObjects;             /* 0x54 room in refObjects */
    void** refObjects;                      /* 0x58 */
    HierarchicalSpriteDefinition* definition;   /* 0x5C */
};

struct PCloudDef;                           /* Pcloud.h's */
struct T3D_PARTICLECLOUDINSTANCE;           /* Pcloud.h's */

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */
Volume* __cdecl t3dDuplicateVolume(T3D_WORLD* world, Volume* volume);   /* 0x10024ef0 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, Volume* volume);           /* 0x10025070 */
/* The next three take a sprite of their own type; here they take void*, because a part keeps its sprite as T3D_OBJECT. */
int __cdecl s3dDestroyDMSprite(T3D_WORLD* world, void* sprite);                    /* 0x10014930 */
int __cdecl s3dDestroyStringSprite(T3D_WORLD* world, void* sprite);                /* 0x10021710 */
int __cdecl t3dDestroy3DSprite(T3D_WORLD* world, void* sprite);                    /* 0x1000a5e0 */
int __cdecl t3dDestroyHierarchicalSprite(T3D_WORLD* world, T3D_HIERARCHICALSPRITEINSTANCE* sprite);   /* 0x100188c0 */
void __cdecl _t3dSetBackPointers(T3D_HIERARCHICALSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_DAG* parent);    /* 0x100182d0 */
struct T3D_PARTICLECLOUDINSTANCE* __cdecl t3dCreateParticleCloud(T3D_WORLD* world, struct PCloudDef* definition, T3D_XYZ* place,
    struct T3D_PARTICLECLOUDINSTANCE* child, struct T3D_PARTICLECLOUDINSTANCE* child2);                       /* 0x1005a7b0 */
int __cdecl t3dBindParticleCloudSpawn(struct T3D_PARTICLECLOUDINSTANCE* cloud, T3D_OBJECT* object);           /* 0x1005aa40 */
int __cdecl t3dDestroyParticleCloud(T3D_WORLD* world, struct T3D_PARTICLECLOUDINSTANCE** pcloud);    /* 0x1005ab50 */
void __cdecl _t3dHierarchicalSpriteUpdate(T3D_HIERARCHICALSPRITEINSTANCE* sprite, unsigned int now); /* 0x10016690 */
void __cdecl _t3dHierarchicalSpriteProcessDags(T3D_DAG* dag, T3D_XYZ place, T3D_QUATERNION rotation, float scale,
                                               unsigned int now, int stopped);          /* 0x10016730 */
void __cdecl t3dQuaternionToMatrix(T3D_QUATERNION* q, float m[3][3]);              /* 0x1007d040 */
void __cdecl t3dMultQuaternion(T3D_QUATERNION* a, T3D_QUATERNION* b, T3D_QUATERNION* to);   /* 0x1007d470 */
void __cdecl t3dRotatePointCCWAboutQuaternion(T3D_XYZ* point, T3D_QUATERNION* q, T3D_XYZ* to);   /* 0x1007d6c0 */
void __cdecl t3dSlerpQuaternions(T3D_QUATERNION* from, T3D_QUATERNION* to, float part, T3D_QUATERNION* result);   /* 0x1007d7e0 */
unsigned int __cdecl t3dGetTrackNumFrames(T3D_TRACKINSTANCE* track);                       /* 0x10024620 */
void __cdecl _t3dUpdateTrackFrame(T3D_TRACKINSTANCE* track, T3D_TRACKTIMING* timing, unsigned int now);     /* 0x10024b20 */

#endif
