#include "CRaidWnd.h"
#include "CSidlScreenWnd.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_test_server

// 0x004f3b0a /raidwindow
// __cdecl, no params, plain RET



class EQPlayer;   // Mac / PPC parameter type of do_raidwindow
// 0x004f3b0a
void do_raidwindow(EQPlayer*, char*)
{
    if (!(g_pCharInfo->Expansions & 8)) {
        if (!g_test_server)
            return;
    }
    CRaidWnd* wnd = g_pRaidWnd;
    if (!wnd)
        return;
    if (wnd->Activated)
        wnd->Deactivate();
    else
        wnd->Activate();   // 0x0042ffbc (a member call on the window pointer already in ECX)
    g_pRaidWnd->StoreIniVis(); // 0x005701e0
}
