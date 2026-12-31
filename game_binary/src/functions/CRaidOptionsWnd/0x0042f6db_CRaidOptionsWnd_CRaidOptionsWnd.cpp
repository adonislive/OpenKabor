#include "CRaidOptionsWnd.h"
#include "CListWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x0042f6db CRaidOptionsWnd::CRaidOptionsWnd
// __thiscall(this, CXWnd* parent) -> this, RET 4, this=ESI
// SEH __EH_prolog3 cookie 0x5d97a4
// Twin: CBookWnd::CBookWnd, CBankWnd::CBankWnd



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x0042f6db CRaidOptionsWnd::CRaidOptionsWnd
CRaidOptionsWnd::CRaidOptionsWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("RaidOptionsWindow"))   // 0x005fe048
{
    if (SidlPiece) {
        WindowStyleFlags |= (((CControlTemplate*)SidlPiece)->Style) | 0x800;
        CreateChildren();
        Activated = 0;
        RAIDOPTIONSLooterList            = (CListWnd*)GetChildItem(CXStr("RAIDOPTIONS_LooterList"));   // 0x005fe030
        RAIDOPTIONSLooterListLabel       = (CLabel*)GetChildItem(CXStr("RAIDOPTIONS_LooterListLabel"));   // 0x005fe014
        RAIDOPTIONSCurrentLootTypeLabel  = (CLabel*)GetChildItem(CXStr("RAIDOPTIONS_CurrentLootTypeLabel"));   // 0x005fdff0
        RAIDOPTIONSCurrentLootType       = (CLabel*)GetChildItem(CXStr("RAIDOPTIONS_CurrentLootType"));   // 0x005fdfd4
        RAIDOPTIONSSetLootTypeLabel      = (CLabel*)GetChildItem(CXStr("RAIDOPTIONS_SetLootTypeLabel"));   // 0x005fdfb4
        RAIDOPTIONSSetLootTypeCombo      = (CComboWnd*)GetChildItem(CXStr("RAIDOPTIONS_SetLootTypeCombo"));   // 0x005fdf94
        RAIDOPTIONSClassColorLabel       = (CLabel*)GetChildItem(CXStr("RAIDOPTIONS_ClassColorLabel"));   // 0x005fdf78
        for (int i = 0; i < 15; i++) {
            char buf[128];
            sprintf(buf, "RAIDOPTIONS_ClassColor%d", i);  // 0x005c5f6c; 0x005fdf5c
            RAIDOPTIONSClassColor[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        RAIDOPTIONSLooterList->SetColors(-1, 0xffffff00, 0xff808080);
        RAIDOPTIONSLooterList->SetColumnJustification(0, 0);
        RAIDOPTIONSLooterList->WindowStyleFlags &= ~0x200000;
        InitializeClassColors();   // 0x0042fba2
    }
}
