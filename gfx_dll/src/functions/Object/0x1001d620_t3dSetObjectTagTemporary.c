/* 0x1001d620 t3dSetObjectTagTemporary: makes an object's tag temporary: the next t3dWorldRemoveTemporaryTags 0x10027ac0 takes it out of
   the dictionary and frees it. Gives 0, or -49858 for a type that has no tag and when the world's list of such objects can't grow because
   memory is short. The DLL's own mistake: once the list has grown, from 64 places to 81, it still counts as one of 64. So it never gets
   larger than 81, and from the 82nd object on the DLL writes past its end. Neither the DLL nor eqgame calls it. */
#include "Object.h"

int __cdecl t3dSetObjectTagTemporary(T3D_WORLD* world, T3D_OBJECT* object)   /* 0x1001d620 */
{
    unsigned int* flags;
    void** list;
    unsigned int room;
    int result = 0;

    switch (object->type) {
    EACH_TAGGED(flags = &object->flags; break;)
    default:
        result = -49858;
        goto done;
    }
    if (!(*flags & 6)) {
        if (world->numTemporaryTagObjects >= world->maxTemporaryTagObjects) {
            if (!world->temporaryTagObjects) {
                world->temporaryTagObjects = (void**)t3dAllocateMemory(0x40 * sizeof(void*));
                if (!world->temporaryTagObjects)
                    result = -49858;
                else
                    world->maxTemporaryTagObjects = 0x40;
            } else {
                room = world->maxTemporaryTagObjects / 4 + world->maxTemporaryTagObjects + 1;
                list = (void**)t3dReallocateMemory(world->temporaryTagObjects, room * sizeof(void*));
                if (!list)
                    result = -49858;
                if (!result) {
                    world->temporaryTagObjects = list;
                    world->maxTemporaryTagObjects = 0x40;        /* not room: the DLL's own mistake */
                }
            }
        }
        if (!result) {
            world->temporaryTagObjects[world->numTemporaryTagObjects] = object;
            world->numTemporaryTagObjects++;
        }
    }
    if (!result)
        *flags |= 6;
done:
    return result;
}
