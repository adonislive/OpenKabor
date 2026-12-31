/* 0x10021bd0 t3dDuplicatePolyhedron: a copy of a polyhedron, without a tag; the definition has one user more. A copy made while a world
   file is loaded with flags (Persistant) gets flag 0x10, with which _t3dFlushList 0x10022da0 leaves it alone.
   t3dDuplicateSphereList has the same code; the linker kept one copy. */
#include "Polyhdrn.h"

extern unsigned int Persistant;                                            /* 0x102089c4 */

T3D_POLYHEDRONINSTANCE* __cdecl t3dDuplicatePolyhedron(T3D_WORLD* world, T3D_POLYHEDRONINSTANCE* original)   /* 0x10021bd0 */
{
    T3D_POLYHEDRONINSTANCE* polyhedron = (T3D_POLYHEDRONINSTANCE*)t3dAllocateMemory(sizeof(T3D_POLYHEDRONINSTANCE));

    if (polyhedron) {
        *polyhedron = *original;
        polyhedron->tag = 0;
        polyhedron->flags = Persistant ? 0x10 : 0;
        polyhedron->shareCount = 0;
        if (_t3dAddItemToList(world, polyhedron)) {
            t3dFreeMemory(polyhedron);
            polyhedron = 0;
        } else
            polyhedron->definition->shareCount++;
    }
    return polyhedron;
}
