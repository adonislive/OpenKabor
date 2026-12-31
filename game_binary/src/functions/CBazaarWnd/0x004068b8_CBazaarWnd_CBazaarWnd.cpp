#include "CXWnd.h"
#include "CBazaarSearchWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CBazaarWnd.h"
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)








#pragma optimize("y", on)

#pragma optimize("y", on)

#pragma optimize("y", on)

#pragma optimize("y", on)

// =====================================================================
// 0x004068b8 CBazaarWnd_CBazaarWnd
// __thiscall, RET 4 (parent stack arg), returns this in EAX
// SEH prolog via __EH_prolog (g_0x005c6394), state table @ 0x5d84fc
// Structurally a CBazaarWnd::CBazaarWnd ctor — twin: CMerchantWnd::CMerchantWnd
// =====================================================================
#pragma optimize("s", on)




#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"

// the real class (vtable 0x005e3b90), its members now in CBazaarWnd.h (masked-bytes work
// CBazaarWnd_iw with these members, whose own vtable ??_7CBazaarWnd_iw the ctor stored)

// 0x004068b8 the CBazaarWnd ctor
CBazaarWnd::CBazaarWnd(int* parent) : CSidlScreenWnd((CXWnd*)parent, CXStr("BazaarWnd"))   // 0x004068b8; 0x005fbb54
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        for (int i = 0; i < 0x50; i++) {
            char buf[0x20];
            sprintf(buf, "BZR_BazaarSlot%d", i);  // 0x005c5f6c; 0x005fbb40
            BazaarSlot[i] = (CInvSlotWnd*)GetChildItem(CXStr(buf));
        }
        int slotsWnd = GetChildItem(CXStr("BZW_BazaarSlotsWnd"));   // 0x005fbb2c
        ((CXWnd*)slotsWnd)->WindowStyleFlags &= ~0x800;
        ((CXWnd*)slotsWnd)->Fades = 0;
        SetPriceButton = (CButtonWnd*)GetChildItem(CXStr("BZW_SetPrice_Button"));   // 0x005fbb18
        StartButton    = (CButtonWnd*)GetChildItem(CXStr("BZW_Start_Button"));   // 0x005fbb04
        EndButton      = (CButtonWnd*)GetChildItem(CXStr("BZW_End_Button"));   // 0x005fbaf4
        ClearButton    = (CButtonWnd*)GetChildItem(CXStr("BZW_Clear_Button"));   // 0x005fbae0
        ListButton     = (CButtonWnd*)GetChildItem(CXStr("BZW_List_Button"));   // 0x005fbad0
        BazaarText     = (CStmlWnd*)GetChildItem(CXStr("BZW_BazaarText"));   // 0x005fbac0
        RemoveButton   = (CButtonWnd*)GetChildItem(CXStr("BZW_Remove_Button"));   // 0x005fbaac
        AddButton      = (CButtonWnd*)GetChildItem(CXStr("BZW_Add_Button"));   // 0x005fba9c
        Money[0]       = (CButtonWnd*)GetChildItem(CXStr("BZW_Money0"));   // 0x005fba90
        Money[1]       = (CButtonWnd*)GetChildItem(CXStr("BZW_Money1"));   // 0x005fba84
        Money[2]       = (CButtonWnd*)GetChildItem(CXStr("BZW_Money2"));   // 0x005fba78
        Money[3]       = (CButtonWnd*)GetChildItem(CXStr("BZW_Money3"));   // 0x005fba6c
        TraderMode = 0;
        Init(); // 0x00406aef
    }
}
#pragma optimize("s", off)
