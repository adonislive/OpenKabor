#include "EQ_Guide.h"
#include "CSoulmarkWnd.h"
#include "EQPlayer.h"
#include "EQMisc.h"   // g_bNewUI

// /inquire (0x004fa64b), /praise (0x004fa686), /warn (0x004fa6c1)
// All same pattern: cdecl, 2 params, check guide status

extern "C" unsigned char g_0x008092d8;    // soulmarkEnabled



// 0x004fa64b /inquire
extern "C" void __cdecl do_inquire(EQPlayer* unused, char* text)   // 0x004fa64b
{
    if (!(char)g_pSelf->IsGameMaster)
        return;
    if (g_bNewUI) {
        CSoulmarkWnd* wnd = g_pSoulmarkWnd;   // 0x0063d6b0
        if (wnd) {
            wnd->Inquire(text); // 0x00433f34
            return;
        }
        return;
    }
    g_pGuide->Inquire(text); // 0x0044f85a
}
