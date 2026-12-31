/* 0x10021c40 t3dDestroyPolyhedron: takes a polyhedron out of the world and frees it; its definition has one user less. Not for a default
   instance, which t3dUndefinePolyhedron 0x1001ec60 frees. Gives 0. t3dDestroySphereList has the same code; the linker kept one copy. */
#include "Polyhdrn.h"

int __cdecl t3dDestroyPolyhedron(T3D_WORLD* world, T3D_POLYHEDRONINSTANCE* polyhedron)   /* 0x10021c40 */
{
    int result;

    polyhedron->definition->shareCount--;
    if (polyhedron->flags & 1)
        t3dRemoveEntryFromDictionary(world, polyhedron->tag);
    result = _t3dRemoveItemFromList(world, polyhedron);
    if (polyhedron->tag)
        t3dFreeMemory(polyhedron->tag);
    t3dFreeMemory(polyhedron);
    return result;
}
