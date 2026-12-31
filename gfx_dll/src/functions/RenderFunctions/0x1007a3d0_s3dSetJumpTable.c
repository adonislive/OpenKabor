/* 0x1007a3d0 s3dSetJumpTable (named as in the Mac and PPC clients, initializeRenderFunctions here before): sets the pointers through which
   the drawing code calls the loops over vertices, and t3dFloatInvSqrt, when the library starts. They always get the versions in C (_C).
   The DLL has others too, some for 3DNow! (RenderFunctions.asm), but nothing sets a pointer to those: on a processor with 3DNow! this
   only reports "Using AMDK3D.". Seven of the pointers are set a second time, to the same functions. */
#include "RenderFunctions.h"

extern int bAMDK3D;    /* 0x10a47ec0: 1 on AMD with 3DNow! */

int stfdebug(const char* format, ...);              /* 0x10080f60 */
float t3dFloatInvSqrt_C(float x);                   /* 0x1007c2a0 */
void s3dCulledTransform4x3_C(T3D_XYZ* from, T3D_XYZ* to, float m[4][3], int count, unsigned char* used);                /* 0x1007a4b0 */
void s3dTransform4x3_C(T3D_XYZ* from, T3D_XYZ* to, float m[4][3], int count);                                           /* 0x1007a530 */
void s3dCulledColorConvert_C(T3D_RGBUNION* color, int count, unsigned char* used);                                      /* 0x1007a5b0 */
void s3dCulledColorConvertWithTint_C(T3D_RGBUNION* color, int count, unsigned char* used, unsigned char* scale);        /* 0x1007a6a0 */
D3DTLVERTEX2* s3dTransformDMSpriteToD3DScreenSpaceText1_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        T3D_UV* coord, T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes);              /* 0x1007a950 */
D3DTLVERTEX2* s3dTransformDMSpriteToD3DScreenSpaceText2_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        T3D_UV* coord, T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes);              /* 0x1007aa90 */
D3DTLVERTEX2* s3dTransformDMSpriteToD3DScreenSpaceSolid1_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes);                             /* 0x1007abe0 */
D3DTLVERTEX2* s3dTransformDMSpriteToD3DScreenSpaceSolid2_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes);                             /* 0x1007ad00 */
void s3dCulledDirectionalLightSourceEffect_C(T3D_XYZ* direction, T3D_COLOR* light, T3D_XYZ* normal, T3D_RGBUNION* color,
        int count, unsigned char* used);                                                                                /* 0x1007ae30 */
void s3dCulledScaledDirectionalLightSourceEffect_C(T3D_XYZ* direction, T3D_COLOR* light, T3D_XYZ* normal,
        unsigned char (*scale)[4], T3D_RGBUNION* color, int count, unsigned char* used);                                /* 0x1007aee0 */
void s3dCulledPointLightSourceEffect_C(T3D_XYZ* position, T3D_COLOR* light, T3D_XYZ* point, T3D_XYZ* normal,
        T3D_RGBUNION* color, int count, unsigned char* used);                                                           /* 0x1007afa0 */

void s3dSetJumpTable(void)
{
    s3dCulledColorConvert = s3dCulledColorConvert_C;
    s3dCulledColorConvertWithTint = s3dCulledColorConvertWithTint_C;
    s3dCulledTransform4x3 = s3dCulledTransform4x3_C;
    s3dTransform4x3 = s3dTransform4x3_C;
    s3dCulledDirectionalLightSourceEffect = s3dCulledDirectionalLightSourceEffect_C;
    s3dCulledPointLightSourceEffect = s3dCulledPointLightSourceEffect_C;
    s3dTransformDMSpriteToD3DScreenSpaceText1 = s3dTransformDMSpriteToD3DScreenSpaceText1_C;
    s3dTransformDMSpriteToD3DScreenSpaceSolid1 = s3dTransformDMSpriteToD3DScreenSpaceSolid1_C;
    s3dTransformDMSpriteToD3DScreenSpaceText2 = s3dTransformDMSpriteToD3DScreenSpaceText2_C;
    s3dTransformDMSpriteToD3DScreenSpaceSolid2 = s3dTransformDMSpriteToD3DScreenSpaceSolid2_C;
    t3dFloatInvSqrt = t3dFloatInvSqrt_C;
    s3dCulledScaledDirectionalLightSourceEffect = s3dCulledScaledDirectionalLightSourceEffect_C;
    if (bAMDK3D)   /* 0x10a47ec0 */
        stfdebug("Using AMDK3D.\n");
    s3dTransform4x3 = s3dTransform4x3_C;
    s3dCulledTransform4x3 = s3dCulledTransform4x3_C;
    s3dCulledColorConvert = s3dCulledColorConvert_C;
    s3dCulledColorConvertWithTint = s3dCulledColorConvertWithTint_C;
    s3dCulledDirectionalLightSourceEffect = s3dCulledDirectionalLightSourceEffect_C;
    s3dCulledPointLightSourceEffect = s3dCulledPointLightSourceEffect_C;
    s3dCulledScaledDirectionalLightSourceEffect = s3dCulledScaledDirectionalLightSourceEffect_C;
}
