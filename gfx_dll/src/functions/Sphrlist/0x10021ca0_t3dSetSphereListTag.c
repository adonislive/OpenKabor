/* 0x10021ca0 t3dSetSphereListTag: gives a sphere list a copy of tag for its tag, or none for 0. Gives 0. The DLL's own mistake: for one
   that is in the dictionary, the dictionary is handed the new tag instead of the sphere list, so the sphere list is no longer found by
   any tag. It does no harm: only parCreateSphereList 0x1003e7f0 calls it, for a new sphere list that isn't in the dictionary yet.
   t3dSetPolyhedronTag has the same code; the linker kept one copy. */
#include "Sphrlist.h"

#include <string.h>

int __cdecl t3dSetSphereListTag(T3D_WORLD* world, T3D_SPHERELISTINSTANCE* list, const char* tag)   /* 0x10021ca0 */
{
    char* copy;
    int listed;

    if (tag) {
        copy = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!copy)
            return -49858;
    }
    listed = list->flags & 1;
    if (listed)
        t3dRemoveEntryFromDictionary(world, list->tag);
    if (list->tag)
        t3dFreeMemory(list->tag);
    if (tag) {
        list->tag = copy;
        strcpy(copy, tag);
        if (listed) {
            if (!t3dGetPointerFromDictionary(world, tag))
                t3dAddEntryToDictionary(world, list->tag);
        }
        return 0;
    }
    list->tag = 0;
    return 0;
}
