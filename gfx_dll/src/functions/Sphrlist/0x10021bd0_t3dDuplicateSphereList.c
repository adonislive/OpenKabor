/* 0x10021bd0 t3dDuplicateSphereList: a copy of a sphere list, without a tag and without an actor; the definition has one user more. A
   copy made while a world file is loaded with flags (Persistant) gets flag 0x10, with which _t3dFlushList 0x10022da0 leaves it
   alone. t3dDuplicatePolyhedron has the same code; the linker kept one copy. */
#include "Sphrlist.h"

extern unsigned int Persistant;                                            /* 0x102089c4 */

T3D_SPHERELISTINSTANCE* __cdecl t3dDuplicateSphereList(T3D_WORLD* world, T3D_SPHERELISTINSTANCE* original)   /* 0x10021bd0 */
{
    T3D_SPHERELISTINSTANCE* list = (T3D_SPHERELISTINSTANCE*)t3dAllocateMemory(sizeof(T3D_SPHERELISTINSTANCE));

    if (list) {
        *list = *original;
        list->tag = 0;
        list->flags = Persistant ? 0x10 : 0;
        list->actor = 0;
        if (_t3dAddItemToList(world, list)) {
            t3dFreeMemory(list);
            list = 0;
        } else
            list->definition->shareCount++;
    }
    return list;
}
