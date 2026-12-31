extern int g_0x007f949c; // best guess: EQ_POINTER_GROUND_SPAWN_INFO, pinstEQItemList

// 0x004eeee3 EQItemList_is_item_actor
#include "EQItemList.h"
int* EQItemList::is_item_actor(int actorId)   // 0x004eeee3
{
    int* node = (int*)g_pEQItemList;   // 0x007f949c
    while (node) {
        if (*(int*)((char*)node + 0x14) == actorId)
            return node;
        node = (int*)*(int*)((char*)node + 4);
    }
    return 0;
}
