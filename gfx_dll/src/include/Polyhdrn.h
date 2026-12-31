/* Polyhdrn.h -- polyhedrons: a definition (vertices and polygons) and the objects that use it. "Polyhdrn" is a hint from the Mac
   client's file list (SRC/database/Polyhdrn.c); nothing in this DLL names the file. */
#ifndef POLYHDRN_H
#define POLYHDRN_H

#include "World.h"
#include "Geom.h"

typedef struct PolyhedronDefinition {       /* our name (t3dDefinePolyhedron 0x1001e860) */
    int type;                               /* 0x00 always 0x01 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 the default instance, those made from it, and other users */
    float boundingRadius;                   /* 0x14 */
    unsigned int numEdgePolygons;           /* 0x18 */
    T3D_EDGEPOLYGON* edgePolygons;          /* 0x1C */
    unsigned int numVertices;               /* 0x20 */
    T3D_XYZ* vertices;                      /* 0x24 */
    struct T3D_tagPOLYHEDRONINSTANCE* defaultInstance;      /* 0x28 a new polyhedron starts as a copy of it */
} PolyhedronDefinition;

typedef struct T3D_tagPOLYHEDRONINSTANCE {  /* the name is the PPC client's (parCreatePolyhedron, here 0x1003e690) */
    int type;                               /* 0x00 always 0x02 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 set to 0; t3dShareObject 0x1001da90 doesn't count for this type */
    float scaleFactor;                      /* 0x14 */
    PolyhedronDefinition* definition;       /* 0x18 */
} T3D_POLYHEDRONINSTANCE;

void* __cdecl t3dAllocateMemory(unsigned int size);                                     /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                               /* 0x100813a0 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                            /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                       /* 0x1001bc40 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);            /* 0x10012860 */

#endif
