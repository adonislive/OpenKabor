#include "CGiveWnd.h"
// 0x0041eb3e CGiveWnd::CGiveWnd
// v2: char buf[512] not [256] - SUB ESP shows 0x208 not 0x108

extern "C" int sprintf(char*, const char*, ...);

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0041eb3e CGiveWnd::CGiveWnd
CGiveWnd::CGiveWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("GiveWnd"))
{
    Activated = 0;
    for (int j = 0; j < 4; j++) MyItemSlot[j] = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        for (int i = 0; i < 4; i++) {
            char buf[512];
            sprintf(buf, "GVW_MyMoney%d", i);
            MyMoney[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        GiveButton = (CButtonWnd*)GetChildItem(CXStr("GVW_Give_Button"));
        CancelButton = (CButtonWnd*)GetChildItem(CXStr("GVW_Cancel_Button"));
        NPCName = (CLabel*)GetChildItem(CXStr("GVW_NPCName"));
        for (int k = 0; k < 4; k++) {
            char buf[512];
            sprintf(buf, "GVW_MyItemSlot%d", k);
            MyItemSlot[k] = (CInvSlotWnd*)GetChildItem(CXStr(buf));
        }
    }
}
