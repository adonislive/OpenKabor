#include "CXWnd.h"
#include "CRaidOptionsWnd.h"
#include "CRaid.h"
#include "CComboWnd.h"
// 0x0042f99d CRaidOptionsWnd_UpdateComponents
// Mac (__ZN15CRaidOptionsWnd16UpdateComponentsEv) and MMOBUGS's list (EQClasses.h:3830, EQClasses.cpp:2486); not found
// in PPC's strings. Ours: UpdateRaidOptionsUI. It enables the loot-type box for the raid leader, then shows and selects
// the raid's loot type. Callers: Init 0x0042f88e, OnProcessFrame 0x0042f95b.
// Twin pattern from 0x00430762 CRaidWnd_SetRaidCount (PASSED, same class)
//   - __EH_prolog (B8 cookie + CALL g_0x005c6394)
//   - CXStr local with INTERLOCKED_INCREMENT in copy ctor
//   - vtable[59] SetWindowTextA (CXStr by value)
// Plus: dual early return, IsInRaid/IsRaidLeader checks, SetChoice tail call

#include "Interlocked.h"

#include "CXStr.h"
// Left on purpose (measured): 4 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).





void CRaidOptionsWnd::UpdateComponents()   // 0x0042f99d
{
    if ((int)SidlPiece == 0) return;
    RAIDOPTIONSSetLootTypeCombo->IsEnabled = 0;
    // On purpose: the raid object (g_RaidInfo) by its literal address 0x7914d0 on the four lines below. With the symbol
    // (g_RaidInfo., &g_RaidInfo, or a CRaid* local from it) c2 swaps esi / edi between this and the raid (measured).
    if (!((CRaid*)0x7914d0)->IsInRaid()) return; // 0x0049d260; literal on purpose, see above
    if (((CRaid*)0x7914d0)->IsRaidLeader()) // 0x0049d29b; literal on purpose, see above
        RAIDOPTIONSSetLootTypeCombo->IsEnabled = 1;
    CXStr s;
    ((CXStr*)(&s))->PrintString((const char*)"%d", ((CRaid*)0x7914d0)->GetLootType()); // 0x00578110 ; 0x0049e1cf; 0x005fb348; literal on purpose, see above
    ((CXWnd*)RAIDOPTIONSCurrentLootType)->SetWindowTextA(s);
    RAIDOPTIONSSetLootTypeCombo->SetChoice(((CRaid*)0x7914d0)->GetLootType() - 1); // 0x005a1860 ; 0x0049e1cf; literal on purpose, see above
}
