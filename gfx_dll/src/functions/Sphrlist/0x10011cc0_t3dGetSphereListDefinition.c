/* 0x10011cc0 t3dGetSphereListDefinition: the definition a sphere list was made from. t3dGetCompositeSpriteCurrentFrame has the same code;
   the linker kept one copy. */
#include "Sphrlist.h"

SphereListDefinition* __cdecl t3dGetSphereListDefinition(T3D_SPHERELISTINSTANCE* list)   /* 0x10011cc0 */
{
    return list->definition;
}
