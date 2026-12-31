#include "EQ_Item.h"
#include "CBazaarWnd.h"


// 0x004079c5 CBazaarWnd_SelectBazaarSlotItem
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:825, (int, CTextureAnimation*)); ours: ProcessBazaarItemSelection(int, int).
// It selects bazaar slot itemSlotId - 7000 (0-79), its item and its price. Caller: CInvSlot::HandleLButtonUp 0x00421e48 on the
// bazaar window, which passes its TextureAnimation; the body doesn't use it.
void CBazaarWnd::SelectBazaarSlotItem(int itemSlotId, CTextureAnimation*)   // 0x004079c5
{
    int i = 0;
    SelectedSlot = itemSlotId;
    SelectedItem = (EQ_Item*)i;   // i: the function's zero
    if (itemSlotId < 7000)
        return;
    if (itemSlotId > 7080)
        return;
    int adj = itemSlotId + -7000;
    SelectedSlot = adj;
    if (adj < 0 || adj >= 80)
        goto set_invalid;
    {
        EQ_Item* ptr = Entries[adj].Item;
        SelectedItem = ptr;
        if (ptr == 0)
            goto set_invalid;
        Price = i;
        int targetId = (int)ptr->ID;
        while (i < 80) {
            if (Entries[i].ItemId == targetId)
                goto match_found;
            ++i;
        }
        goto post_loop;
    match_found:
        SelectedSlot = i;
        Price = Entries[i].Price;
        goto post_loop;
    }
set_invalid:
    SelectedSlot = -1;
    Price = i;
post_loop:
    UpdateButtons(); // 0x00407700
    UpdatePriceButtons(); // 0x004078ac
}
