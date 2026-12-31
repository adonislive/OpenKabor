/* Csprite.h -- composite sprites: a list of 3D sprites (the components), each with its own place, turn and size in each frame.
   "Csprite" is a hint from the Mac client's file list (SRC/database/Csprite.c); nothing in this DLL names the file. The meanings
   come from the exported functions that use a field.
   A world file can have them and an actor can have one, but the DLL never draws one: t3dRenderPartialScene 0x1005fa20 calls DebugBreak for
   a composite sprite, and MyCommander::command 0x1007db00, which collects what the visibility library finds, passes over it. Nothing
   moves one on to its next frame either; its frame and its times are only kept and handed out. */
#ifndef CSPRITE_H
#define CSPRITE_H

#include <windows.h>
#include "Object.h"
#include "Volume.h"

typedef struct CompositeSprite CompositeSprite;

typedef struct FrameTrans {                 /* one component in one frame. The name is the PPC client's, and stands in
                                               this DLL's own message "FrameTrans: ooops, gimbal lock" (_t3dParseTokenStream 0x100371e0) */
    float matrix[3][3];                     /* 0x00 the turn, times the size */
    T3D_XYZ position;                       /* 0x24 its place in the whole */
    float inverseScaleSquared;              /* 0x30 1 / (size * size) */
} FrameTrans;

typedef struct CompositeComponent {         /* our name (_t3dDefineCompositeSprite 0x100112f0) */
    T3D_OBJECT* sprite;                     /* 0x00 type 0 (none) or 0x0c (3D) */
    char pad_04[0xA0 - 0x04];            /* 0x04 nothing that uses this record in the DLL reads it; it is only copied with the whole */
} CompositeComponent;

typedef struct CompositeSpriteDefinition {  /* our name (_t3dDefineCompositeSprite 0x100112f0) */
    int type;                               /* 0x00 always 0x11 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int numFrames;                 /* 0x14 */
    unsigned int numComponents;             /* 0x18 */
    FrameTrans* transforms;                 /* 0x1C frame by frame, one for each component */
    float boundingRadius;                   /* 0x20 */
    CompositeSprite* defaultInstance;       /* 0x24 */
} CompositeSpriteDefinition;

struct CompositeSprite {                    /* our name (t3dCreateCompositeSprite 0x10011730) */
    int type;                               /* 0x00 always 0x12 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    Volume* collisionVolume;                /* 0x14 */
    unsigned int currentFrame;              /* 0x18 */
    unsigned int updateInterval;            /* 0x1C how long a frame lasts, in milliseconds */
    unsigned int nextUpdateTime;            /* 0x20 when the next one is due */
    int skipFrames;                         /* 0x24 not 0: it leaves out frames when it is late */
    CompositeComponent* components;         /* 0x28 */
    T3D_XYZ centerOffset;                   /* 0x2C how far its middle is from the place of its actor */
    CompositeSpriteDefinition* definition;  /* 0x38 */
};

typedef float (*FloatInvSqrtFunc)(float x);

extern FloatInvSqrtFunc t3dFloatInvSqrt;       /* 0x10a50f50: 1 / the square root; name as in the Mac symbols */

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                                                    /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                                               /* 0x1001bc40 */
Volume* __cdecl t3dDuplicateVolume(T3D_WORLD* world, Volume* volume);                                           /* 0x10024ef0 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, Volume* volume);                                                 /* 0x10025070 */
/* It takes a Sprite3D; here void*, because a component keeps its sprite as T3D_OBJECT. */
int __cdecl t3dDestroy3DSprite(T3D_WORLD* world, void* sprite);                                                 /* 0x1000a5e0 */
int t3dCalculateHeadingPitchRollFromCoefficients(float m[3][3], float* heading, float* pitch, float* roll);     /* 0x1007c320 */
int t3dCalculateCoefficientsFromHeadingPitchRoll(float heading, float pitch, float roll, float m[3][3]);        /* 0x1007c6c0 */

#endif
