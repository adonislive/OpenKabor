/* 0x10053250 s3dPTransformDMSpriteToD3DScreenSpaceText2_C (named as in the PPC client, processVertexTransformWithAlpha here before):
   as s3dPTransformDMSpriteToD3DScreenSpaceText1_C (0x10052f90), with each color scaled by view->alpha (0..255) and the alpha 255, as
   s3dTransformDMSpriteToD3DScreenSpaceSolid2_C (0x1007ad00). Gives the place after the last one. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "Dmsprite.h"
extern "C" {
#include "RenderFunctions.h"
}

extern "C" D3DTLVERTEX2* s3dPTransformDMSpriteToD3DScreenSpaceText2_C(int count, int index, unsigned char* used,
        T3D_XYZ* point, S3D_PVERTEX2* coord, T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view,
        D3DTLVERTEX2* to, int* indexes)
{
    float depth = view->nearZ * view->scaleZ;
    float w;
    int fog;

    for (; count; count--) {
        if (*used) {
            w = 1.0f / point->z;
            to->color = 0xff000000 | (((color->red.i * view->alpha) >> 8) << 16) | (((color->green.i * view->alpha) >> 8) << 8)
                        | ((color->blue.i * view->alpha) >> 8);
            COMPUTE_FOG(view, point->z, fog);
            to->specular = fog << 24;
            to->tu = coord->u + view->uOffset;
            to->tv = coord->v + view->vOffset;
            to->rhw = w;
            to->x = point->x * view->scaleX * w + view->centerX;
            to->y = view->centerY - point->y * view->scaleY * w;
            to->z = view->scaleZ - w * depth;
            *indexes = index++;
            to++;
        }
        point++;
        coord++;
        color++;
        used++;
        indexes++;
    }
    return to;
}
