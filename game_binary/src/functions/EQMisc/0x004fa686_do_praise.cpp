#include "EQ_Guide.h"
#include "CSoulmarkWnd.h"
#include "EQPlayer.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004fa686 /praise

extern "C" unsigned char g_0x008092d8;



class EQPlayer;   // Mac / PPC parameter type of do_praise
// 0x004fa686
void do_praise(EQPlayer* unused, char* text)
{
    if (!(char)g_pSelf->IsGameMaster)
        return;
    if (g_bNewUI) {
        CSoulmarkWnd* wnd = g_pSoulmarkWnd;   // 0x0063d6b0
        if (wnd) {
            wnd->Praise(text); // 0x00433fa6
            return;
        }
        return;
    }
    g_pGuide->Praise(text); // 0x0044f954
}
