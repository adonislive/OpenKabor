#include "CLootWnd.h"
// 0x004261b9 CLootWnd::CLootWnd
// __EH_prolog SEH frame, this=ESI

extern "C" int  sprintf(char*, const char*, ...);

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x004261b9
CLootWnd::CLootWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("LootWnd"))
{
    // (the compiler's vptr store, ??_7CLootWnd 0x005e5cac; was the raw number *(int*)this = 0x5e5cac)
    Activated = 0;

    int n = 30;
    int i = 0;
    do {
        Item[i] = 0;
        ItemSlotIndex[i] = -1;
        LootSlot[i] = 0;
        i++;
        n--;
    } while (n);

    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        ResizeEdgeFlags = 0x11;
        CreateChildren();
        CorpseName = (CLabel*)GetChildItem(CXStr("LW_CorpseName"));
        DoneButton = (CXWnd*)GetChildItem(CXStr("DoneButton"));
        LootInvWnd = (CXWnd*)GetChildItem(CXStr("LootInvWnd"));
        if ((int)LootInvWnd) {
            LootInvWnd->Fades = 0;
            LootInvWnd->WindowStyleFlags &= ~0x800;
        }

        int k = 0;
        do {
            char buf[256];
            sprintf(buf, "LW_LootSlot%d", k);
            LootSlot[k] = (CInvSlotWnd*)GetChildItem(CXStr(buf));
            k++;
        } while (k < 30);

        Init();   // 0x004262f9
    }
}
