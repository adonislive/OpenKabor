/* Sphrlist.h -- sphere lists: a definition (centers and radii) and the objects that use it. "Sphrlist" is a hint from the Mac
   client's file list (SRC/database/Sphrlist.c); nothing in this DLL names the file. What the fields mean, and their names, come from
   the exported functions that use them (t3dGetSphereListDefinitionCenterList ...). */
#ifndef SPHRLIST_H
#define SPHRLIST_H

#include "Zoneapi.h"

typedef struct SphereListDefinition {       /* t3dDefineSphereList 0x100217b0; our name */
    int type;                               /* 0x00 always 0x03 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 the default instance, those made from it, and other users */
    float boundingRadius;                   /* 0x14 */
    unsigned int numSpheres;                /* 0x18 */
    T3D_XYZ* centerList;                    /* 0x1C */
    float* radiusList;                      /* 0x20 */
    struct T3D_tagSPHERELISTINSTANCE* defaultInstance;  /* 0x24 a new sphere list starts as a copy of it */
} SphereListDefinition;

typedef struct T3D_tagSPHERELISTINSTANCE {  /* the name is the PPC client's (parCreateSphereList, here 0x1003e7f0,
                                               gives one back) */
    int type;                               /* 0x00 always 0x04 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    T3D_ACTORINSTANCE* actor;               /* 0x10 the actor it belongs to */
    float scaleFactor;                      /* 0x14 */
    SphereListDefinition* definition;       /* 0x18 */
} T3D_SPHERELISTINSTANCE;

void* __cdecl t3dAllocateMemory(unsigned int size);                                /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                          /* 0x100813a0 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);               /* 0x10011f70 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);       /* 0x10012860 */
void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);      /* 0x10012980 */

#endif
