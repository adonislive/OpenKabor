/* 0x100216e0 s3dSetStringSpriteYonClip: with on, the text is not drawn farther away than `distance`; without, the view's own far limit
   holds. Always 0. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" int s3dSetStringSpriteYonClip(S3D_STRINGSPRITE* sprite, int on, float distance)   /* 0x100216e0 */
{
    sprite->bYonClip = on;
    sprite->yonClipDistance = distance;
    return 0;
}
