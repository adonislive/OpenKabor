#include "CXWnd.h"
#include "CFeedbackWnd.h"
// 0x004fb37c /feedback
// if (!g_classicUIflag) CEverQuest->reportBug(1);   // 0x00545dec
// else g_pFeedbackWnd->Activate() 0x0041adc2  (tail-jmp)

extern "C" unsigned char g_0x008092d8;   // classic-UI flag (byte)

#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI

class EQPlayer;   // Mac / PPC parameter type of do_feedback
// 0x004fb37c
void do_feedback(EQPlayer*, char*)
{
    if (g_bNewUI == 0) {
        g_pEverQuest->reportBug(1); // 0x00545dec
        return;
    }
    g_pFeedbackWnd->Activate();   // 0x0063d688; 0x0041adc2
}
