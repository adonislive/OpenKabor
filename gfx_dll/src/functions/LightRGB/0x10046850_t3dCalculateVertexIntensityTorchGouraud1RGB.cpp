/* 0x10046850 _t3dCalculateVertexIntensityTorchGouraud1RGB: adds the light of the torch the player carries to the corners of a polygon, which
   are in the eye's space: the less, the farther a corner is and the more the polygon turns away. One normal for all corners, in the
   world's space. Always gives 1. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "LightRGB.h"

int _t3dCalculateVertexIntensityTorchGouraud1RGB(T3D_RENDERCONTEXT* context, T3DPoint* points, int count, T3D_XYZ* normal)
{
    float x, y, z, distanceSquared, light;
    float red = context->torchRed, green = context->torchGreen, blue = context->torchBlue;
    float eyeX, eyeY, eyeZ;
    T3DPoint* point;
    T3DPoint* end;

    x = normal->x;
    y = normal->y;
    z = normal->z;
    eyeX = x * context->worldToClipX[0] + y * context->worldToClipX[1] + z * context->worldToClipX[2];
    eyeY = x * context->worldToClipY[0] + y * context->worldToClipY[1] + z * context->worldToClipY[2];
    eyeZ = x * context->worldToEye[0][2] + y * context->worldToEye[1][2] + z * context->worldToEye[2][2];

    for (point = points, end = points + count; point < end; point++) {
        x = point->x;
        y = point->y;
        z = point->z;
        distanceSquared = x * x + y * y + z * z;
        if (distanceSquared <= 0.000061035163f)      /* it lies on the torch and has no direction */
            light = 0.0f;
        else {
            light = -(t3dFloatInvSqrt(distanceSquared) * (eyeX * x + eyeY * y + eyeZ * z));
            if (light < 0.0f)
                continue;
        }
        light = light / (distanceSquared + 1.0f);
        point->r += (int)(light * red * 255.0f);
        point->g += (int)(light * green * 255.0f);
        point->b += (int)(light * blue * 255.0f);
    }
    return 1;
}
