/* 0x10011a60 t3dUnshareSphereListDefinition: one user less. Gives 0. t3dUnshareCompositeSprite has the same code; the linker kept one
   copy. */
#include "Sphrlist.h"

int __cdecl t3dUnshareSphereListDefinition(SphereListDefinition* definition)   /* 0x10011a60 */
{
    definition->shareCount--;
    return 0;
}
