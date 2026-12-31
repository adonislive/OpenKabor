/* PaintDMs.h -- drawing DM sprites (those of the zone's regions, of actors and of a hierarchical sprite's parts) with their light, and
   string sprites. "PaintDMs" is a hint from the Mac client's file list (SRC/render/PaintDMs.c); nothing in this DLL names the file. What the
   fields mean comes from the functions that use them. */
#ifndef PAINTDMS_H
#define PAINTDMS_H

#include "T3ddev.h"
#include "T3dxyz.h"

struct T3DPlacement {                   /* a part's axes and place in the world (T3D_DAG's objectToWorld and position); our name */
    float axes[3][3];                   /* 0x00 */
    T3D_XYZ position;                   /* 0x24 */
};

struct S3D_OBJECTSPACELIGHT {           /* 0x1C bytes: a light as one sprite's points need it, in the sprite's own space (0x1004b750,
                                           0x1004b9c0 and 0x1004bb40 make them); the name is the Mac and PPC clients', those of the fields
                                           are ours */
    int type;                           /* 0x00 0x1e: a point light, 0x1f: a directional one */
    T3D_XYZ position;                   /* 0x04 where it is; of a directional one its direction */
    T3D_XYZ color;                      /* 0x10 red, green, blue, times its strength */
};

extern "C" {
int s3dPaintStringSprite(T3DPlacement* place, T3D_RENDERCONTEXT* context, float lift);  /* 0x10054820 */
int s3dSetStringSpriteClipFlags(T3D_RENDERCONTEXT* context, float x, float y, float z, float farZ, float radius); /* 0x10054e70 */
}

#endif
