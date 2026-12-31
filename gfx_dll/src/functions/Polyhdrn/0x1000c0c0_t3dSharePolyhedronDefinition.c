/* 0x1000c0c0 t3dSharePolyhedronDefinition: one user more, so that t3dUndefinePolyhedron 0x1001ec60 refuses to take the definition away.
   Gives 0. t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "Polyhdrn.h"

int __cdecl t3dSharePolyhedronDefinition(PolyhedronDefinition* definition)   /* 0x1000c0c0 */
{
    definition->shareCount++;
    return 0;
}
