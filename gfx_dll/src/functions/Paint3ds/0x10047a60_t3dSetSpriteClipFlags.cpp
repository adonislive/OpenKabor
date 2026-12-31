/* 0x10047a60 _t3dSetSpriteClipFlags: is a ball of this radius at x, y, z in the world in the camera's view? Gives 0 when it is wholly
   outside one of the view's planes, else 1, with the planes it crosses in context->clipFlags: 1 below, 2 above, 4 left, 8 right, 0x10
   near, 0x20 far. For 0 clipFlags stays as it was. s3dSetStringSpriteClipFlags 0x10054e70 makes the same test for a place that is turned
   into the camera's directions already. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

int _t3dSetSpriteClipFlags(T3D_RENDERCONTEXT* context, float x, float y, float z, float radius)
{
    float eyeX, eyeY, eyeZ;
    float dx, dy, dz;
    float back;
    float front;
    float rr;
    float limit;
    float side;
    float d;
    int flags = 0;
    int visible = 1;

    dx = x + context->minusCameraX;
    dy = y + context->minusCameraY;
    dz = z + context->minusCameraZ;
    eyeZ = dx * context->worldToEye[0][2] + dy * context->worldToEye[1][2] + dz * context->worldToEye[2][2];
    back = eyeZ + radius;
    if (back < context->nearZ)
        goto outside;
    front = eyeZ - radius;
    if (front > context->farZ)
        goto outside;
    rr = radius * radius;

    eyeY = dx * context->worldToEye[0][1] + dy * context->worldToEye[1][1] + dz * context->worldToEye[2][1];
    side = eyeZ * context->viewSlopeY;
    limit = rr * context->clipRadiusFactorY;
    d = side + eyeY;
    if (d * d <= limit)
        flags |= 1;
    else if (d < 0.0f)
        goto outside;
    d = side - eyeY;
    if (d * d <= limit)
        flags |= 2;
    else if (d < 0.0f)
        goto outside;

    eyeX = dx * context->worldToEye[0][0] + dy * context->worldToEye[1][0] + dz * context->worldToEye[2][0];
    side = eyeZ * context->viewSlopeX;
    limit = rr * context->clipRadiusFactorX;
    d = side + eyeX;
    if (d * d <= limit)
        flags |= 4;
    else if (d < 0.0f)
        goto outside;
    d = side - eyeX;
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
    if (back >= context->farZ)
        flags |= 0x20;
    context->clipFlags = flags;
    goto done;
outside:
    visible = 0;
done:
    return visible;
}
