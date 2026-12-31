/* 0x1007afa0 s3dCulledPointLightSourceEffect_C (named as in the Mac and PPC clients, addPointLight here before): adds the light of a lamp to
   `count` colors (floats), as strong as each one's normal faces it, and weaker with the square of the distance, only where used[i] is not
   0. position, the places and the normals are in the same coordinates; light: the color it has at a distance of 1. */
#include "RenderFunctions.h"

void s3dCulledPointLightSourceEffect_C(T3D_XYZ* position, T3D_COLOR* light, T3D_XYZ* point, T3D_XYZ* normal,
        T3D_RGBUNION* color, int count, unsigned char* used)
{
    float px = position->x, py = position->y, pz = position->z;
    float red = light->red, green = light->green, blue = light->blue;
    float x, y, z, strength, inverse;

    for (; count; count--) {
        if (*used) {
            x = px - point->x;
            y = py - point->y;
            z = pz - point->z;
            strength = (x * normal->x) + (y * normal->y) + (z * normal->z);
            if (strength > 0.0f) {
                inverse = t3dFloatInvSqrt((x * x) + (y * y) + (z * z));
                strength *= inverse * inverse * inverse;
                color->red.f += strength * red;
                color->green.f += strength * green;
                color->blue.f += strength * blue;
            }
        }
        point++;
        normal++;
        color++;
        used++;
    }
}
