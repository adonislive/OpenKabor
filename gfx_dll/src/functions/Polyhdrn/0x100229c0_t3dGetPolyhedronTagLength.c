/* 0x100229c0 t3dGetPolyhedronTagLength: how many letters a polyhedron's tag has, 0 without a tag. t3dGetSimpleSpriteDefinitionTagLength
   has the same code; the linker kept one copy. */
#include "Polyhdrn.h"

#include <string.h>

unsigned int __cdecl t3dGetPolyhedronTagLength(T3D_POLYHEDRONINSTANCE* polyhedron)   /* 0x100229c0 */
{
    if (!polyhedron->tag)
        return 0;
    return strlen(polyhedron->tag);
}
