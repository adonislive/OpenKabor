extern int g_0x0063beb0; // best guess: oldScreenMode_ptr

// 0x00545dec CEverQuest::reportBug
// Mac __ZN10CEverQuest9reportBugEi, PPC reportBug__10CEverQuestFi (in this function's slot). Ours was setClassicUIMode, which misled:
// it opens EQ_Main's bug / feedback report screen.
// member function, ECX=this, 1 stack arg (int isFeedbackReport: 0 from do_bugreport 0x004fb35a, 1 from do_feedback 0x004fb37c), RET 4
// Global rereads: A1 for field access, 8B 0D for vtable calls (thiscall)
// vtable: MOV ECX,[global]; MOV EAX,[ECX]; CALL [EAX+N]


#include "CDisplay.h"
#include "EQ_Main.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_ScreenMode
void CEverQuest::reportBug(int isFeedbackReport)   // 0x00545dec
{
    EQ_Main* ui = g_pEQMain;
    if (ui != 0) {
        ui->IsFeedbackReport = isFeedbackReport;
        ui = g_pEQMain;
        ui->ReturnScreen = ui->CurrentScreen;
        int oldScreen = g_ScreenMode;
        g_0x0063beb0 = oldScreen;
        if (oldScreen != 1) {
            g_ScreenMode = 1;
            g_pDisplay->ChangeVideoMode(0);
        }
        g_pEQMain->Deactivate();   // vtable[2]
        ui = g_pEQMain;
        ui->CurrentScreen = 8;
        g_pEQMain->Activate();   // vtable[1]
    }
}
