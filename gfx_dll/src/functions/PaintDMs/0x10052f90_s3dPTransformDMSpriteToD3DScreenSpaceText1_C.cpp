/* 0x10052f90 s3dPTransformDMSpriteToD3DScreenSpaceText1_C (named as in the PPC client, processVertexTransform here before): makes
   Direct3D's screen vertices, with texture, color, alpha and fog, from `count` points of a definition made by s3dDefineDMSprite2; only
   from those with used[i] not 0. point: where they are as the camera sees them; coord: the definition's own points, which have the UVs.
   The first vertex made gets the number `index`; indexes[i]: the number point i got. Gives the place behind the last one made.
   s3dTransformDMSpriteToD3DScreenSpaceText1_C 0x1007a950 does the same for UVs in a list by themselves. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "Dmsprite.h"
extern "C" {
#include "RenderFunctions.h"
}

extern "C" D3DTLVERTEX2* s3dPTransformDMSpriteToD3DScreenSpaceText1_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        S3D_PVERTEX2* coord, T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes)
{
    float w;
    int fog;

    for (; count; count--) {
        if (*used) {
            w = 1.0f / point->z;
            to->color = (view->alpha << 24) | (color->red.i << 16) | (color->green.i << 8) | color->blue.i;
            COMPUTE_FOG(view, point->z, fog);
            to->specular = fog << 24;
            to->rhw = w;
            to->tu = coord->u + view->uOffset;
            to->tv = coord->v + view->vOffset;
            to->x = point->x * view->scaleX * w + view->centerX;
            to->y = view->centerY - point->y * view->scaleY * w;
            to->z = view->scaleZ - (w * view->nearZ) * view->scaleZ;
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
