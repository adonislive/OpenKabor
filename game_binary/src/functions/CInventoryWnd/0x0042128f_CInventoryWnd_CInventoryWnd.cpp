#include "CInventoryWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x0042128f CInventoryWnd::CInventoryWnd
// Twin: CMerchantWnd::CMerchantWnd (uses CSidlScreenWnd 2-arg ctor, GetChildItem loop)
// Strings: "InventoryWindow", "InvSlot%d", "IW_Money%d", "IW_Destroy", "IW_Skills",
//          "IW_AltAdvBtn", "DoneButton", "AltAdvLabel", "AltAdvGauge", "ClassAnim", "IW_CharacterView"



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0042128f CInventoryWnd::CInventoryWnd
CInventoryWnd::CInventoryWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("InventoryWindow"))   // 0x005fd370
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        char buf[0x80];
        for (int i = 0; i < 0x1d; i++) {
            sprintf(buf, "InvSlot%d", i + 1);  // 0x005c5f6c; 0x005fd364
            InvSlot[i] = (CXWnd*)GetChildItem(CXStr(buf));
        }
        for (int j = 0; j < 4; j++) {
            sprintf(buf, "IW_Money%d", j);  // 0x005c5f6c; 0x005fd358
            Money[j] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        Destroy  = (CButtonWnd*)GetChildItem(CXStr("IW_Destroy"));   // 0x005fd34c
        Skills   = (CButtonWnd*)GetChildItem(CXStr("IW_Skills"));   // 0x005fd340
        AltAdvBtn      = (CButtonWnd*)GetChildItem(CXStr("IW_AltAdvBtn"));   // 0x005fd330
        DoneButton     = (CXWnd*)GetChildItem(CXStr((const char*)"DoneButton"));  // 0x005fb2f0
        AltAdvLabel    = (CXWnd*)GetChildItem(CXStr("AltAdvLabel"));   // 0x005fd324
        AltAdvGauge    = (CXWnd*)GetChildItem(CXStr("AltAdvGauge"));   // 0x005fd318
        ClassAnim      = (CStaticAnimationTemplate*)GetSidlPiece(CXStr("ClassAnim"));   // 0x005fd30c
        CharacterView  = (CSidlScreenWnd*)GetChildItem(CXStr("IW_CharacterView"));   // 0x005fd2f8
        Init();   // 0x00421498
    }
}
