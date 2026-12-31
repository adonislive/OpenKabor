/* 3dsprite.h -- 3D sprites: a definition (type 0x0b) with vertices, normals and polygons, and the sprites (type 0x0c) made from it,
   each with its own way of drawing each polygon (render method, light, pen, texture and its placing). A sprite without its own
   way (renderInfo 0) uses that of the definition's default instance until a setter gives it a copy. "3dsprite" is a hint from the
   Mac client's file list (SRC/database/3dsprite.c); nothing in this DLL names the file. The meanings and the names of the fields
   come from the exported functions that use them.
   A world file can have them and an actor can have one, but the DLL never draws one: t3dRenderPartialScene 0x1005fa20 passes over type
   0x0c, _t3dRenderArrays 0x1007dea0 has no case for it, and _t3dPaintHSprite 0x10044510 calls DebugBreak for one that hangs on a part of a
   hierarchical sprite. What a sprite says about drawing is only kept and handed out; its size and its center offset are used. */
#ifndef SPRITE3D_H
#define SPRITE3D_H

#include "Object.h"
#include "Volume.h"
#include "Geom.h"
#include "Renderinfo.h"

typedef struct Sprite3D Sprite3D;

typedef struct Sprite3DDefinition {         /* our name (t3dUndefine3DSprite 0x10009f30) */
    int type;                               /* 0x00 always 0x0b */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x10: as in Object.h */
    int shareCount;                         /* 0x10 how many use it; its default instance counts as one */
    unsigned int numVertices;               /* 0x14 how many vertices it has */
    T3D_XYZ* vertices;                      /* 0x18 its own copy of them */
    T3D_XYZ* normals;                       /* 0x1C one for each vertex, or 0 */
    unsigned int numPolygons;               /* 0x20 how many polygons it has */
    T3D_POLYGON* polygons;                  /* 0x24 they name their vertices by number */
    float boundingRadius;                   /* 0x28 as the world file has it, else 1; an actor's scale is not in it */
    Sprite3D* defaultInstance;              /* 0x2C a new sprite starts as a copy of it */
} Sprite3DDefinition;

struct Sprite3D {                           /* 0x30 bytes; our name (t3dCreate3DSprite 0x1000a2b0) */
    int type;                               /* 0x00 always 0x0c */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x10: as in Object.h */
    int shareCount;                         /* 0x10 how many use it; 0 for a new one */
    Volume* collisionVolume;                /* 0x14 its own (Volume.h) */
    T3D_RENDERINFO* renderInfo;             /* 0x18 how each polygon is drawn, its own; 0: as the default instance's */
    T3D_XYZ centerOffset;                   /* 0x1C how far its middle is from the place of its actor */
    void* palette;                          /* 0x28 0: none; nothing in the DLL draws with it */
    Sprite3DDefinition* definition;         /* 0x2C what it was made of */
};

typedef struct Sprite3DContext {            /* our name: the render context (T3ddev.h's T3D_RENDERCONTEXT) as
                                               t3dSet3DSpritePolygonRenderMethod 0x1000a780 uses it; only what is used here */
    char pad_000[0x3D8];
    unsigned int numUserDefinedRenderMethods;   /* 0x3D8 how many render methods of the user's own it has */
} Sprite3DContext;

typedef float (*FloatInvSqrtFunc)(float x);

extern FloatInvSqrtFunc t3dFloatInvSqrt;                                            /* 0x10a50f50: 1 / the square root; name as in the Mac symbols */

void __cdecl t3dFreeMemory(void* memory);                                           /* 0x100813a0 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                        /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                   /* 0x1001bc40 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);        /* 0x10012860 */
Volume* __cdecl t3dDuplicateVolume(T3D_WORLD* world, Volume* volume);               /* 0x10024ef0 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, Volume* volume);                     /* 0x10025070 */
/* It takes a SimpleSprite; here void*, because the render record keeps its texture as T3D_OBJECT. */
int __cdecl t3dDestroySimpleSprite(T3D_WORLD* world, void* sprite);                 /* 0x10022be0 */
int __cdecl copy3DSpriteRenderInfo(Sprite3D* sprite);                               /* 0x1000a810 */

#endif
