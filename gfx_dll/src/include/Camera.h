/* Camera.h -- the camera. "Camera" is a hint from the Mac client's file list (SRC/render/Camera.c); nothing in this DLL names the file. In a
   header of its own and in plain C, because C files use the camera too, and they can't include T3ddev.h. */
#ifndef CAMERA_H
#define CAMERA_H

#include "T3dxyz.h"

typedef struct T3D_tagCAMERA {          /* the camera, 0xD8 bytes, made by t3dCreateCamera 0x100417c0; the name is the Mac and PPC
                                           clients' (CParticleSystem::ProcessFrame), the fields' names are ours, with the words of the exports
                                           t3dGetCamera... and t3dSetCamera... */
    int type;                           /* 0x00 always 0x39 */
    unsigned int regionNumber;          /* 0x04 the region it is in */
    T3D_XYZ position;                   /* 0x08 where it is */
    float heading;                      /* 0x14 512 to the circle, as all angles */
    float pitch;                        /* 0x18 */
    float roll;                         /* 0x1C */
    float halfViewAngle;                /* 0x20 half of what t3dSetCameraLens 0x10041950 is given */
    float aspectRatio;                  /* 0x24 */
    float hither;                       /* 0x28 the near plane */
    float scaleZ;                       /* 0x2C 20000 / (20000 - hither), for the z-buffer */
    float yon;                          /* 0x30 the far plane */
    void* imageBuffer;                  /* 0x34 t3dSetCameraImageBuffer 0x100418d0 */
    unsigned int imageBufferWidth;      /* 0x38 */
    unsigned int imageBufferHeight;     /* 0x3C */
    unsigned int field_40;              /* 0x40 the image buffer's width again; what sets it apart from imageBufferWidth does not show: it is only
                                           copied to the context's field_188, which nothing reads, nor does the Mac client */
    void* renderBuffer;                 /* 0x44 t3dSetCameraRenderBuffer 0x10041900 */
    unsigned int renderBufferWidth;     /* 0x48 of the part of the screen that is drawn to (t3dSetCameraRenderWindow 0x1006bdd0) */
    unsigned int renderBufferHeight;    /* 0x4C */
    int associatedActorNumber;          /* 0x50 the actor it goes with, -1: none */
    float renderWindowLeft;             /* 0x54 t3dSetCameraRenderWindow */
    float renderWindowTop;              /* 0x58 */
                                        /* from here to 0xD0: t3dComputeCameraWorldToEyeCoefficients 0x10041aa0 */
    float cotangentX;                   /* 0x5C the cotangent of halfViewAngle */
    float cotangentY;                   /* 0x60 that times aspectRatio */
    float scaleX;                       /* 0x64 half of renderBufferWidth */
    float scaleY;                       /* 0x68 half of renderBufferHeight */
    float worldToEye[3][3];             /* 0x6C from the world's directions to the camera's: its axes in the world, one in each column; column 2
                                           is the one it looks along */
    float worldToClipX[3];              /* 0x90 column 0 times cotangentX: gives x so that a point in view has -z <= x <= z */
    float worldToClipY[3];              /* 0x9C column 1 times cotangentY, the same for y */
    float worldToScreenX[3];            /* 0xA8 worldToClipX times scaleX: gives x on the screen, times z, from the middle */
    float worldToScreenY[3];            /* 0xB4 worldToClipY times scaleY */
    float viewCotangentY;               /* 0xC0 cotangentY again; these five are only copied to the context's of the same names */
    float viewCotangentX;               /* 0xC4 cotangentX again */
    float viewCotangentProduct;         /* 0xC8 */
    float inverseCotangentXSquared;     /* 0xCC 1 / (cotangentX * cotangentX) */
    float inverseCotangentYSquared;     /* 0xD0 1 / (cotangentY * cotangentY) */
    float actorYon;                     /* 0xD4 the far plane for actors, 0: none (s3dSetCameraActorYon 0x10041930) */
} T3D_CAMERA;

#endif
