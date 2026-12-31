/* 0x10046a00 _t3dCalculateVertexIntensityTorchGouraud2RGB: as _t3dCalculateVertexIntensityTorchGouraud1RGB 0x10046850, but each corner has
   a normal of its own, in the world's space. Always gives 1. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "LightRGB.h"

int _t3dCalculateVertexIntensityTorchGouraud2RGB(T3D_RENDERCONTEXT* context, T3DPoint* points, int count)
{
    float x, y, z, distanceSquared, light;
    float red = context->torchRed, green = context->torchGreen, blue = context->torchBlue;
    float toX0 = context->worldToClipX[0], toX1 = context->worldToClipX[1], toX2 = context->worldToClipX[2];
    float toY0 = context->worldToClipY[0], toY1 = context->worldToClipY[1], toY2 = context->worldToClipY[2];
    float toZ0 = context->worldToEye[0][2], toZ1 = context->worldToEye[1][2], toZ2 = context->worldToEye[2][2];
    float nx, ny, nz;
    T3DPoint* point;
    T3DPoint* end;

    for (point = points, end = points + count; point < end; point++) {
        x = point->x;
        y = point->y;
        z = point->z;
        distanceSquared = x * x + y * y + z * z;
        if (distanceSquared <= 0.000061035163f)      /* it lies on the torch and has no direction */
            light = 0.0f;
        else {
            nx = point->normal.x;
            ny = point->normal.y;
            nz = point->normal.z;
            light = -(t3dFloatInvSqrt(distanceSquared) * ((nx * toX0 + ny * toX1 + nz * toX2) * x + (nx * toY0 + ny * toY1 + nz * toY2) * y
                + (nx * toZ0 + ny * toZ1 + nz * toZ2) * z));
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
