#include "CBankWnd.h"
// 0x00404605 CBankWnd::CBankWnd

extern "C" void CSidlScreenWnd();   // CSidlScreenWnd_CSidlScreenWnd
extern "C" int sprintf(char*, const char*, ...);

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x00404605 CBankWnd::CBankWnd
CBankWnd::CBankWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("BankWnd"))
{
    Activated = 0;
    for (int j = 0; j < 8; j++) BankSlot[j] = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        DoneButton = (CXWnd*)GetChildItem(CXStr("DoneButton"));
        for (int i = 0; i < 4; i++) {
            char buf[256];
            sprintf(buf, "BW_Money%d", i);
            Money[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        BankerName = (CLabel*)GetChildItem(CXStr("BW_BankerName"));
        for (int k = 0; k < 8; k++) {
            char buf[256];
            sprintf(buf, "BW_BankSlot%d", k);
            BankSlot[k] = (CInvSlotWnd*)GetChildItem(CXStr(buf));
        }
        SetZLayer(0x14);
        Init();   // 0x00404749
    }
}
