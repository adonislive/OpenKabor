/* 0x10011cc0 t3dGetPolyhedronDefinition: the definition a polyhedron was made from. t3dGetCompositeSpriteCurrentFrame has the same code;
   the linker kept one copy. */
#include "Polyhdrn.h"

PolyhedronDefinition* __cdecl t3dGetPolyhedronDefinition(T3D_POLYHEDRONINSTANCE* polyhedron)   /* 0x10011cc0 */
{
    return polyhedron->definition;
}
