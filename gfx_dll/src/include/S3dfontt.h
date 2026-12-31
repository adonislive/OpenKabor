/* S3dfontt.h -- text in the world: a font texture holds the characters of a font in one bitmap, a string sprite is a line of text.
   "S3dfontt" is a hint from the Mac client's file list (SRC/database/S3dfontt.cpp); nothing in this DLL names the file. The structs'
   names are the Mac and PPC clients' (CDisplay::ChangeDagStringSprite takes a font texture, s3dCalcStringSpriteDimensions a string
   sprite); the fields' names are ours, from what the exported functions do with them. */
#ifndef S3DFONTT_H
#define S3DFONTT_H

#include "FontManager.h"

extern "C" {
#include "Object.h"
#include "Dib.h"                            /* T3D_tagBMINFO */
#include "RenderFunctions.h"                /* T3D_UV */
#include "T3drgb.h"                         /* T3D_RGB */
}

struct S3D_FONTTEXTURE {
    int type;                               /* 0x00 always 0x50 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    unsigned int firstChar;                 /* 0x14 */
    unsigned int lastChar;                  /* 0x18 s3dCreateFontTextureBMInfo 0x10020c40 leaves it out: it has a place in the lists below, but
                                               nothing is written there */
    int height;                             /* 0x1C */
    int* charWidths;                        /* 0x20 */
    T3D_UV* upperLeft;                      /* 0x24 the characters' upper left corners in the bitmap */
    T3D_UV* lowerRight;                     /* 0x28 their lower right corners */
    T3D_tagBMINFO** bitmap;                 /* 0x2C the bitmap's place in the world's list */
};

struct S3D_STRINGSPRITE {
    int type;                               /* 0x00 always 0x51 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    int shareCount;                         /* 0x10 how many use it */
    S3D_FONTTEXTURE* font;                  /* 0x14 */
    char* text;                             /* 0x18 */
    unsigned int length;                    /* 0x1C the text's */
    int renderMethod;                       /* 0x20 with 0x80000000: the number of one of the render context's userDefinedRenderMethods */
    int bMaxScaleFactor;                    /* 0x24 a largest scale factor is set; nothing in the DLL reads it */
    float maxScaleFactor;                   /* 0x28 */
    float invMaxScaleFactor;                /* 0x2C 1 / it, or 0: nearer than this the text grows no more */
    int bYonClip;                           /* 0x30 it is not drawn behind yonClipDistance */
    float yonClipDistance;                  /* 0x34 */
    float scale;                            /* 0x38 s3d_gfFontToWorldSpaceScale */
    int width;                              /* 0x3C */
    int height;                             /* 0x40 */
    float radius;                           /* 0x44 of the circle around it */
    T3D_RGB tint;                           /* 0x48 */
};

extern "C" {
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */
}
int __cdecl s3dCalcStringSpriteDimensions(S3D_STRINGSPRITE* sprite);               /* 0x100212c0 */
int __cdecl s3dCreateFontTextureBMInfo(T3D_WORLD* world, S3D_FONTTEXTURE* font, const char* name, int height); /* 0x10020c40 */

#endif
