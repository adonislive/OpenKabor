/* 0x1001ae50 _t3dCreateList: makes the world's list for one type of object, with this much room; every place is free and holds the number
   of the next. Gives 0, or 5 when the world has this list already. 3 would be for no memory, but t3dAllocateMemory 0x10081140 never gives
   0 for less than 100 MB. An unknown type is not caught, the DLL's own mistake: the four pointers are not set then. */
#include "ItemList.h"

int __cdecl _t3dCreateList(T3D_WORLD* world, int type, unsigned int room)   /* 0x1001ae50 */
{
    unsigned int* listCount;
    unsigned int* listRoom;
    unsigned int* listFree;
    void*** list;
    unsigned int* place;
    unsigned int i;
    int result = 0;

    switch (type) {
#define LIST(type, countField, roomField, freeField, listField) \
    case type: \
        listCount = &world->countField; \
        listRoom = &world->roomField; \
        listFree = &world->freeField; \
        list = &world->listField; \
        break;
    EACH_LIST(LIST)
    }
    if (*list) {
        result = 5;
        goto done;
    }
    place = (unsigned int*)t3dAllocateMemory(room * sizeof(void*));
    *list = (void**)place;
    if (!place) {
        result = 3;
        goto done;
    }
    for (i = 0; i < room; i++)
        *place++ = i + 1;
    *listRoom = room;
    *listCount = 0;
    *listFree = 0;
done:
    return result;
}
