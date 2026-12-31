#include "CTradeWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x004390da CTradeWnd_CTradeWnd
// __thiscall, RET 4 (1 stack param = parent), returns this in EAX
// SEH __EH_prolog (cookie 0x5d9c20), vtable @ 0x5e737c
// Twin: CChatWindow_CChatWindow 0x004137c9, CAlarmWnd_CAlarmWnd 0x00403bc2



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x004390da CTradeWnd::CTradeWnd
CTradeWnd::CTradeWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("TradeWnd"))   // 0x005fe8d4
{
    Activated = 0;
    HisName = 0;
    MyName = 0;
    Init();   // 0x00439293

    int k;
    for (k = 0; k < 16; k++)
        TradeSlot[k] = 0;

    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();

        char buf[0x200];
        int i;
        for (i = 0; i < 4; i++) {
            sprintf(buf, "TRDW_HisMoney%d", i);  // 0x005c5f6c; 0x005fe8c4
            HisMoney[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
            sprintf(buf, "TRDW_MyMoney%d", i);  // 0x005c5f6c; 0x005fe8b4
            MyMoney[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }

        TradeButton  = (CButtonWnd*)GetChildItem(CXStr("TRDW_Trade_Button"));   // 0x005fe8a0
        CancelButton = (CButtonWnd*)GetChildItem(CXStr("TRDW_Cancel_Button"));   // 0x005fe88c
        HisName      = (CLabel*)GetChildItem(CXStr("TRDW_HisName"));   // 0x005fe87c
        MyName       = (CLabel*)GetChildItem(CXStr("TRDW_MyName"));   // 0x005fe870

        int j;
        for (j = 0; j < 16; j++) {
            sprintf(buf, "TRDW_TradeSlot%d", j);  // 0x005c5f6c; 0x005fe85c
            TradeSlot[j] = (CInvSlotWnd*)GetChildItem(CXStr(buf));
        }

        SetZLayer(0x14);
    }
}
