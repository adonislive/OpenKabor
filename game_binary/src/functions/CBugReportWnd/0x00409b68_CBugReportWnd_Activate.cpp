#include "CSidlScreenWnd.h"
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CBugReportWnd.h"
#include "CButtonWnd.h"
// 0x00409b68 CBugReportWnd_Activate
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:933); ours: ResetPositionAndUIState. It fills LocX / LocY /
// LocZ from the player's position, clears the four check boxes and TargetName, then calls CXWnd::Show 0x00572310
// (1, 1) and sets Activated = 1. Caller: the /bugreport command do_bugreport 0x004fb35a.
// __thiscall, this=ESI, callee-saved EBX/ESI/EDI
// EBX zero cache, 3 floats zeroed then set from Self (g_0x007f94cc)
// 3 wnd->SetWindowText(CXStr(sprintf("%.1f", coord)))
// 4 button->SetCheck(0) in order 0x14c, 0x148, 0x154, 0x150
// 1 wnd->SetWindowText(CXStr("")) on field 0x158
// CXWnd::Show(1, 1), [this+0x180] = 1
// Twin: CBugReportWnd ctor (0x004097ea, matched)

#include "Interlocked.h"


extern "C" int  g_0x0062ffe0;     // ""

#include "CXStr.h"

#include "CXWnd.h"

#define VF virtual void
#undef VF




void CBugReportWnd::Activate()   // 0x00409b68
{
    int zero = 0;
    PlayerY = 0.0f;
    PlayerX = 0.0f;
    PlayerZ = 0.0f;
    if (g_pSelf != (EQPlayer*)zero) {
        PlayerY = g_pSelf->Y;
        PlayerX = g_pSelf->X;
        PlayerZ = g_pSelf->Z;
    }
    char buf[20];
    if (LocX != (CXWnd*)zero) {
        sprintf(buf, "%.1f", PlayerY);  // 0x005c5f6c; 0x005fc248
        LocX->SetWindowTextA(CXStr(buf));
    }
    if (LocY != (CXWnd*)zero) {
        sprintf(buf, "%.1f", PlayerX);  // 0x005c5f6c; 0x005fc248
        LocY->SetWindowTextA(CXStr(buf));
    }
    if (LocZ != (CXWnd*)zero) {
        sprintf(buf, "%.1f", PlayerZ);  // 0x005c5f6c; 0x005fc248
        LocZ->SetWindowTextA(CXStr(buf));
    }
    if (CrashButton != (CButtonWnd*)zero) (CrashButton)->SetCheck(zero); // 0x00595790
    if (DupButton != (CButtonWnd*)zero) (DupButton)->SetCheck(zero); // 0x00595790
    if (FlagsButton != (CButtonWnd*)zero) (FlagsButton)->SetCheck(zero); // 0x00595790
    if (TargetButton != (CButtonWnd*)zero) (TargetButton)->SetCheck(zero); // 0x00595790
    if (TargetName != (CXWnd*)zero) {
        TargetName->SetWindowTextA(CXStr((const char*)&g_0x0062ffe0));
    }
    Show(1, 1); // 0x00572310
    Activated = 1;
}
