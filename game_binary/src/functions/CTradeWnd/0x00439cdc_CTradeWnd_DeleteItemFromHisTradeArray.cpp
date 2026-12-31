#include "CTradeWnd.h"
#include "EQ_Item.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"

// 0x00439cdc CTradeWnd_DeleteItemFromHisTradeArray

void CTradeWnd::DeleteItemFromHisTradeArray(int slot)
{
    EQ_Item** itemSlot;
    if (slot < 8) {
        itemSlot = &TradeArray[slot + 8];
    } else {
        int adjusted = slot - 0x1E;
        int slotInContainer = adjusted % 10;
        int containerIdx = adjusted / 10 + 8;
        // address-take of slotInContainer (int* slotPtr = &slotInContainer)
        // forces compiler to materialize the FIRST IDIV's remainder via MOV ESI,EDX
        // instead of CSE-deferring the modulo to a second IDIV's EDX.
        // Net: emits the canonical `% first / second` pattern with rem-save.
        int* slotPtr = &slotInContainer;
        if (containerIdx >= 0x10)
            goto done;
        EQ_Item* container = TradeArray[containerIdx];
        if (container == 0)
            goto done;
        if (container->Type != 1)
            goto done;
        itemSlot = &((EQ_Container*)container)->items[*slotPtr];
    }
    if (*itemSlot != 0) {
        ::operator delete(*itemSlot);  // 0x005c63b3
        *itemSlot = 0;
    }
done:
    SetHisReadyTrade(0); // 0x00439f24
}
