/* 0x1000ce00 t3dAddObjectToActorRefSet: puts an object into the actor's reference set, unless it is in it. t3dDestroyActor 0x1000cb80 destroys
   the particle clouds in the set with the actor. Gives 0, or -49858 when t3dReallocateMemory 0x10081280 gets no memory for more room,
   which it is asked for from the sixth object on. The DLL's own mistake: the set is lost then, but its count stays, and the next call
   reads through a null pointer. */
#include "Actor.h"

int __cdecl t3dAddObjectToActorRefSet(T3D_ACTORINSTANCE* actor, void* object)   /* 0x1000ce00 */
{
    int result = 0;
    unsigned int i;
    unsigned int room;

    for (i = 0; i < actor->numRefObjects; i++)
        if (actor->refObjects[i] == object)
            return 0;
    if (actor->numRefObjects == actor->maxRefObjects) {
        if (!actor->refObjects) {
            room = 5;
            actor->refObjects = (void**)t3dAllocateMemory(5 * sizeof(void*));
        } else {
            room = actor->maxRefObjects + 5;
            actor->refObjects = (void**)t3dReallocateMemory(actor->refObjects, room * sizeof(void*));
        }
        if (!actor->refObjects)
            result = -49858;
        else
            actor->maxRefObjects = room;
    }
    if (result == 0) {
        actor->refObjects[actor->numRefObjects] = object;
        actor->numRefObjects++;
    }
    return result;
}
