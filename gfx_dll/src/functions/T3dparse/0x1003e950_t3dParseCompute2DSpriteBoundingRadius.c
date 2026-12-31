/* 0x1003e950 _t3dParseCompute2DSpriteBoundingRadius (named as in the Mac and PPC clients, calculateDistanceBetweenPointAndLine here
   before): gives the radius of a ball around the origin that holds both pictures of a 2D sprite around center: the upright one, size[0] to
   each side (y) and size[1] up and down (z), and the one seen from the top or the bottom, size[0] to each side and depth ahead and back
   (x). The parser and _t3dReadBinaryWorldObject use it when the file gives no radius. */
#include <math.h>
#include "t3dParseBinaryRenderInfo.h"

#define SQUARE(a) ((a) * (a))

float __cdecl _t3dParseCompute2DSpriteBoundingRadius(const T3D_XYZ* center, const float* size, float depth)   /* 0x1003e950 */
{
    float x, y, z, other;

    x = SQUARE(center->x + depth);
    y = center->y + size[0];   /* a step of its own: it decides the order in which this sum and the next one are added */
    y = y * y;
    z = SQUARE(center->z + size[1]);
    other = SQUARE(center->x - depth);
    if (other > x)
        x = other;
    other = SQUARE(center->y - size[0]);
    if (other > y)
        y = other;
    other = SQUARE(center->z - size[1]);
    if (other > z)
        z = other;
    other = SQUARE(center->z);
    z += SQUARE(center->x);
    if (other + x > z)
        return (float)sqrt(other + x + y);
    return (float)sqrt(z + y);
}
