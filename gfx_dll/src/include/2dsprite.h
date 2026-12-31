/* 2dsprite.h -- 2D sprites: a definition (type 9) with, for each pitch and each heading the sprite can be seen from, a bitmap for
   each frame of its animation, and the sprites (type 0x0a) made from it, each with its own frame, timing and way of drawing. A new
   sprite starts as a copy of the definition's default instance. "2dsprite" is a hint from the Mac client's file list
   (SRC/database/2dsprite.c); nothing in this DLL names the file. The meanings and the names of the fields come from the exported
   functions that use them (t3dGet2DSpriteDefinitionPitchNumHeadingViews ...); the structs' names are ours. The bits of `flags` that all
   objects have in common: T3D_OBJECT in Object.h. */
#ifndef SPRITE2D_H
#define SPRITE2D_H

#include "Object.h"
#include "Volume.h"
#include "Renderinfo.h"

typedef struct Sprite2D Sprite2D;

typedef struct SpriteHeading {              /* one heading the sprite can be seen from (0x100096b0) */
    float lastAngle;                        /* 0x00 it is for headings below this one (512 to the circle) and not below the one before */
    T3D_OBJECT*** bmInfoList;               /* 0x04 for each frame, the world's slot that holds its bitmap */
} SpriteHeading;

typedef struct SpritePitch {                /* one pitch the sprite can be seen from, 0x10 bytes (0x10009650) */
    float lastAngle;                        /* 0x00 it is for pitches below this one: -128 is straight from below, 128 from above */
    int topOrBottom;                        /* 0x04 1: the top or the bottom; the parser's TOPORBOTTOMVIEW */
    unsigned int numHeadingViews;           /* 0x08 */
    SpriteHeading* headingViews;            /* 0x0C */
} SpritePitch;

typedef struct Sprite2DDefinition {         /* t3dUndefine2DSprite 0x100094e0 */
    int type;                               /* 0x00 always 0x09 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int numFrames;                 /* 0x14 */
    unsigned int numPitchViews;             /* 0x18 */
    SpritePitch* pitchViews;                /* 0x1C */
    float horizontalScale;                  /* 0x20 half the width of the picture for an actor of scale 1 */
    float verticalScale;                    /* 0x24 half its height */
    float depthScale;                       /* 0x28 half its length, for a view from the top or the bottom */
    float boundingRadius;                   /* 0x2C */
    Sprite2D* defaultInstance;              /* 0x30 */
} Sprite2DDefinition;

struct Sprite2D {                           /* 0x8c bytes (t3dCreate2DSprite 0x10009750) */
    int type;                               /* 0x00 always 0x0a */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 8: the animation is suspended */
    int shareCount;                         /* 0x10 how many use it */
    Volume* collisionVolume;                /* 0x14 */
    T3D_RENDERINFO renderInfo;              /* 0x18 how it is drawn; its simpleSprite is the bitmap due, set when it is drawn */
    unsigned int currentFrame;              /* 0x68 */
    unsigned int updateInterval;            /* 0x6C how long a frame lasts, in milliseconds. With 0 here and skipFrames set, going on to the
                                               next frame divides by 0: the DLL's own mistake */
    unsigned int nextUpdateTime;            /* 0x70 when the next one is due */
    int skipFrames;                         /* 0x74 not 0: it leaves out frames when it is late */
    T3D_XYZ centerOffset;                   /* 0x78 how far its middle is from the place of its actor */
    void* palette;                          /* 0x84 nothing in the DLL draws with it */
    Sprite2DDefinition* definition;         /* 0x88 */
};

typedef struct Sprite2DContext {            /* the render context (T3ddev.h's T3D_RENDERCONTEXT) as t3dSet2DSpriteRenderMethod 0x100099f0
                                               uses it; only what is used here. Our name */
    char pad_000[0x3D8];
    unsigned int numUserDefinedRenderMethods;   /* 0x3D8 how many render methods of the user's own it has */
} Sprite2DContext;

void __cdecl t3dFreeMemory(void* memory);                                               /* 0x100813a0 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */
Volume* __cdecl t3dDuplicateVolume(T3D_WORLD* world, Volume* volume);   /* 0x10024ef0 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, Volume* volume);           /* 0x10025070 */

#endif
