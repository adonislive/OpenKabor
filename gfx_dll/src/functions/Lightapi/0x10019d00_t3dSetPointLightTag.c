/* 0x10019d00 t3dSetPointLightTag: gives a point light another tag (name), or none (0); one that was in the dictionary goes in again under
   the new tag, unless that is taken. Gives 0. t3dSetLightTag has the same code; the linker kept one copy. */
#include "Lightapi.h"

#include <string.h>

int __cdecl t3dSetPointLightTag(T3D_WORLD* world, T3D_POINTLIGHT* light, const char* tag)   /* 0x10019d00 */
{
    char* copy;
    int listed;

    if (tag) {
        copy = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!copy)
            return -49858;
    }
    listed = light->flags & 1;
    if (listed)
        t3dRemoveEntryFromDictionary(world, light->tag);
    if (light->tag)
        t3dFreeMemory(light->tag);
    if (tag) {
        light->tag = copy;
        strcpy(copy, tag);
        if (listed) {
            if (!t3dGetPointerFromDictionary(world, tag))
                t3dAddEntryToDictionary(world, light);
        }
        return 0;
    }
    light->tag = 0;
    return 0;
}
