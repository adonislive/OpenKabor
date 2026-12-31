/* 0x10021af0 t3dSetPolyhedronScaleFactor: sets a polyhedron's own scale. Gives 0. t3dSetSphereListDefinitionBoundingRadius has the same
   code; the linker kept one copy. */
#include "Polyhdrn.h"

int __cdecl t3dSetPolyhedronScaleFactor(T3D_POLYHEDRONINSTANCE* polyhedron, float scale)   /* 0x10021af0 */
{
    polyhedron->scaleFactor = scale;
    return 0;
}
