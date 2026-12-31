/* BSprite.h -- blit sprites: a simple sprite drawn flat with a render method of its own and a tint. "BSprite" is a hint from the
   Mac client's file list (SRC/database/BSprite.c); nothing in this DLL names the file. The meanings come from the exported functions
   that use a field. */
#ifndef BSPRITE_H
#define BSPRITE_H

#include "Object.h"
#include "Renderinfo.h"

typedef struct BlitSprite BlitSprite;

typedef struct BlitSpriteDefinition {       /* our name (t3dDefineBlitSprite 0x10010e70) */
    int type;                               /* 0x00 always 0x07 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    BlitSprite* defaultInstance;            /* 0x14 */
} BlitSpriteDefinition;

struct BlitSprite {                         /* our name (t3dCreateBlitSprite 0x100110e0); 0x70 bytes */
    int type;                               /* 0x00 always 0x08 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int renderMethod;              /* 0x14 its bits: Renderinfo.h; 0x80000000 and a number: one of the user's own */
    T3D_RENDERINFO renderInfo;              /* 0x18 how it is drawn (_t3dPaintBlitSprite 0x10041780); its kind is 0 until the tint is first
                                               set, and the alpha is then 0xff or from bits 16..19 of the render method */
    T3D_OBJECT* simpleSprite;               /* 0x68 */
    BlitSpriteDefinition* definition;       /* 0x6C */
};

typedef struct BlitSpriteContext {          /* our name: the render context (T3ddev.h's T3D_RENDERCONTEXT) as t3dSetBlitSpriteTint 0x10011260
                                               uses it; only what is used here */
    char pad_000[0x3DC];
    unsigned int* userDefinedRenderMethods;         /* 0x3DC the render methods of the user's own */
} BlitSpriteContext;

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                        /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                   /* 0x1001bc40 */

#endif
