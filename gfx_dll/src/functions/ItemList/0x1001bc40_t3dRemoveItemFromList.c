/* 0x1001bc40 _t3dRemoveItemFromList: takes an object out of the world's list for its type; its place is the next one to be given away. An
   object with a temporary tag or entry leaves the list of those too. The object itself is not freed. Gives 0, or -49858 for an unknown
   type. */
#include "ItemList.h"

int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, T3D_OBJECT* item)   /* 0x1001bc40 */
{
    unsigned int* listCount;
    unsigned int* listFree;
    void** list;
    void** entry;
    void** last;
    int place;
    unsigned int flags;

    switch (item->type) {
#define LIST(type, countField, roomField, freeField, listField) \
    case type: \
        listCount = &world->countField; \
        listFree = &world->freeField; \
        list = world->listField; \
        place = (int)item->numberOrTag; \
        flags = item->flags; \
        break;
    EACH_LIST(LIST)
    default:
        return -49858;
    }
    if (flags & 6) {                        /* 2, 4: its entry in the dictionary or its tag is temporary */
        if (world->temporaryTagObjects) {
            last = world->temporaryTagObjects + world->numTemporaryTagObjects - 1;
            for (entry = world->temporaryTagObjects; entry <= last; entry++) {
                if (*entry == item) {
                    *entry = *last;
                    world->numTemporaryTagObjects--;
                    break;
                }
            }
        }
    }
    list[place] = (void*)*listFree;
    *listFree = place;
    (*listCount)--;
    return 0;
}
