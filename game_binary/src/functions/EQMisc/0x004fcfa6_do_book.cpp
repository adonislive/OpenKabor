#include "CDisplay.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
#include <string.h>  // strlen (the real C runtime header)
extern "C" const float g_0x005e577c;   // 0.01f at 0x005e577c (data placement: eqgame reads this one; the literal is 0x005e6200)
#include <stdlib.h>  // atoi (the real C runtime header)
extern int g_0x0063beb0; // oldScreenMode
#include "CSpellBookWnd.h"
// 0x004fcfa6 /book

extern "C" unsigned char g_0x008092d8;  // is_new_ui


#include "EQ_Main.h"
#include "EQ_Character.h"



#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb





class EQPlayer;   // Mac / PPC parameter type of do_book
// 0x004fcfa6
void do_book(EQPlayer* unused, char* page_str)
{
    if (!allowslashcommand())
        return;
    if (!g_pCharInfo->IsSpellcaster()) // 0x004b8ea1
        return;

    EQPlayer* ctrl = g_pControlledPlayer;
    if (ctrl != 0 && ctrl->MovementSpeed > g_0x005e577c) {
        char* msg = g_pStringTable->getString(STR_YOU_MUST_BE_COMPLETELY_STOPPED_BEFORE, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        return;
    }

    if (g_pSelf->StandingState == 0x69)
        return;

    if (g_bNewUI != 0) {
        // New UI path
        CSpellBookWnd* sbw = g_pSpellBookWnd;
        if (sbw->Activated == 0) {
            sbw->Activate();   // 0x0043441f
        }
        if (strlen(page_str) <= 0)  // 0x005c69d0
            return;
        int target = atoi(page_str) - 1;  // 0x005c67f6
        if (target < 1) {
            target = 0;
        } else if (target % 2 != 0) {
            target--;
        }
        g_pSpellBookWnd->TurnToPage(target); // 0x004352c8
        return;
    }

    // Classic UI path
    if (strlen(page_str) > 0) {  // 0x005c69d0
        int n = atoi(page_str);  // 0x005c67f6
        int t = n - 1;
        if (t > 0x31 || t < 0)
            t = 0;
        g_pEQMain->SpellbookPage = (short)(t >> 1);
        if (g_pEQMain->CurrentScreen == 5) {
            g_pEQMain->SetSpellPageButtons( // 0x0048a21d
                g_pEQMain->SpellbookPage);
        }
    }

    EQ_Main* m = g_pEQMain;
    char mode = m->CurrentScreen;
    if (mode == 5)
        return;
    m->ReturnScreen = mode;
    if (g_ScreenMode == 2) {
        g_0x0063beb0 = 2;
        g_ScreenMode = 1;
        (g_pDisplay)->ChangeVideoMode(0); // 0x004acc0f
        g_pEQMain->ExecuteCmd_sit();
        return;
    }
    if (g_pEQMain->CurrentScreen == 4) {
        g_pEQMain->ExecuteCmd_sit();
        return;
    }
    g_pEQMain->SpellbookOpenTime = g_pDisplay->GameTimeMs;
}
