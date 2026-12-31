/* 0x10021a40 t3dUndefineSphereList: takes a definition and its default instance out of the world and frees them. Gives 0, or -49858 while
   anything but the default instance uses it; nothing is changed then. */
#include "Sphrlist.h"

int __cdecl t3dUndefineSphereList(T3D_WORLD* world, SphereListDefinition* definition)   /* 0x10021a40 */
{
    T3D_SPHERELISTINSTANCE* list;
    int result;

    if (definition->shareCount != 1)
        return -49858;
    list = definition->defaultInstance;
    if (list->flags & 1)
        t3dRemoveEntryFromDictionary(world, list->tag);
    _t3dRemoveItemFromList(world, list);
    if (list->tag)
        t3dFreeMemory(list->tag);
    t3dFreeMemory(list);
    t3dFreeMemory(definition->centerList);
    t3dFreeMemory(definition->radiusList);
    if (definition->flags & 1)
        t3dRemoveEntryFromDictionary(world, definition->tag);
    result = _t3dRemoveItemFromList(world, definition);
    if (definition->tag)
        t3dFreeMemory(definition->tag);
    t3dFreeMemory(definition);
    return result;
}
