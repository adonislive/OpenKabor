/* RenderFunctions.h -- the loops over vertices that the drawing code calls through pointers, and the pointers. The group's name comes from
   s3dSetJumpTable; nothing in this DLL names the file. The names of the structs are those of the Mac and PPC symbols
   (s3dTransformDMSpriteToD3DScreenSpaceText1_C takes all of them); ColorChannel's and the fields' are ours. */
#ifndef RENDERFUNCTIONS_H
#define RENDERFUNCTIONS_H

#include "T3dxyz.h"
#include "T3dcolor.h"

typedef union ColorChannel {            /* first a float, 0..1; after the conversion a whole number, 0..255 */
    float f;
    int i;
} ColorChannel;

typedef struct T3D_RGBUNION {
    ColorChannel red, green, blue;      /* 0x00 */
} T3D_RGBUNION;

typedef struct T3D_UV {
    float u, v;                         /* 0x00 */
} T3D_UV;

typedef struct _D3DTLVERTEX2 {          /* the fields of Direct3D's D3DTLVERTEX */
    float x, y, z, rhw;                 /* 0x00 */
    unsigned int color, specular;       /* 0x10 the top byte of specular is the fog: 255 none, 0 full */
    float tu, tv;                       /* 0x18 */
} D3DTLVERTEX2;

typedef struct T3D_D3DSCREENSPACECOEF {
    int alpha;                          /* 0x00 0..255; for s3dTransformDMSpriteToD3DScreenSpaceText2_C and ...Solid2_C it is the brightness */
    float fogScale;                     /* 0x04 how fast it gets thicker */
    float fogStart;                     /* 0x08 the depth it starts at */
    float uOffset, vOffset;             /* 0x0C added to u and v */
    float scaleX, scaleY;               /* 0x14 scale of x and y */
    float centerX, centerY;             /* 0x1C the middle of the screen */
    float scaleZ, nearZ;                /* 0x24 depth: scale, and the nearest distance */
} T3D_D3DSCREENSPACECOEF;

/* in each of these, used[i] is 0 for a vertex to leave out. The types are those of the Mac symbols of the ..._C functions, except scale,
   which is T3D_RGB* there */
typedef void (*CulledTransformFunc)(T3D_XYZ* from, T3D_XYZ* to, float m[4][3], int count, unsigned char* used);
typedef void (*TransformFunc)(T3D_XYZ* from, T3D_XYZ* to, float m[4][3], int count);
typedef void (*CulledColorConvertFunc)(T3D_RGBUNION* color, int count, unsigned char* used);
typedef void (*CulledColorConvertWithTintFunc)(T3D_RGBUNION* color, int count, unsigned char* used, unsigned char* scale);
typedef void (*CulledDirectionalLightFunc)(T3D_XYZ* direction, T3D_COLOR* light, T3D_XYZ* normal,
                                           T3D_RGBUNION* color, int count, unsigned char* used);
typedef void (*CulledScaledDirectionalLightFunc)(T3D_XYZ* direction, T3D_COLOR* light, T3D_XYZ* normal,
                                                 unsigned char (*scale)[4], T3D_RGBUNION* color, int count, unsigned char* used);
typedef void (*CulledPointLightFunc)(T3D_XYZ* position, T3D_COLOR* light, T3D_XYZ* point,
                                     T3D_XYZ* normal, T3D_RGBUNION* color, int count, unsigned char* used);
typedef D3DTLVERTEX2* (*ScreenSpaceTextFunc)(int count, int index, unsigned char* used, T3D_XYZ* point,
                                             T3D_UV* coord, T3D_RGBUNION* color,
                                             T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes);
typedef D3DTLVERTEX2* (*ScreenSpaceSolidFunc)(int count, int index, unsigned char* used, T3D_XYZ* point,
                                              T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view,
                                              D3DTLVERTEX2* to, int* indexes);
typedef float (*FloatInvSqrtFunc)(float x);

/* the names are those of the Mac symbols; with them the linker gives the twelve the DLL's order */
extern CulledScaledDirectionalLightFunc s3dCulledScaledDirectionalLightSourceEffect;           /* 0x10a50f28 */
extern ScreenSpaceTextFunc s3dTransformDMSpriteToD3DScreenSpaceText1;                          /* 0x10a50f2c */
extern ScreenSpaceTextFunc s3dTransformDMSpriteToD3DScreenSpaceText2;                          /* 0x10a50f30 */
extern TransformFunc s3dTransform4x3;                                                          /* 0x10a50f34 */
extern ScreenSpaceSolidFunc s3dTransformDMSpriteToD3DScreenSpaceSolid2;                        /* 0x10a50f38 */
extern ScreenSpaceSolidFunc s3dTransformDMSpriteToD3DScreenSpaceSolid1;                        /* 0x10a50f3c */
extern CulledDirectionalLightFunc s3dCulledDirectionalLightSourceEffect;                       /* 0x10a50f40 */
extern CulledColorConvertFunc s3dCulledColorConvert;                                           /* 0x10a50f44 */
extern CulledPointLightFunc s3dCulledPointLightSourceEffect;                                   /* 0x10a50f48 */
extern CulledColorConvertWithTintFunc s3dCulledColorConvertWithTint;                           /* 0x10a50f4c */
extern FloatInvSqrtFunc t3dFloatInvSqrt;                                                       /* 0x10a50f50 */
extern CulledTransformFunc s3dCulledTransform4x3;                                              /* 0x10a50f54 */

void convertFloatToInt(float x, int* to);       /* 0x1007be00; our name */

/* how far a vertex is in the fog; its result is the top byte of the vertex's specular color */
#define COMPUTE_FOG(view, depth, fog) \
    convertFloatToInt((depth - view->fogStart) * view->fogScale, &fog); \
    if (fog > 255) \
        fog = 255; \
    else if (fog < 0) \
        fog = 0; \
    fog = 255 - fog
#endif
