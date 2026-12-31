/* 0x10021af0 t3dSetSphereListScaleFactor: sets a sphere list's own scale. Gives 0. t3dSetSphereListDefinitionBoundingRadius has the same
   code; the linker kept one copy. */
#include "Sphrlist.h"

int __cdecl t3dSetSphereListScaleFactor(T3D_SPHERELISTINSTANCE* list, float scale)   /* 0x10021af0 */
{
    list->scaleFactor = scale;
    return 0;
}
