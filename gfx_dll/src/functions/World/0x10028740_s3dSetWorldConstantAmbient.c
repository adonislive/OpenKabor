/* 0x10028740 s3dSetWorldConstantAmbient: sets a world's constantAmbient, a color (blue in the lowest byte), from which the light on the
   points of its DM sprites starts (World.h). The loader calls it for a world file's fragment of type 0x35. */
#include "World.h"

void __cdecl s3dSetWorldConstantAmbient(T3D_WORLD* world, unsigned int* color)   /* 0x10028740 */
{
    *(unsigned int*)world->constantAmbient = *color;
}
