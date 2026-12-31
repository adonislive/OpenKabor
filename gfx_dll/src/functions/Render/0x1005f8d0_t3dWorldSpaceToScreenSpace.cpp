// 0x1005f8d0 t3dWorldSpaceToScreenSpace: the place on the screen of a point in the world. Gives 0, -49858 when the point is not
// beyond the near plane.
// COMPILE_FLAGS: /O2
#include "Render.h"

extern "C" int t3dWorldSpaceToScreenSpace(T3D_RENDERCONTEXT* context, T3D_XYZ* world, float* screenX, float* screenY)
{
    float x, y, z, scale;
    int result;
    T3D_XYZ eye;

    x = context->minusCameraX + world->x;
    y = context->minusCameraY + world->y;
    z = context->minusCameraZ + world->z;
    eye.x = x * context->worldToScreenX[0] + y * context->worldToScreenX[1] + z * context->worldToScreenX[2];
    eye.y = x * context->worldToScreenY[0] + y * context->worldToScreenY[1] + z * context->worldToScreenY[2];
    eye.z = x * context->worldToEye[0][2] + y * context->worldToEye[1][2] + z * context->worldToEye[2][2];
    if (eye.z > context->nearZ) {
        scale = 1.0f / eye.z;
        result = 0;                     /* before the stores, as the DLL sets eax */
        *screenX = scale * eye.x + context->scaleX;
        *screenY = context->scaleY - scale * eye.y;
    } else
        result = -49858;
    return result;
}
