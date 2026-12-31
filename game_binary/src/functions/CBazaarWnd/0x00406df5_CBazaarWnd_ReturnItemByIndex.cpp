#include "EQ_Item.h"
#include "EQ_Container.h"
// 0x00406df5 CBazaarWnd_ReturnItemByIndex
// 121B, uses EBP frame (/Oy-), 1 stack arg (int itemId, compared with the item's ID as a signed short)
// UNSURE NAME: PPC's and MMOBUGS's list's name (EQClasses.h: EQ_Item* CBazaarWnd::ReturnItemByIndex(int)), the one name
// left in CBazaarWnd's lists that returns an item from one int. Why unsure: this body matches by item ID, and the name
// says index. Ours: FindItemInBazaarBag (defined until as CBazaarSearchWnd_FindItemInBazaarBag, an extern "C"
// __stdcall function). It searches bags 22-29 for the trader's satchel (ID 0x45eb) and returns the item whose ID
// matches. eqgame calls it with this in ECX (CBazaarWnd::HandleTraderMsg 0x00406f95), so it is a CBazaarWnd member;
// the body does not use this.


#include "EQ_PC.h"
#include "CBazaarWnd.h"

#pragma optimize("y", off)

EQ_Item* CBazaarWnd::ReturnItemByIndex(int itemId)   // 0x00406df5
{
    EQ_PC* g = g_pCharInfo;
    if (!g) return 0;
    int i = 0x16;
    EQ_Item** bagArr = &g->Inventory[22];
        while (i < 0x1e) {
        EQ_Container* bag = (EQ_Container*)*bagArr;
        if (bag != 0 && bag->ID == (short)0x45eb) {   // item 0x45eb: the bag the bazaar search looks in
            int count = bag->Capacity;
            int j = 0;
            if (count > 0) {
                EQ_Item** it = &bag->items[0];
                do {
                    EQ_Item* item = *it;
                    if (item != 0) {
                        if ((signed short)item->ID == itemId) {
                            return bag->items[j];
                        }
                    }
                    ++j;
                    ++it;
                } while (j < count);
            }
        }
        ++i;
        ++bagArr;
    }
    return 0;
}
