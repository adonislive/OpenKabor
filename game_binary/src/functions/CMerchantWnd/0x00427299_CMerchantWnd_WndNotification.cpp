#include "CMerchantWnd.h"

// 0x00427299 CMerchantWnd::WndNotification (134 bytes)
#define VF virtual void
#undef VF



#include "CSidlScreenWnd.h"
int CMerchantWnd::WndNotification(CXWnd* controlId, unsigned int notif, void* data)   // 0x00427299
{
    if (notif == 1) {
        if ((int)controlId == (int)BuyButton) {
            HandleBuy(-1);
        } else if ((int)controlId == (int)SellButton) {
            HandleSell(-1); // 0x0042751c
        } else if ((int)controlId == (int)DoneButton) {
            Deactivate();
        }
        return 0;
    }
    if (notif == 0x1d) {
        if (SelectedSlot != 0 && *SelectedSlot != 0) {
            int val = *((int*)data);
            int slot = InventoryItemSlot;
            if (slot >= 0x1770 && slot < 0x17c0) {
                HandleBuy(val);
            } else {
                HandleSell(val); // 0x0042751c
            }
            return 0;
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(controlId, notif, ((int*)data)); // 0x0056e920
}
