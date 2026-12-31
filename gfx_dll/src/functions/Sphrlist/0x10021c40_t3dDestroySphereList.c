/* 0x10021c40 t3dDestroySphereList: takes a sphere list out of the world and frees it; its definition has one user less. Not for a default
   instance, which t3dUndefineSphereList 0x10021a40 frees. Gives 0. t3dDestroyPolyhedron has the same code; the linker kept one copy. */
#include "Sphrlist.h"

int __cdecl t3dDestroySphereList(T3D_WORLD* world, T3D_SPHERELISTINSTANCE* list)   /* 0x10021c40 */
{
    int result;

    list->definition->shareCount--;
    if (list->flags & 1)
        t3dRemoveEntryFromDictionary(world, list->tag);
    result = _t3dRemoveItemFromList(world, list);
    if (list->tag)
        t3dFreeMemory(list->tag);
    t3dFreeMemory(list);
    return result;
}
