#include "CMerchantWnd.h"
#include "CButtonWnd.h"
#include "CLabel.h"
#include "EQ_Equipment.h"
#include "EQPlayer.h"

// 0x0042751c CMerchantWnd_HandleSell
#include "EQMisc.h"

#define VF virtual void
#undef VF


#pragma optimize("y", off)
#include "CQuantityWnd.h"
void CMerchantWnd::HandleSell(int sellQuantity)   // 0x0042751c
{

    if (!SelectedSlot)
        return;
    EQ_Equipment* item = (EQ_Equipment*)*SelectedSlot;
    if (!item)
        return;
    if (!g_pMerchant)
        return;

    int quantity;
    if (IsStackable(item)) {   // 0x004f0bd4
        int count = (int)item->StackCount;
        int size = (int)item->MaxCharges;
        quantity = (count - 1) / size + 1;
    } else {
        quantity = 1;
    }

    if (sellQuantity == -1) {
        int wndInt = (int)BuyButton;
        int y;
        if (!wndInt) {
            y = 0;
        } else {
            CXRect* r = &((CButtonWnd*)wndInt)->GetClientRect();   // vtable slot 54
            wndInt = r->left;
            y = r->top;
        }
        g_pQuantityWnd->Activate(this, quantity, quantity, wndInt, y, 1);   // 0x0063d658; 0x0042f28a
    } else {
        RequestSellItem(sellQuantity); // 0x00427c83
    }
}
#pragma optimize("", on)
