extern int g_0x007f949c; // best guess: EQ_POINTER_GROUND_SPAWN_INFO, pinstEQItemList

// 0x004eeec7 EQItemList_get_item (Mac's and PPC's EQItemList::get_item(long), their type too; ours was get_item_or_EQ_Bag_AutoHelp(int). It walks the item list from g_pEQItemList for the item whose +0x0C is the id)

#include "EQItemList.h"
int EQItemList::get_item(long param)   // 0x004eeec7
{
    int result = g_pEQItemList;   // 0x007f949c
    while (result != 0) {
        if (*(int*)(result + 0xc) == param)
            return result;
        result = *(int*)(result + 4);
    }
    return 0;
}
