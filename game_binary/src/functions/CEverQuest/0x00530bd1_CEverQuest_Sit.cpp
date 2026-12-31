#include "CLootWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00530bd1 CEverQuest::Sit
extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"


#include "StringTable.h"


#define VF virtual void
#undef VF


#include "CEverQuest.h"
#include "EQ_Character.h"
#include "EQMisc.h"   // g_bNewUI
void CEverQuest::Sit()   // 0x00530bd1
{
    if (g_pCharInfo->TotalSpellAffects(0x1f, 1, 0)) { // 0x004c6b6d
        int msg = (int)g_pStringTable->getString(STR_NOT_IN_CONTROL, 0); // 0x007f9490; 0x00550efe
        dsp_chat((char*)(msg));
        return;
    }
    char stance = g_pCharInfo->StandingState;
    if (stance == 0x64 || stance == 0x6f) {
        if ((char)g_pSelf->StandingState != 0x66)
            g_pSelf->ChangeStance(0x6e); // 0x0050be3c
    } else {
        g_pSelf->ChangeStance(0x64); // 0x0050be3c
        if (!g_bNewUI) goto check_redraw;
        if (g_pLootWnd->Activated)
            g_pLootWnd->Deactivate();
    }
    if (g_bNewUI) return;
    check_redraw:
    if (g_pEQMain)
        g_pEQMain->NeedsRedraw = 1;
}
