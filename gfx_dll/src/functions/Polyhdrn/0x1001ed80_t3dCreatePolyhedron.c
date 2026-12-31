/* 0x1001ed80 t3dCreatePolyhedron: a new polyhedron, a copy of the definition's default instance, without a tag. The definition has one
   user more. */
#include "Polyhdrn.h"

T3D_POLYHEDRONINSTANCE* __cdecl t3dCreatePolyhedron(T3D_WORLD* world, PolyhedronDefinition* definition)   /* 0x1001ed80 */
{
    T3D_POLYHEDRONINSTANCE* polyhedron = (T3D_POLYHEDRONINSTANCE*)t3dAllocateMemory(sizeof(T3D_POLYHEDRONINSTANCE));

    if (polyhedron) {
        *polyhedron = *definition->defaultInstance;
        polyhedron->tag = 0;
        polyhedron->flags = 0;
        polyhedron->shareCount = 0;
        if (_t3dAddItemToList(world, polyhedron)) {
            t3dFreeMemory(polyhedron);
            polyhedron = 0;
        } else
            polyhedron->definition->shareCount++;
    }
    return polyhedron;
}
