#include "CMerchantWnd.h"

// 0x00426ee0 CMerchantWnd_Init
// MMOBUGS's list's name only (EQClasses.h:2888, void Init(void), private); Mac and PPC have no such name. Ours:
// ResetMerchantWindow. It clears NextCheckTime and SelectedSlot, sets InventoryItemSlot to -1, blanks the selected
// item's icon (SetCurCell 0x00596430), then sets the Buy and Sell buttons (UpdateBuySellButtons 0x004275ad).
// Caller: Activate 0x00426f18, first thing.
#include "CTextureAnimation.h"
#include "CButtonWnd.h"
void CMerchantWnd::Init()   // 0x00426ee0
{
    CButtonWnd* slot = SelectedItem;
    NextCheckTime = 0;
    InventoryItemSlot = -1;
    SelectedSlot = 0;
    if (slot) {
        slot->ButtonTemplate.NormalDecal->SetCurCell(-1); // 0x00596430
    }
    UpdateBuySellButtons(); // 0x004275ad
}
