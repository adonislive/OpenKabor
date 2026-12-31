/* 0x1000d200 t3dGetSphereListScaleFactor: a sphere list's own scale; the scale of its actor comes on top of it. t3dGetActorWorldY has the
   same code; the linker kept one copy. */
#include "Sphrlist.h"

float __cdecl t3dGetSphereListScaleFactor(T3D_SPHERELISTINSTANCE* list)   /* 0x1000d200 */
{
    return list->scaleFactor;
}
