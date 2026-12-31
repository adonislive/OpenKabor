/* 2dpoly.h -- lines, rectangles and shapes with four corners that are drawn in front of the 3D view, and the grass around a place.
   "2dpoly" is a hint from the Mac client's file list (SRC/render/2dpoly.c); nothing in this DLL names the file. Names of the data and of
   the functions as in the Mac client's symbols, unless marked as ours; the records' names and those of their members are ours. */
#ifndef _2DPOLY_H
#define _2DPOLY_H

#include "T3ddev.h"

typedef struct T3D_tagWORLD T3D_WORLD;

struct T3DDeferred2DPrim {              /* what waits to be drawn, 0x0C bytes */
    int type;                           /* 0x00 1: a line, 2: the outline of a rectangle, 3: a filled shape with four corners */
    int firstVertex;                    /* 0x04 in s_aD3DVert */
    IDirect3DBaseTexture8* texture;     /* 0x08 or NULL */
};

struct T3DDeferred2DPrimA {             /* what t3dDefer2DQuadA notes, 0x10 bytes; nothing in the DLL reads it */
    int type;                           /* 0x00 always 3: a filled shape with four corners */
    int firstVertex;                    /* 0x04 in s_aD3DVertA (0x102e85f0) */
    unsigned int flags;                 /* 0x08 always 0x2A */
    T3D_tagBMINFO* texture;             /* 0x0C or NULL */
};

struct T3DFloraObject {                 /* a piece of grass, 0x34 bytes; eqgame's g_GrassObjects */
    T3D_XYZ corners[4];                 /* 0x00 */
    union {
        int tag;                        /* 0x30 which of grassTags; t3dSetRadialFloraObjectList puts the texture in its place */
        T3D_tagBMINFO* texture;
    };
};

extern "C" {
extern D3DTLVERTEX2 s_aD3DVert[24000];              /* 0x10221270 */
extern T3DDeferred2DPrim s_aDeferred2DItem[4000];   /* 0x102dca70 */
extern int s_iNumD3DVerts;                          /* 0x103a3df0 */
extern int s_iNumDeferred2DItems;                   /* 0x103a3df4 */
extern IDirect3DBaseTexture8* s_pLast2DPrimTex;     /* 0x103a3df8 */
extern int s_iLast2DPrimVS;                         /* 0x100f5f8c */
extern float g_fFloraCenterX;                       /* 0x103a3dfc */
extern float g_fFloraCenterY;                       /* 0x103a3e00 */
extern float g_fFloraCenterZ;                       /* 0x103a3e04 */
extern float g_fFloraRadiusSquared;                 /* 0x103a3e08 */
extern T3DFloraObject* g_pFloraObjects;             /* 0x103a3e0c */
extern int g_iFloraCount;                           /* 0x103a3e10 */
extern const char* grassTags[124];                  /* 0x100f5f90 */
extern T3DDeferred2DPrimA s_aDeferred2DItemA[6000]; /* 0x10209b70; only t3dDefer2DQuadA uses this one and the next three; their
                                                       names are ours, after those above with the A of its name */
extern D3DTLVERTEX2 s_aD3DVertA[24000];             /* 0x102e85f0 */
extern int s_iNumD3DVertsA;                         /* 0x103a3e14: how many of s_aD3DVertA are used */
extern int s_iNumDeferred2DItemsA;                  /* 0x103a3e18: how many of s_aDeferred2DItemA are used */

void t3dAddDeferred2DItem(int type, int index);     /* 0x1006b7c0 */
void* t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);      /* 0x10012980 */
void _t3dDeferPolys(int kind, T3D_RENDERCONTEXT* context, T3D_tagBMINFO* texture, struct S3D_DMSPRITEDEFINITION* sprite, int first, int count, int bNoOffset,
                    int bAdditive, int alpha, unsigned int flags, D3DCOLOR color, T3D_XYZ* corners);   /* 0x1006c7f0 */
}

#endif
