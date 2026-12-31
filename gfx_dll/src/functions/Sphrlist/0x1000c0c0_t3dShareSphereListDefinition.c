/* 0x1000c0c0 t3dShareSphereListDefinition: one user more, so that t3dUndefineSphereList 0x10021a40 refuses to take the definition away.
   Gives 0. t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "Sphrlist.h"

int __cdecl t3dShareSphereListDefinition(SphereListDefinition* definition)   /* 0x1000c0c0 */
{
    definition->shareCount++;
    return 0;
}
