/* 0x10021ca0 t3dSetPolyhedronTag: gives a polyhedron a copy of tag for its tag, or none for 0. Gives 0. It has the same mistake as
   t3dSetSphereListTag: one that is in the dictionary is lost from it. Nothing in the DLL puts a polyhedron itself there.
   t3dSetSphereListTag has the same code; the linker kept one copy. */
#include "Polyhdrn.h"

#include <string.h>

int __cdecl t3dSetPolyhedronTag(T3D_WORLD* world, T3D_POLYHEDRONINSTANCE* polyhedron, const char* tag)   /* 0x10021ca0 */
{
    char* copy;
    int listed;

    if (tag) {
        copy = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!copy)
            return -49858;
    }
    listed = polyhedron->flags & 1;
    if (listed)
        t3dRemoveEntryFromDictionary(world, polyhedron->tag);
    if (polyhedron->tag)
        t3dFreeMemory(polyhedron->tag);
    if (tag) {
        polyhedron->tag = copy;
        strcpy(copy, tag);
        if (listed) {
            if (!t3dGetPointerFromDictionary(world, tag))
                t3dAddEntryToDictionary(world, polyhedron->tag);
        }
        return 0;
    }
    polyhedron->tag = 0;
    return 0;
}
