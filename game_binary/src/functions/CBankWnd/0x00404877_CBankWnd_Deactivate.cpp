#include "EqSoundManager.h"
#include "StringTable.h"   // the constants this file now names
#include "CInventoryWnd.h"
#include "CQuantityWnd.h"
#include "CBankWnd.h"
#include "EQPlayer.h"
extern int g_0x00799784; // campExitCode
// 0x00404877 CBankWnd_Deactivate (229B = g_0x00404877 221B + g_0x00404954 8B thunk)
// Mac's (__ZN8CBankWnd10DeactivateEb), PPC's (Deactivate__8CBankWndFb) and MMOBUGS's list's name (EQClasses.h:
// void CBankWnd::Deactivate(bool), next to Deactivate(void) 0x00404954); ours: Deactivate1.
// It hides the window, saves the PC, and says the banker's farewell when the bool is set.
// verify with --name "g_0x00404877+g_0x00404954"
#include "CXWnd.h"

extern "C" int g_0x007d0258;   // characterStatusEffect
class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager

#include "CEverQuest.h"


#define VF_DN virtual void

#undef VF_DN

#include "CContainerMgr.h"


#pragma optimize("y", off)
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CBankWnd::Deactivate(bool showFarewellMessage)   // 0x00404877
{
    char chatMessage[256];

    Activated = 0;
    Show(0, 1);                                                          // CXWnd_Show ; 0x00572310
    g_pEqSoundManager->SetMusicSelection(3, 0);                          // SetMusicSelection ; 0x004d54c1
    g_0x00799784 = 1;                                                            // campExitCode
    g_pEverQuest->SavePC(0, 1, 0x19);                  // SavePC ; 0x00535eca
    g_WaitingForNPC = 0;                                                            // characterStatusEffect

    if (showFarewellMessage) {
        build_token_string_PARAM((char*)(chatMessage), (int)(STR_TELLS_YOU_COME_BACK_SOON), (char*)((int)(g_pEverQuest->trimName(g_pBanker->Name))), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat((char*)((int)chatMessage)); // 0x005380fd
    }

    g_pBanker = 0;                                                    // Banker = 0

    if (SelectedMoneyType != -1) {
        if (g_pQuantityWnd->Activated != 0) {   // 0x0063d658
            g_pQuantityWnd->Deactivate();   // 0x0063d658
        }
    }

    if (SavedInvState == 0) {
        g_pInventoryWnd->Deactivate();
    }

    g_pContainerMgr->CloseAllContainers();   // 0x0063d6b8; 0x00416a43 (result unused)
}
#pragma optimize("y", on)
