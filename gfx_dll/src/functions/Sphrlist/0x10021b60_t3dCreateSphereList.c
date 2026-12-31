/* 0x10021b60 t3dCreateSphereList: a new sphere list, a copy of the definition's default instance, without a tag and without an actor. The
   definition has one user more. */
#include "Sphrlist.h"

T3D_SPHERELISTINSTANCE* __cdecl t3dCreateSphereList(T3D_WORLD* world, SphereListDefinition* definition)   /* 0x10021b60 */
{
    T3D_SPHERELISTINSTANCE* list = (T3D_SPHERELISTINSTANCE*)t3dAllocateMemory(sizeof(T3D_SPHERELISTINSTANCE));

    if (list) {
        *list = *definition->defaultInstance;
        list->tag = 0;
        list->flags = 0;
        list->actor = 0;
        if (_t3dAddItemToList(world, list)) {
            t3dFreeMemory(list);
            list = 0;
        } else
            list->definition->shareCount++;
    }
    return list;
}
