#include "CBugReportWnd.h"
// 0x004fb35a do_bugreport
// Our name, in this run's do_ form; ours was _bugreport, for the /bugreport command (the old label
// also had "34B, __cdecl command handler"). Mac and PPC call it do_bug(EQPlayer*, char*) (PPC's in this slot, between do_snow
// 0x004faf6c and do_feedback 0x004fb37c); kept as a note, since it says less: our eqgame's only command for it is /bugreport.
// if (!g_classicUIflag) CEverQuest->reportBug(0);   // 0x00545dec
// else CBugReportWnd->Activate();  (tail-jmp, 0x00409b68)

extern "C" unsigned char g_0x008092d8;   // classic-UI flag (byte)

#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI

void __cdecl do_bugreport(EQPlayer* unused, char* unusedText)   // 0x004fb35a
{
    if (g_bNewUI == 0) {
        g_pEverQuest->reportBug(0); // 0x00545dec
        return;
    }
    g_pBugReportWnd->Activate();   // 0x0063d68c; 0x00409b68
}
