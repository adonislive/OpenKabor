/* 0x1001d740 t3dSetObjectEntryTemporary: makes an object's entry in the dictionary temporary: the next t3dWorldRemoveTemporaryTags
   0x10027ac0 takes it out, but the object keeps its tag. Gives the same as t3dSetObjectTagTemporary 0x1001d620, uses the same list and
   has the same mistake with more than 81 objects. Neither the DLL nor eqgame calls it. */
#include "Object.h"

int __cdecl t3dSetObjectEntryTemporary(T3D_WORLD* world, T3D_OBJECT* object)   /* 0x1001d740 */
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
        *flags |= 2;
done:
    return result;
}
