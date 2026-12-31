/* Materapi.h -- materials, and the palettes that list them for a mesh. "materapi" is a hint from the Mac client's file list
   (SRC/database/materapi.c); nothing in this DLL names the file. The field names are those of the exported functions that get and
   set them, except where the comment says something else. The bits of `flags` that all objects have in common: T3D_OBJECT in Object.h. */
#ifndef MATERAPI_H
#define MATERAPI_H

#include "Object.h"
#include "T3drgb.h"

typedef struct MaterialDefinition {         /* how a face is drawn; 0x40 bytes. The name is ours, after the world file's word
                                               MATERIALDEFINITION */
    int type;                               /* 0x00 always 0x45 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x10: as in Object.h (the loader 0x1002fc90 sets it), 0x20: the memory
                                               is the caller's */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int renderMethod;              /* 0x14 its bits: Renderinfo.h; 0x80000000 and a number: one of the user's own */
    float constantIntensity;                /* 0x18 how bright it is, from 0 to 1, with 8 (CONSTANT) in its render method */
    float ambientScalar;                    /* 0x1C how much of the ambient light it takes (1: all of it), with 0x14 (SCALEDAMBIENT) in it.
                                               The exports of the materials spell it so; those of the sprites say AmbientScaler */
    int twoSided;                           /* 0x20 not 0: it is */
    T3D_OBJECT* simpleSprite;               /* 0x24 its texture, or 0 */
    int field_28;                           /* 0x28 the text parser sets it to 0, s3dDefineMaterial 0x1001cca0 and the loader of binary files
                                               0x1002fc90 leave it alone; s3dProcessDMSprite 0x10050e20 copies it to the render record's
                                               0x48, which nothing reads. The clients' s3dDefineMaterial leaves it alone too */
    char pen;                               /* 0x2C PEN in the world file; from a binary one 1 when the color has an alpha, else 0 */
    float uShiftPerMs;                      /* 0x30 how far the texture moves in a millisecond (UVSHIFTPERMS in the world file) */
    float vShiftPerMs;                      /* 0x34 */
    float uShift;                           /* 0x38 how far it has moved, kept between -1 and 1 (s3dUpdateMaterialPaletteAnimations 0x100508d0); our name */
    float vShift;                           /* 0x3C the same */
} MaterialDefinition;

typedef struct S3D_MATERIALPALETTE {        /* 0x28 bytes. The name is the Mac and PPC clients' (s3dUpdateMaterialPaletteAnimations takes one) */
    int type;                               /* 0x00 always 0x46 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int numEntries;                /* 0x14 */
    MaterialDefinition** entries;           /* 0x18 the materials; the palette counts as one user of each */
    T3D_RGB* tints;                         /* 0x1C one for each entry, or 0 */
    int animated;                           /* 0x20 0: no material in it moves, so s3dUpdateMaterialPaletteAnimations passes over it; 1 when it is made and
                                               when an entry is set. Our name */
    unsigned int lastUpdateTime;            /* 0x24 when s3dUpdateMaterialPaletteAnimations last saw it; at first, when it was made. Our name */
} S3D_MATERIALPALETTE;

typedef struct MaterialContext {            /* our name: the render context (T3ddev.h's T3D_RENDERCONTEXT) as s3dSetMaterialDefRenderMethod
                                               0x1001ce20 uses it; only what is used here */
    char pad_000[0x3D8];
    unsigned int numUserDefinedRenderMethods;   /* 0x3D8 how many render methods of the user's own it has */
} MaterialContext;

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */
/* It takes a SimpleSprite; here void*, because a material keeps its texture as T3D_OBJECT. */
int __cdecl t3dDestroySimpleSprite(T3D_WORLD* world, void* sprite);                /* 0x10022be0 */

#endif
