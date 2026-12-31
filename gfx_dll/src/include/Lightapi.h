/* Lightapi.h -- lights: a definition holds the intensities of a light, a light shows one of them, and the point lights and
   directional lights put a light into the world. "Lightapi" is a hint from the Mac client's file list (SRC/database/Lightapi.c);
   nothing in this DLL names the file. What the fields mean comes from the exported functions that use them. */
#ifndef LIGHTAPI_H
#define LIGHTAPI_H

#include "T3dcolor.h"
#include "Object.h"
#include "Zoneapi.h"
#include "Hsprite.h"

typedef union LightIntensity {              /* our name (t3dDefineLight 0x10019670) */
    float value;                            /* when there is one frame */
    float* list;                            /* else one for each frame */
} LightIntensity;

typedef struct T3D_LIGHTDEFINITION {        /* the name is the Mac and PPC clients' */
    int type;                               /* 0x00 always 0x1c */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int numFrames;                 /* 0x14 */
    LightIntensity intensity;               /* 0x18 */
    T3D_COLOR* colors;                      /* 0x1C the frames' colors, or 0: white */
    struct T3D_tagLIGHTINSTANCE* defaultInstance;   /* 0x20 */
} T3D_LIGHTDEFINITION;

typedef struct T3D_tagLIGHTINSTANCE {       /* the name is the PPC client's */
    int type;                               /* 0x00 always 0x1d */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 8: suspended */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int currentFrame;              /* 0x14 */
    unsigned int updateInterval;            /* 0x18 how long a frame lasts, in milliseconds. With 0 here and skipFrames set, going on to the
                                               next frame divides by 0: the DLL's own mistake */
    unsigned int nextUpdateTime;            /* 0x1C when the next one is due */
    int skipFrames;                         /* 0x20 not 0: it leaves out frames when it is late */
    T3D_LIGHTDEFINITION* definition;        /* 0x24 */
} T3D_LIGHTINSTANCE;

typedef struct T3D_POINTLIGHT {             /* the name is the Mac and PPC clients'; its first part is also in WorldLight (Zoneapi.h) */
    int type;                               /* 0x00 always 0x1e */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x08000000: bound, 0x10000000: shines on what moves,
                                               0x20000000: shines on what stands still, 0x40000000: its regions do not change,
                                               0x80000000: it does not move */
    T3D_LIGHTINSTANCE* light;               /* 0x10 */
    T3D_XYZ position;                       /* 0x14 */
    float radiusOfInfluence;                /* 0x20 */
    unsigned int numRegions;                /* 0x24 */
    unsigned int maxRegions;                /* 0x28 room in regionNumbers */
    unsigned int* regionNumbers;            /* 0x2C the regions it shines in: in rising order when they were given one by one or by a zone,
                                               but as the BSP tree has them when its radius found them (_t3dUpdateLitRegionCallback
                                               0x10001360) */
    int actorNumber;                        /* 0x30 its actor's place in the world's list, or -1 */
    T3D_ACTORINSTANCE* boundActor;          /* 0x34 bound to: this actor, */
    struct S3D_DMSPRITEINSTANCE* boundDMSprite;  /* 0x38 this DM sprite */
    T3D_DAG* boundDag;                      /* 0x3C and this part of its hierarchical sprite */
} T3D_POINTLIGHT;

typedef struct DirectionalLight {           /* its first part is also in WorldLight; the name is ours */
    int type;                               /* 0x00 always 0x1f */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1, 0x10000000, 0x20000000 and 0x80000000 as in a point light */
    unsigned int shareCount;                /* 0x10 how many use it; unsigned here, because t3dDestroyDirectionalLight 0x1001aae0 compares
                                               it so */
    T3D_LIGHTINSTANCE* light;               /* 0x14 */
    T3D_XYZ normal;                         /* 0x18 where it shines to */
    unsigned int numRegions;                /* 0x24 */
    unsigned int maxRegions;                /* 0x28 room in regionNumbers */
    unsigned int* regionNumbers;            /* 0x2C the regions it shines in, in rising order */
} DirectionalLight;

extern int t3d_unNumBoundPointLights;                    /* 0x10208954 how many point lights are bound; the name is the Mac client's */

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */
int __cdecl _t3dRemoveFromLitRegions(T3D_WORLD* world, void* light);               /* 0x10001280 */
int __cdecl _t3dUpdateLitRegions(T3D_WORLD* world, T3D_POINTLIGHT* light);         /* 0x10001330 */
int __cdecl t3dUpdateBoundPointLight(T3D_WORLD* world, T3D_POINTLIGHT* light);     /* 0x1001a7d0 */

/* what t3dGetLightCurrentIntensity does is also in t3dGetPointLightCurrentIntensity and t3dGetDirectionalLightCurrentIntensity;
   the name is ours */
static __inline float getLightIntensity(T3D_LIGHTINSTANCE* light)
{
    T3D_LIGHTDEFINITION* definition = light->definition;

    if (definition->numFrames == 1) {
        LightIntensity intensity = definition->intensity;

        return intensity.value;
    }
    return definition->intensity.list[light->currentFrame];
}

/* what t3dUnbindPointLight does is also in t3dDestroyPointLight and in the three functions that bind a light; the name is ours */
static __inline void unbindPointLight(T3D_POINTLIGHT* light)
{
    if (light->flags & 0x08000000) {
        t3dUnshareObject(light->boundActor);
        if (light->boundDag) {
            t3dUnshareObject(light->boundDag->hierarchicalSprite);
            light->boundDag = 0;
        }
        if (light->boundDMSprite) {
            t3dUnshareObject(light->boundDMSprite);
            light->boundDMSprite = 0;
        }
        t3d_unNumBoundPointLights--;
        light->flags &= ~0x08000000;
    }
}

#endif
