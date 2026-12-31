#include "CTradeWnd.h"

// 0x0041ed71 CGiveWnd_WndNotification

#pragma optimize("s", on)

extern "C" {
}



#include "CGiveWnd.h"
int CGiveWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0041ed71
{
    if (msg == 1) {
        if ((int)sender == (int)CancelButton) {
            g_pTradeWnd->ClickedCancelButton(); // 0x00439600
            return 0;
        }
        if ((int)sender == (int)GiveButton) {
            g_pTradeWnd->ClickedTradeButton(); // 0x0043964e
            return 0;
        }
        for (int i = 0; i < 4; i++) {
            if ((int)sender == (int)MyMoney[i]) {
                g_pTradeWnd->ClickedMoneyButton(i); // 0x004396a4
                return 0;
            }
        }
    }
    return CSidlScreenWnd::WndNotification(sender, msg, data);   // 0x0056e920 (the base-class member, called directly)
}
