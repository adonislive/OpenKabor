#include "EqSoundManager.h"
#include "CInventoryWnd.h"
#include "EQPlayer.h"
class EQPlayer;
extern int g_0x00799784; // best guess: g_campExitCode
#include "CEverQuest.h"
// 0x00426576 CLootWnd_FinalizeLoot
// Mac (__ZN8CLootWnd12FinalizeLootEv), PPC (FinalizeLoot__8CLootWndFv) and MMOBUGS's list (EQClasses.h:2801); ours:
// fn_releaseloot, Zeal's name for it (game_functions.h:23; looting.cpp:663 hooks it as "ReleaseLoot", while Mac's
// ReleaseLoot is EQ_Main::ReleaseLoot, ours at 0x0047f2bd). It ends looting: the music, target and corpse cleared, the
// character saved (CEverQuest::SavePC 0x00535eca), the loot array emptied, the stance reset, the window hidden, and the
// inventory window closed (CInventoryWnd::Deactivate 0x00421539) if Activate 0x00426308 opened it.
// Caller: Deactivate(bool) 0x00426559.
// FinalizeLoot stands over Zeal's handle names: our binary puts this function in CLootWnd and ReleaseLoot 0x0047f2bd in
// EQ_Main, and Mac, PPC and MMOBUGS's list name CLootWnd's FinalizeLoot and EQ_Main's ReleaseLoot. Zeal's two handles,
// fn_releaseloot here and fn_finalizeloot 0x0047f2bd (game_functions.h:22-23), have the pair the other way round.
extern "C" int g_0x007d0258;


#include "CXWnd.h"



#include "CLootWnd.h"
#include "EQMisc.h"   // g_WaitingForNPC
void CLootWnd::FinalizeLoot()   // 0x00426576
{
    g_pEqSoundManager->SetMusicSelection(5, 0); // 0x004d54c1
    g_pTarget = 0;
    g_pCorpse = 0;
    *(int*)&g_0x00799784 = 0xb;
    g_pEverQuest->SavePC(0, 1, 0x15); // 0x00535eca
    int s = 0;
    int count = 30;
    do {
        if (Item[s] != 0) {
            ::operator delete(Item[s]);  // 0x005c63b3
            Item[s] = 0;
        }
        ItemSlotIndex[s] = -1;
        ++s;
        --count;
    } while (count != 0);
    EQPlayer* pPlayer = g_pSelf;
    if (pPlayer != 0 && (char)(pPlayer)->StandingState == 0x69) {
        pPlayer->ChangeStance(100); // 0x0050be3c
    }
    g_WaitingForNPC = 0;
    IsDone = 0;
    Activated = 0;
    Show(0, 1);
    if (InventoryWasOpen == 0) {
        g_pInventoryWnd->Deactivate();
    }
}
