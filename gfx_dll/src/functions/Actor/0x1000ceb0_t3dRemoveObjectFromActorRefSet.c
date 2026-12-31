/* 0x1000ceb0 t3dRemoveObjectFromActorRefSet: takes an object out of the actor's reference set; the object itself stays as it is. Gives 0, or
   -49858 when it is not in the set. */
#include "Actor.h"

int __cdecl t3dRemoveObjectFromActorRefSet(T3D_ACTORINSTANCE* actor, void* object)   /* 0x1000ceb0 */
{
    unsigned int i;

    for (i = 0; i < actor->numRefObjects; i++) {
        if (actor->refObjects[i] == object) {
            if (i != actor->numRefObjects - 1)
                memcpy(&actor->refObjects[i], &actor->refObjects[i + 1], (actor->numRefObjects - i - 1) * sizeof(void*));
            actor->numRefObjects--;
            return 0;
        }
    }
    return -49858;
}
