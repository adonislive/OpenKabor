/* 0x10028760 s3dSetWorldSpecialAmbient: sets a world's specialAmbient, a color (blue in the lowest byte) that is added to constantAmbient
   (World.h). The game calls it (CDisplay::SetAmbientLight 0x004b234b). */
#include "World.h"

void __cdecl s3dSetWorldSpecialAmbient(T3D_WORLD* world, unsigned int* color)   /* 0x10028760 */
{
    *(unsigned int*)world->specialAmbient = *color;
}
