/* Ssprite.h -- simple sprites: a definition holds the frames of an animated picture, a sprite shows one of them. "Ssprite" is a
   hint from the Mac client's file list (SRC/database/Ssprite.c); nothing in this DLL names the file. What the fields mean comes
   from the exported functions that use them, and so do their names. */
#ifndef SSPRITE_H
#define SSPRITE_H

#include "Object.h"

struct T3D_tagBMINFO;                       /* Dib.h's: a bitmap (type 0x1b). A frame is a bitmap's place in the world's bmInfoList */

typedef struct SimpleSpriteDefinition {     /* our name (t3dDefineSimpleSprite 0x10022730) */
    int type;                               /* 0x00 always 0x05 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x20: the memory is the caller's */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int numFrames;                 /* 0x14 */
    struct T3D_tagBMINFO*** bmInfoList;     /* 0x18 the frames; the definition counts as one user of each bitmap */
    struct SimpleSprite* defaultInstance;   /* 0x1C */
} SimpleSpriteDefinition;

typedef struct SimpleSprite {               /* our name (t3dCreateSimpleSprite 0x10022a60) */
    int type;                               /* 0x00 always 0x06 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 8: suspended, 0x20: the memory is the caller's */
    unsigned int shareCount;                /* 0x10 how many use it; unsigned here, because t3dDestroySimpleSprite 0x10022be0 compares it so */
    struct T3D_tagBMINFO** currentBMInfo;   /* 0x14 the frame it shows */
    unsigned int currentFrame;              /* 0x18 its number */
    unsigned int updateInterval;            /* 0x1C how long a frame lasts, in milliseconds. With 0 here and skipFrames set, going on to the
                                               next frame divides by 0: the DLL's own mistake */
    unsigned int nextUpdateTime;            /* 0x20 when the next one is due */
    int skipFrames;                         /* 0x24 not 0: it leaves out frames when it is late */
    SimpleSpriteDefinition* definition;     /* 0x28 */
} SimpleSprite;

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                        /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                   /* 0x1001bc40 */

#endif
