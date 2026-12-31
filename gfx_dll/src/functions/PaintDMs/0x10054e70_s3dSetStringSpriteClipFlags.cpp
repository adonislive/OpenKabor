/* 0x10054e70 s3dSetStringSpriteClipFlags (named as in the PPC client, isNameTagVisible here before): 0 when a ball of the given radius
   at x, y, z (in the camera's directions) is wholly outside the view (before the near plane, past farZ, or outside a side); else 1,
   with the planes it crosses in context->clipFlags (1 and 2 below and above, 4 and 8 left and right, 0x10 near,
   0x20 far). For 0 clipFlags stays as it was. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int s3dSetStringSpriteClipFlags(T3D_RENDERCONTEXT* context, float x, float y, float z, float farZ, float radius)
{
    float back = z + radius;
    float front;
    float rr;
    float limit;
    float side;
    float d;
    int flags = 0;
    int visible = 1;

    if (back < context->nearZ)
        goto outside;
    front = z - radius;
    if (front > farZ)
        goto outside;
    rr = radius * radius;

    side = z * context->viewSlopeY;
    limit = rr * context->clipRadiusFactorY;
    d = side + y;
    if (d * d <= limit)
        flags |= 1;
    else if (d < 0.0f)
        goto outside;
    d = side - y;
    if (d * d <= limit)
        flags |= 2;
    else if (d < 0.0f)
        goto outside;

    side = z * context->viewSlopeX;
    limit = rr * context->clipRadiusFactorX;
    d = side + x;
    if (d * d <= limit)
        flags |= 4;
    else if (d < 0.0f)
        goto outside;
    d = side - x;
    if (d * d <= limit)
        flags |= 8;
    else {
        if (d >= 0.0f)
            goto tail;
        goto outside;
    }
tail:
    if (front <= context->nearZ)
        flags |= 0x10;
    if (back >= farZ)
        flags |= 0x20;
    context->clipFlags = flags;
    goto done;
outside:
    visible = 0;
done:
    return visible;
}
