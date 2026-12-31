/* 0x1007aee0 s3dCulledScaledDirectionalLightSourceEffect_C (named as in the Mac and PPC clients, addDirectionalLightScaled here before): the
   same as s3dCulledDirectionalLightSourceEffect_C 0x1007ae30, but each vertex gets only a part of the light: the fourth byte of its own color
   in `scale`, divided by 256. */
#include "RenderFunctions.h"
#include "T3dglob.h"

void s3dCulledScaledDirectionalLightSourceEffect_C(T3D_XYZ* direction, T3D_COLOR* light, T3D_XYZ* normal, unsigned char (*scale)[4],
        T3D_RGBUNION* color, int count, unsigned char* used)
{
    float dx = direction->x, dy = direction->y, dz = direction->z;
    float red = light->red, green = light->green, blue = light->blue;
    float strength;

    for (; count; count--) {
        if (*used) {
            strength = -((normal->x * dx) + (normal->y * dy) + (normal->z * dz));
            if (strength > 0.0f) {
                strength *= _t3dgGlobals.colorToFloat[(*scale)[3]];
                color->red.f += strength * red;
                color->green.f += strength * green;
                color->blue.f += strength * blue;
            }
        }
        normal++;
        color++;
        scale++;
        used++;
    }
}
