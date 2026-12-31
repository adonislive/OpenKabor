/* 0x1001b540 _t3dAddItemToList: puts an object into the world's list for its type, at the first free place; the object keeps that number.
   A full list grows by a quarter. Others keep pointers into the list of bitmaps, so when that one is full (20000) the DLL reports an
   error and stops at DebugBreak. Gives 0, or -49858 for an unknown type. The DLL's own mistake: when there is no memory for
   the larger list it crashes. */
#include <windows.h>
#include "ItemList.h"

int __cdecl stfdebug(const char* format, ...);                                          /* 0x10080f60 */

int __cdecl _t3dAddItemToList(T3D_WORLD* world, T3D_OBJECT* item)   /* 0x1001b540 */
{
    unsigned int* listCount;
    unsigned int* listRoom;
    unsigned int* listFree;
    void*** list;
    unsigned int* place;
    unsigned int* end;
    unsigned int next;
    unsigned int* items;

    switch (item->type) {
#define LIST(type, countField, roomField, freeField, listField) \
    case type: \
        listCount = &world->countField; \
        listRoom = &world->roomField; \
        listFree = &world->freeField; \
        list = &world->listField; \
        break;
    EACH_LIST(LIST)
    default:
        return -49858;
    }
    if (*listFree == *listRoom) {
        if (item->type == 0x1b) {
            stfdebug("*ERROR*  AddItemToList:  Cannot expand BMInfo list without risking memory problemsTT!\n");
            DebugBreak();
        }
        *listRoom += *listRoom / 4;
        *list = (void**)t3dReallocateMemory(*list, *listRoom * sizeof(void*));
        place = (unsigned int*)*list + *listFree;
        end = (unsigned int*)*list + *listRoom;
        for (next = *listFree + 1; place < end; next++, place++)
            *place = next;
    }
    items = (unsigned int*)*list;
    next = items[*listFree];
    item->numberOrTag = (char*)*listFree;
    items[*listFree] = (unsigned int)item;
    *listFree = next;
    (*listCount)++;
    return 0;
}
