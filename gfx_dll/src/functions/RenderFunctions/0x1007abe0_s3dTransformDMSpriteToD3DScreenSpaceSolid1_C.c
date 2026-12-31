/* 0x1007abe0 s3dTransformDMSpriteToD3DScreenSpaceSolid1_C (named as in the Mac and PPC clients, processSimpleVertices here before): the same
   as s3dTransformDMSpriteToD3DScreenSpaceText1_C 0x1007a950 without a texture: tu and tv keep what was in them. Gives the place behind the
   last one made. */
#include "RenderFunctions.h"

D3DTLVERTEX2* s3dTransformDMSpriteToD3DScreenSpaceSolid1_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes)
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
            to->x = point->x * view->scaleX * w + view->centerX;
            to->y = view->centerY - point->y * view->scaleY * w;
            to->z = view->scaleZ - view->nearZ * view->scaleZ * w;
            *indexes = index++;
            to++;
        }
        point++;
        color++;
        used++;
        indexes++;
    }
    return to;
}
