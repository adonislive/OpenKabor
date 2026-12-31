#include "CChatManager.h"
#include "CChatWindow.h"
// 0x004fdb05 /clearchat
// Pattern: if (g_chatEnabled) { if (mgr) mgr->GetActiveChatWindow()->Clear(); }
// Final call should tail-call (JMP) because callee takes 0 stack args.

extern "C" {
    extern unsigned char g_0x008092d8;  // chat enabled flag (byte) (defined in CEverQuest_data.cpp)
}

struct CChatWindow;

#include "EQMisc.h"   // g_bNewUI


class EQPlayer;   // Mac / PPC parameter type of do_clearchat
// 0x004fdb05
void do_clearchat(EQPlayer* unused, char* commandArgs)
{
    if (g_bNewUI) {
        CChatManager* mgr = g_pChatManager;   // 0x0063d5d0
        if (mgr) {
            ((CChatWindow*)(mgr->GetActiveChatWindow()))->Clear(); // 0x00414c1e ; 0x0041114a
        }
    }
}
