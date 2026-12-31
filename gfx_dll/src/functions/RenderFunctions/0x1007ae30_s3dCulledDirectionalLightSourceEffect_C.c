/* 0x1007ae30 s3dCulledDirectionalLightSourceEffect_C (named as in the Mac and PPC clients, addDirectionalLight here before): adds the light
   that comes from one direction to `count` colors (floats), as strong as each one's normal faces it, only where used[i] is not 0.
   direction: the way the light goes, in the same coordinates as the normals. A color can go above 1.0; the conversion later cuts that off. */
#include "RenderFunctions.h"

void s3dCulledDirectionalLightSourceEffect_C(T3D_XYZ* direction, T3D_COLOR* light, T3D_XYZ* normal, T3D_RGBUNION* color, int count,
        unsigned char* used)
{
    float dx = direction->x, dy = direction->y, dz = direction->z;
    float red = light->red, green = light->green, blue = light->blue;
    float strength;

    for (; count; count--) {
        if (*used) {
            strength = -((normal->x * dx) + (normal->y * dy) + (normal->z * dz));
            if (strength > 0.0f) {
                color->red.f += strength * red;
                color->green.f += strength * green;
                color->blue.f += strength * blue;
            }
        }
        normal++;
        color++;
        used++;
    }
}
