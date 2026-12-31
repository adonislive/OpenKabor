/* 0x1007a950 s3dTransformDMSpriteToD3DScreenSpaceText1_C (named as in the Mac and PPC clients, processParticleVertices here before): makes
   Direct3D's screen vertices, with texture, color, alpha and fog, from `count` places in the coordinates of the view; only from those with
   used[i] not 0. x and y are in pixels, z is from 0 at the nearest distance to scaleZ far away. The first one made gets the number
   `index`; indexes[i]: the number place i got. Colors are whole numbers from 0 to 255 by now. Gives the place behind the last one made. */
#include "RenderFunctions.h"

D3DTLVERTEX2* s3dTransformDMSpriteToD3DScreenSpaceText1_C(int count, int index, unsigned char* used, T3D_XYZ* point,
        T3D_UV* coord, T3D_RGBUNION* color, T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes)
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
            to->z = view->scaleZ - view->nearZ * view->scaleZ * w;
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
