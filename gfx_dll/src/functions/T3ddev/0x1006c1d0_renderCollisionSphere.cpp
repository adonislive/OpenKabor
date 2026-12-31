/* 0x1006c1d0 renderCollisionSphere (our name): draws a see-through ball of 20 triangles. Gives 0. The DLL's own mistakes: it makes the points red,
   but t3dDeferPolygon 0x10066740 keeps the points' colors only with 0x40000000 in the render method, which is not in this one; it gives them
   the full light instead, so the ball is white. And the T3D_RENDERINFO it hands in (buffer) is never filled in, so how the ball looks
   also depends on what was in that memory. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int renderCollisionSphere(void* world, T3D_RENDERCONTEXT* context, T3D_XYZ* center, float radius)
{
    char buffer[0x50];
    int i, k;

    _t3dSetSpriteClipFlags(context, center->x, center->y, center->z, radius);
    for (i = 0; i < 20; i++) {
        T3DPoint* point = context->clipVertWorld;
        T3DPoint* turned = context->clipVertA;

        for (k = 0; k < 3; k++) {
            float x, y, z;

            point->x = radius * sphere_points[sphere_triangles[i][k]][0] + center->x;
            point->y = radius * sphere_points[sphere_triangles[i][k]][1] + center->y;
            point->z = radius * sphere_points[sphere_triangles[i][k]][2] + center->z;
            x = context->minusCameraX + point->x;
            y = point->y + context->minusCameraY;
            z = point->z + context->minusCameraZ;
            turned->x = x * context->worldToClipX[0] + z * context->worldToClipX[2] + y * context->worldToClipX[1];
            turned->y = x * context->worldToClipY[0] + z * context->worldToClipY[2] + y * context->worldToClipY[1];
            turned->z = x * context->worldToEye[0][2] + z * context->worldToEye[2][2] + y * context->worldToEye[1][2];
            turned->r = 255;
            turned->g = 0;
            turned->b = 0;
            point++;
            turned++;
        }
        context->normal.x = 0;
        context->normal.y = 0;
        context->normal.z = 0;
        t3dDeferPolygon(context, NULL, 3, (T3D_RENDERINFO*)buffer, 0x10C0007);  /* see-through, 12 sixteenths, full light (Renderinfo.h) */
    }
    context->clipFlags = context->regionClipFlags;
    return 0;
}
