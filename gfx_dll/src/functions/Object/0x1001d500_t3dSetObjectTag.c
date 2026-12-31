/* 0x1001d500 t3dSetObjectTag: gives an object a copy of tag for its tag, or none for 0. If its old tag was in the dictionary, the new one
   goes in for it, unless an object with that tag is there already; then this one stays out. Gives 0, or -49858 for a type that has no
   tag, and for a dag (0x3b), whose tag is in another place. */
#include "Object.h"

int __cdecl t3dSetObjectTag(T3D_WORLD* world, T3D_OBJECT* object, const char* tag)   /* 0x1001d500 */
{
    char* copy;
    char** place;
    int listed;
    int result = 0;

    switch (object->type) {
    EACH_TAGGED(place = &object->tag; break;)
    default:
        result = -49858;
        break;
    }
    if (!result) {
        if (!tag)
            copy = 0;
        else {
            copy = (char*)t3dAllocateMemory(strlen(tag) + 1);
            if (!copy)
                result = -49858;
            else
                strcpy(copy, tag);
        }
        if (!result) {
            listed = object->flags & 1;
            if (listed)
                t3dRemoveEntryFromDictionary(world, *place);
            if (*place)
                t3dFreeMemory(*place);
            *place = copy;
            if (listed && copy) {
                if (!t3dGetPointerFromDictionary(world, copy))
                    t3dAddEntryToDictionary(world, object);
            }
        }
    }
    return result;
}
