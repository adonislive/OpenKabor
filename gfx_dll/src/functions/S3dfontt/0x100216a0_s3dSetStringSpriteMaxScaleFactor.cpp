/* 0x100216a0 s3dSetStringSpriteMaxScaleFactor: from a distance of 1 / factor on inwards the text gets no larger on the screen when one comes
   nearer. Always 0.
   The DLL's own mistake: `on` is noted, but nothing looks at it. Only a factor of 0 switches the limit off. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" int s3dSetStringSpriteMaxScaleFactor(S3D_STRINGSPRITE* sprite, int on, float factor)   /* 0x100216a0 */
{
    sprite->bMaxScaleFactor = on;
    sprite->maxScaleFactor = factor;
    if (factor != 0.0f)
        sprite->invMaxScaleFactor = 1.0f / factor;
    else
        sprite->invMaxScaleFactor = 0.0f;
    return 0;
}
