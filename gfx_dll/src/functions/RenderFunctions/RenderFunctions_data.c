/* COMPILE_FLAGS: /O2 */
/* The pointers to the drawing functions, which s3dSetJumpTable 0x1007a3d0 sets. They stand behind the C runtime's
   variables: the linker puts those there that a C file defines without a value and without a section name. Their order there
   follows from their names, not from the order of these lines: with the names of the Mac client it is the DLL's. data_names.csv
   has the address of the first of the others. */
#include "RenderFunctions.h"
#include "T3dglob.h"

float* g_pColorToFloat = _t3dgGlobals.colorToFloat;      /* 0x100f9134: for RenderFunctions.asm */

CulledScaledDirectionalLightFunc s3dCulledScaledDirectionalLightSourceEffect;
ScreenSpaceTextFunc s3dTransformDMSpriteToD3DScreenSpaceText1;
ScreenSpaceTextFunc s3dTransformDMSpriteToD3DScreenSpaceText2;
TransformFunc s3dTransform4x3;
ScreenSpaceSolidFunc s3dTransformDMSpriteToD3DScreenSpaceSolid2;
ScreenSpaceSolidFunc s3dTransformDMSpriteToD3DScreenSpaceSolid1;
CulledDirectionalLightFunc s3dCulledDirectionalLightSourceEffect;
CulledColorConvertFunc s3dCulledColorConvert;
CulledPointLightFunc s3dCulledPointLightSourceEffect;
CulledColorConvertWithTintFunc s3dCulledColorConvertWithTint;
FloatInvSqrtFunc t3dFloatInvSqrt;      /* t3dFloatInvSqrt in the Mac symbols */
CulledTransformFunc s3dCulledTransform4x3;
