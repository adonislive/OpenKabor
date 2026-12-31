#include "CMerchantWnd.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CButtonWnd.h"
// 0x00427614 CMerchantWnd::SelectBuySellSlot [test t29]
// t28 (view lever, byte_diffs=1) + entry guard != 0 -> > 0u to force the UNSIGNED
// skip (JBE 76) instead of the equality skip (JZ 74) at +0x00ea.

struct BagSub { int bag; int sub; };

static __inline BagSub unpackSlot(int packed)
{
    BagSub bs;
    bs.bag = packed / 10;
    bs.sub = packed % 10;
    return bs;
}

struct MView {                 // CMerchantWnd from +0x280, for one re-read (see SelectBuySellSlot)
    float MerchantGreed;       // +0x280
    int   InventoryItemSlot;   // +0x284
};


#pragma optimize("y", off)
void CMerchantWnd::SelectBuySellSlot(int slotId, CTextureAnimation* anim)   // 0x00427614
{
    MView* m = (MView*)&MerchantGreed;   // InventoryItemSlot re-read through this view on purpose (measured): reading InventoryItemSlot directly keeps its address in a register and changes the code

    SelectedSlot = 0;
    InventoryItemSlot = slotId;
    UpdateBuySellButtons(); // 0x004275ad
    CButtonWnd* wnd = SelectedItem;
    if (wnd != 0)
        wnd->ButtonTemplate.NormalDecal = anim;

    int slot = m->InventoryItemSlot;

    if (slot >= 6000 && slot < 6080) {
        EQ_Item** ptr = &Items[slot - 6000];
        EQ_Container* sub = (EQ_Container*)*ptr;
        SelectedSlot = ptr;
        DisplayBuyOrSellPrice(1, sub); // 0x00427735
        return;
    }

    EQPlayer* merch = g_pMerchant;
    if (merch != 0 && (char)(merch)->Type == 0) return;

    EQ_Item** ptr;
    if (slot < 0x1e) {
        EQ_PC* ci = g_pCharInfo;
        ptr = &ci->Inventory[slot];
    } else {
        if (slot > 0x14a) return;
        BagSub bs = unpackSlot(slot - 0x1e);
        EQ_Item* item = g_pCharInfo->Inventory[bs.bag];
        if (item == 0) return;
        if (item->Type != 1) return;
        ptr = &((EQ_Container*)item)->items[bs.sub];
    }

    EQ_Container* sub = (EQ_Container*)*ptr;
    SelectedSlot = ptr;
    if (sub == 0) return;

    if (sub->Type == 1) {
        slotId = 0;
        if (sub->Capacity > 0u) {
            EQ_Item** lp = &sub->items[0];
            do {
                DisplayBuyOrSellPrice(0, *lp); // 0x00427735
                ++slotId;
                ++lp;
            } while (slotId < sub->Capacity);
        }
    }

    DisplayBuyOrSellPrice(0, sub); // 0x00427735
}
#pragma optimize("", on)
