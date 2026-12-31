#include "CMerchantWnd.h"
// 0x004275ad CMerchantWnd_UpdateBuySellButtons
// MMOBUGS's list's name only (EQClasses.h:2891, void UpdateBuySellButtons(void), private); Mac and PPC have no such
// name. Ours: UpdateMerchantWindowVisibility. It shows the Buy button and hides Sell when InventoryItemSlot is -1 or a
// merchant slot (6000-6079), and the other way round otherwise.
// Callers: Init 0x00426ee0, SelectBuySellSlot 0x00427614.
#include "CXWnd.h"

void CMerchantWnd::UpdateBuySellButtons()   // 0x004275ad
{
    int slot = InventoryItemSlot;
    if (slot == -1 || (slot >= 6000 && slot < 6080)) {
        if ((CXWnd*)BuyButton) ((CXWnd*)BuyButton)->Show(1, 1); // 0x00572310
        if ((CXWnd*)SellButton) ((CXWnd*)SellButton)->Show(0, 1); // 0x00572310
    } else {
        if ((CXWnd*)BuyButton) ((CXWnd*)BuyButton)->Show(0, 1); // 0x00572310
        if ((CXWnd*)SellButton) ((CXWnd*)SellButton)->Show(1, 1); // 0x00572310
    }
}
