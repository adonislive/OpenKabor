/* 0x1007ad00 s3dTransformDMSpriteToD3DScreenSpaceSolid2_C (named as in the Mac and PPC clients, processAlphaVertices here before): the same
   as s3dTransformDMSpriteToD3DScreenSpaceText2_C 0x1007aa90, with view->alpha as brightness, but without a texture: tu and tv keep what was
   in them. Gives the place behind the last one made. */
#include "RenderFunctions.h"

D3DTLVERTEX2* s3dTransformDMSpriteToD3DScreenSpaceSolid2_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes)
{
    float w;
    int fog;

    for (; count; count--) {
        if (*used) {
            w = 1.0f / point->z;
            to->color = 0xff000000 | (((color->red.i * view->alpha) >> 8) << 16) | (((color->green.i * view->alpha) >> 8) << 8)
                        | ((color->blue.i * view->alpha) >> 8);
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
