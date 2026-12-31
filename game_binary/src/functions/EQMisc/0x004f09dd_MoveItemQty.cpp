#include "EQ_Equipment.h"
#include "EQ_Item.h"
// 0x004f09dd MoveItemQty
#include <string.h>  // memcpy (the real C runtime header)
#include "EQMisc.h"


int __cdecl MoveItemQty(EQ_Equipment** ppSource, EQ_Equipment** ppDest, char qty, short*, void*)   // 0x004f09dd; the 4th: the slot's InventoryItemId / BagItemId entry (CMerchantWnd passes it; this body does not read it)
   // 2 unused trailing parameter(s): every caller passes 5 (cdecl, caller cleans up) -
{
    EQ_Equipment* sourceItem = *ppSource;
    EQ_Equipment* destinationItem = *ppDest;
    unsigned char* pDestStack;

    if (destinationItem == 0) {
        destinationItem = new EQ_Equipment;
        memcpy(destinationItem, sourceItem, 0x168);  // 0x005c6c50
        sourceItem->StackCount -= (char)sourceItem->MaxCharges * qty;
        pDestStack = &destinationItem->StackCount;
        *pDestStack = (char)destinationItem->MaxCharges * qty;
    } else {
        if (!IsStackable(sourceItem))   // 0x004f0bd4
            return 0;
        if (!IsStackable(destinationItem))   // 0x004f0bd4
            return 0;
        if (sourceItem->ID != destinationItem->ID)
            return 0;
        pDestStack = &destinationItem->StackCount;
        sourceItem->StackCount -= (char)sourceItem->MaxCharges * qty;
        *pDestStack += (char)destinationItem->MaxCharges * qty;
    }

    if (sourceItem->StackCount <= 0) {
        ::operator delete(sourceItem);
        sourceItem = 0;
    }
    unsigned char destQty = *pDestStack;
    do {
        if (destQty > 0) {
            *ppSource = sourceItem;
            *ppDest = destinationItem;
            return 1;
        }
        ::operator delete(destinationItem);
    } while (destQty > 0);
    return 0;
}
