#include "EQ_Guide.h"
#include "CSoulmarkWnd.h"
#include "EQPlayer.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004fa6c1 /warn

extern "C" unsigned char g_0x008092d8;



class EQPlayer;   // Mac / PPC parameter type of do_warn
// 0x004fa6c1
void do_warn(EQPlayer* unused, char* text)
{
    if (!(char)g_pSelf->IsGameMaster)
        return;
    if (g_bNewUI) {
        CSoulmarkWnd* wnd = g_pSoulmarkWnd;   // 0x0063d6b0
        if (wnd) {
            wnd->Warn(text); // 0x0043404a
            return;
        }
        return;
    }
    g_pGuide->Warn(text); // 0x0044fa75
}
