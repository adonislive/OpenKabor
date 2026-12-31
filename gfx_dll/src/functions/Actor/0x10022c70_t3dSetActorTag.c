/* 0x10022c70 t3dSetActorTag: gives the actor a copy of another tag, or none (0). When the old one was in the dictionary, it is taken out and the
   new one goes in, unless that is there already. Always gives 0: the errors it looks for would come from a world without a dictionary,
   and then no tag is in one, or from no memory, and then t3dAllocateMemory 0x10081140 ends the program. t3dSetSimpleSpriteTag has the
   same code; the linker kept one copy. */
#include "Actor.h"

#include <string.h>

int __cdecl t3dSetActorTag(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, const char* tag)   /* 0x10022c70 */
{
    int result = 0;
    int listed = actor->flags & 1;

    if (listed) {
        result = t3dRemoveEntryFromDictionary(world, actor->tag);
        if (result)
            goto done;
    }
    if (actor->tag)
        t3dFreeMemory(actor->tag);
    if (tag) {
        actor->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!actor->tag) {
            result = -1;
            goto done;
        }
        strcpy(actor->tag, tag);
        if (listed && !t3dGetPointerFromDictionary(world, tag)) {
            result = t3dAddEntryToDictionary(world, actor);
            if (result < 0)
                goto done;
        }
    } else {
        actor->tag = 0;
    }
    done:
    return result;
}
