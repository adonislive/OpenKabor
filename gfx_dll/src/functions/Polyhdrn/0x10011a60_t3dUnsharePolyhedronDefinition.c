/* 0x10011a60 t3dUnsharePolyhedronDefinition: one user less. Gives 0. t3dUnshareCompositeSprite has the same code; the linker kept one
   copy. */
#include "Polyhdrn.h"

int __cdecl t3dUnsharePolyhedronDefinition(PolyhedronDefinition* definition)   /* 0x10011a60 */
{
    definition->shareCount--;
    return 0;
}
