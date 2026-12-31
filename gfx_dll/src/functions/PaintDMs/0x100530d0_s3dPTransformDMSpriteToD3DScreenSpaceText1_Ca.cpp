/* 0x100530d0 s3dPTransformDMSpriteToD3DScreenSpaceText1_Ca (named as in the PPC client, processVertexTransformWithTexture here
   before): as s3dPTransformDMSpriteToD3DScreenSpaceText1_C (0x10052f90), and the low three bytes of each screen vertex's specular
   color come from a second color array. Gives the place after the last one. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "Dmsprite.h"
extern "C" {
#include "RenderFunctions.h"
}

extern "C" D3DTLVERTEX2* s3dPTransformDMSpriteToD3DScreenSpaceText1_Ca(int count, int index, unsigned char* used,
        T3D_XYZ* point, S3D_PVERTEX2* coord, T3D_RGBUNION* color, T3D_RGBUNION* specular,
        T3D_D3DSCREENSPACECOEF* view, D3DTLVERTEX2* to, int* indexes)
{
    float w;
    int fog;

    for (; count; count--) {
        if (*used) {
            w = 1.0f / point->z;
            to->color = (view->alpha << 24) | (color->red.i << 16) | (color->green.i << 8) | color->blue.i;
            convertFloatToInt((point->z - view->fogStart) * view->fogScale, &fog);
            if (fog & 0x80000000)
                fog = 255;
            else if (fog & 0xffffff00)
                fog = 0;
            else
                fog = 255 - fog;
            to->specular = (fog << 24) | (specular->red.i << 16) | (specular->green.i << 8) | specular->blue.i;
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
        specular++;
        used++;
        indexes++;
    }
    return to;
}
