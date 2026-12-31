/* Actor.h -- actors: things placed in the world (a place, a size, a sprite for each action and level of detail, a light, a
   callback), their definitions, and the list of active AIs, by which the callbacks of actors and of the world are called at intervals.
   "Actor" is a hint from the Mac client's file list (SRC/database/Actor.c); nothing in this DLL names the file. The meanings come
   from the exported functions that use a field. */
#ifndef ACTOR_H
#define ACTOR_H

#include <stdlib.h>
#include "Hsprite.h"
#include "Lightapi.h"
#include "Sphrlist.h"
#include "Volume.h"

/* The actor and its definition, T3D_ACTORINSTANCE and T3D_ACTORDEFINITION, are in Zoneapi.h. */

int __cdecl _t3dGrowAIList(T3D_WORLD* world);                                                       /* 0x1000b6f0 */
int __cdecl _t3dAppendItemToActiveAIList(T3D_WORLD* world, T3D_OBJECT* object);                     /* 0x1000b060 */
int __cdecl _t3dPrependItemToActiveAIList(T3D_WORLD* world, T3D_OBJECT* object);                    /* 0x1000b160 */
int __cdecl _t3dInsertItemAfterInActiveAIList(T3D_WORLD* world, T3D_OBJECT* other, T3D_OBJECT* object);  /* 0x1000b250 */
int __cdecl _t3dInsertItemBeforeInActiveAIList(T3D_WORLD* world, T3D_OBJECT* other, T3D_OBJECT* object);  /* 0x1000b3c0 */
int __cdecl _t3dRemoveActiveAI(T3D_WORLD* world, T3D_OBJECT* object);                               /* 0x1000b520 */
void __cdecl t3dDPVSUpdateActor(T3D_ACTORINSTANCE* actor);                                          /* 0x1007fe40 */
int __cdecl t3dUpdateTouchedRegions(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, unsigned int region);  /* 0x10001000 */
unsigned int __cdecl t3dGetRegionNumberFromWorldAndXYZ(T3D_WORLD* world, T3D_XYZ* location);        /* 0x1001f320 */
Volume* __cdecl t3dDuplicateVolume(T3D_WORLD* world, Volume* volume);                               /* 0x10024ef0 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, Volume* volume);                                     /* 0x10025070 */
Sphylinder* __cdecl t3dCreateSphylinder(float height, float radius);                                /* 0x10024d70 */
T3D_POINTLIGHT* __cdecl t3dCreatePointLightEx(T3D_WORLD* world, T3D_LIGHTINSTANCE* light, T3D_XYZ* position,
    float radius, int addToRegions);                                                                /* 0x10019e00 */
int __cdecl t3dDestroyPointLight(T3D_WORLD* world, void* light);                                    /* 0x10019ff0 */
int __cdecl t3dSetPointLightXYZ(T3D_WORLD* world, T3D_POINTLIGHT* light, T3D_XYZ* position);        /* 0x1001a150 */
int __cdecl t3dSetPointLightRadiusOfInfluence(T3D_WORLD* world, T3D_POINTLIGHT* light, float radius);  /* 0x1001a1a0 */
float t3dFloatSqrt(float x);                                                                        /* 0x1007c220 */
void __cdecl t3dFreeMemory(void* memory);                                                           /* 0x100813a0 */
int __cdecl t3dUnshareObject(void* object);                                                         /* 0x1001db20: one user less */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);                        /* 0x10012860 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                                   /* 0x1001bc40 */
int __cdecl t3dRemoveObjectFromTouchedRegions(T3D_WORLD* world, T3D_ACTORINSTANCE* actor);          /* 0x100010c0 */
int __cdecl t3dParticleSystemDestroyBoundEmitters(T3D_ACTORINSTANCE* actor);                        /* 0x1005a370 */
void __cdecl t3dDPVSRemoveActor(T3D_ACTORINSTANCE* actor);                                          /* 0x10080210 */
/* Each function that destroys a sprite or a track takes one of its own type; here they take void*, because an actor keeps its sprites and
   its track as T3D_OBJECT. */
int __cdecl t3dDestroySimpleSprite(T3D_WORLD* world, void* sprite);                                 /* 0x10022be0 */
int __cdecl t3dDestroyBlitSprite(T3D_WORLD* world, void* sprite);                                   /* 0x100111c0 */
int __cdecl t3dDestroy2DSprite(T3D_WORLD* world, void* sprite);                                     /* 0x100098b0 */
int __cdecl t3dDestroy3DSprite(T3D_WORLD* world, void* sprite);                                     /* 0x1000a5e0 */
int __cdecl t3dDestroyCompositeSprite(T3D_WORLD* world, void* sprite);                              /* 0x10011990 */
int __cdecl t3dDestroyParticleCloud(T3D_WORLD* world, struct T3D_PARTICLECLOUDINSTANCE** pcloud);  /* 0x1005ab50 */
int __cdecl s3dDestroyDMSprite(T3D_WORLD* world, void* sprite);                                     /* 0x10014930 */
int __cdecl s3dDestroyDMRGBTrack(T3D_WORLD* world, void* track);                                    /* 0x10015580 */
int __cdecl s3dDestroyStringSprite(T3D_WORLD* world, void* sprite);                                 /* 0x10021710 */
int __cdecl t3dShareObject(void* object);                                                           /* 0x1001da90: one user more */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                                        /* 0x1001b540 */
void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);                       /* 0x10012980 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);                                /* 0x10011f70 */
T3D_POINTLIGHT* __cdecl t3dDuplicatePointLightEx(T3D_WORLD* world, T3D_POINTLIGHT* original, T3D_XYZ* position,
    int addToRegions);                                                                              /* 0x10019f00 */
T3D_HIERARCHICALSPRITEINSTANCE* __cdecl t3dDuplicateHierarchicalSprite(T3D_WORLD* world, T3D_HIERARCHICALSPRITEINSTANCE* from,
    Volume* volume);                                                                                /* 0x10018330 */
void __cdecl t3dDPVSAddActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor);                           /* 0x1007f650 */

#endif
