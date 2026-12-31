/* 0x1000c0c0 t3dShareActorDefinition: counts one user more for the definition. Gives 0. The DLL exports the same code under the share names
   of twelve other types. */
#include "Actor.h"

int __cdecl t3dShareActorDefinition(T3D_ACTORDEFINITION* definition)   /* 0x1000c0c0 */
{
    definition->shareCount++;
    return 0;
}
