#include "CTradeWnd.h"

// 0x004395a5 CTradeWnd_WndNotification
// Mac (__ZN9CTradeWnd15WndNotificationEP5CXWndjPv), PPC (WndNotification__9CTradeWndFP5CXWndUlPv) and MMOBUGS's
// list (EQClasses.h:4633) name it as our code does; the label was ours, OnProcessFrame_end (OnProcessFrame is 0x00439526).
// __thiscall, 3 stack args, RET 0xc, returns int
// Body:
//   if (p2 == 1) {
//     if (id == field_164) { ClickedCancel(); return 0; }
//     if (id == field_160) { ClickedTrade(); return 0; }
//     for (int i = 0; i < 4; ++i) {
//       if (id == slots[i]) { ClickedMoneyButton(i); return 0; }   (ClickedMoneyButton 0x004396a4)
//     }
//   }
//   return WndNotification(id, p2, p3);



int CTradeWnd::WndNotification(CXWnd* id, unsigned int p2, void* p3)   // 0x004395a5
{
    if (p2 == 1) {
        if ((int)id == (int)CancelButton) {
            ClickedCancelButton(); // 0x00439600
            return 0;
        }
        if ((int)id == (int)TradeButton) {
            ClickedTradeButton(); // 0x0043964e
            return 0;
        }
        for (int i = 0; i < 4; ++i) {
            if ((int)id == (int)MyMoney[i]) {
                ClickedMoneyButton(i); // 0x004396a4
                return 0;
            }
        }
    }
    return CSidlScreenWnd::WndNotification(id, p2, p3);   // 0x0056e920 (the base-class member, called directly)
}
