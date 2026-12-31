#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x0079975c; // best guess: g_zoneWeatherType
// 0x004073a3 CBazaarWnd::BuildBazaarItemArray

#include "EQMisc.h"



#include "CBazaarWnd.h"
void CBazaarWnd::BuildBazaarItemArray()   // 0x004073a3
{
    int itemCount = 0;
    int hasTraderSatchel = 0;
    char msgBuf[256];

    if (g_pCharInfo == 0)
        return;

    int itemIndex;

    for (int i = 0; i < 8; i++) {
        EQ_Container* satchel = (EQ_Container*)(g_pCharInfo->Inventory[22 + i]);
        if (satchel != 0 && satchel->ID == 0x45eb) {
            hasTraderSatchel = 1;
            itemIndex = 0;
            if (satchel->Capacity > 0) {
                EQ_Item** itemPtrArray = &satchel->items[0];
                do {
                    EQ_Item* item = *itemPtrArray;
                    if (item != 0) {
                        if (item->NoDrop == 0) {
                            int canDrop = CanDrop(item, (int)(0));
                            if (canDrop == 0 || g_0x0079975c == 0)
                                goto skip;
                        }
                        AddEquipmentToBazaarArray(*itemPtrArray, itemCount, 0); // 0x004074c2
                        itemCount++;
                    }
                skip:
                    itemIndex++;
                    itemPtrArray++;
                } while (itemIndex < (int)satchel->Capacity);
            }
        }
    }

    if (itemCount != 0) {
        sprintf(msgBuf, "%d items were found in Trader Satchels.", itemCount);  // 0x005c5f6c; 0x005fbe98
        AddBazaarText((char*)((int)msgBuf), 10); // 0x00406cbd
        AddBazaarText((char*)((int)"Items with stored prices have been loaded from your INI file."), 10); // 0x00406cbd; 0x005fbe58
    }
    else {
        if (hasTraderSatchel)
            sprintf(msgBuf, "No items were found in your Trader Satchels.");  // 0x005c5f6c; 0x005fbe28
        else
            sprintf(msgBuf, "You must purchase a Trader Satchel before you can sell items.");  // 0x005c5f6c; 0x005fbde8
        AddBazaarText((char*)((int)msgBuf), 10); // 0x00406cbd
    }
}
