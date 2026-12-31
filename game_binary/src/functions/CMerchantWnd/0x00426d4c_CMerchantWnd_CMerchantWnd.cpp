#include "CMerchantWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x00426d4c CMerchantWnd_CMerchantWnd
// __thiscall, RET 4 (1 stack param = parent), returns this in EAX



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x00426d4c CMerchantWnd::CMerchantWnd
CMerchantWnd::CMerchantWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("MerchantWnd"))   // 0x005fd564
{
    Activated = 0;
    SelectedSlot = 0;
    for (int i = 0; i < 0x50; i++) {
        Items[i] = 0;
        MerchantSlot[i] = 0;
    }
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        ResizeEdgeFlags = 0x11;
        MerchantName         = (CLabel*)GetChildItem(CXStr("MW_MerchantName"));   // 0x005fd554
        SelectedItem = (CButtonWnd*)GetChildItem(CXStr("MW_SelectedItem"));   // 0x005fd544
        BuyButton       = (CButtonWnd*)GetChildItem(CXStr("MW_Buy_Button"));   // 0x005fd534
        SellButton      = (CButtonWnd*)GetChildItem(CXStr("MW_Sell_Button"));   // 0x005fd524
        DoneButton      = (CXWnd*)GetChildItem(CXStr((const char*)"DoneButton"));  // 0x005fb2f0
        MerchantSlotsWnd= (CXWnd*)GetChildItem(CXStr("MerchantSlotsWnd"));   // 0x005fd510
        if ((int)MerchantSlotsWnd) {
            MerchantSlotsWnd->Fades = 0;
            MerchantSlotsWnd->WindowStyleFlags &= ~0x800;
        }
        SetZLayer(0x14);
        char buf[0x100];
        for (int i = 0; i < 0x50; i++) {
            sprintf(buf, "MW_MerchantSlot%d", i);  // 0x005c5f6c; 0x005fd4fc
            MerchantSlot[i] = (CInvSlotWnd*)GetChildItem(CXStr(buf));
        }
    }
}
