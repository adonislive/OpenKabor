#include "CTargetWnd.h"
#include "CSelectorWnd.h"
#include "CRaidWnd.h"
#include "CPlayerWnd.h"
#include "CPetInfoWnd.h"
#include "CMusicPlayerWnd.h"
#include "CHotButtonWnd.h"
#include "CHelpWnd.h"
#include "CGroupWnd.h"
#include "CCompassWnd.h"
#include "CCastSpellWnd.h"
#include "CBuffWindow.h"
#include "CActionsWnd.h"
#include "EQ_PC.h"
#include "CDisplay.h"
#include "CXWndManager.h"
// 0x004a741b CDisplay_ActivateMainUI
#pragma optimize("y", off)
#include "CEverQuest.h"
extern "C" int g_0x0063b3c4;

#include "EQ_Character.h"
#include "CChatManager.h"
#include "CAlarmWnd.h"
#include "CBreathWnd.h"
#include "CContainerWnd.h"
#include "EQMisc.h"   // g_test_server
// 0x004a741b
void CDisplay::ActivateMainUI(bool shouldReload) {
    if (g_pChatManager) {   // 0x0063d5d0
        if (shouldReload) g_pChatManager->LoadChatInis(); // 0x0063d5d0; 0x00410c2b
        g_pChatManager->Activate(); // 0x0063d5d0; 0x0041083a
    }
    if (g_pBreathWnd) {
        if (shouldReload) g_pBreathWnd->LoadIniInfo();
        g_pBreathWnd->Activate(); // 0x00408c6c
    }
    if (g_pBuffWindow && g_pBuffWindow->IniVisible) {
        if (shouldReload) g_pBuffWindow->LoadIniInfo();
        g_pBuffWindow->Activate(); // 0x00408f83
    }
    if (g_pHelpWnd && g_pHelpWnd->IniVisible) {
        if (shouldReload) g_pHelpWnd->LoadIniInfo();
        g_pHelpWnd->SetFile("help\\help.html"); // 0x0041f6ef; 0x00604524
        ((CContainerWnd*)g_pHelpWnd)->Activate();   // CContainerWnd::Activate (0x0041f6d3) on the help window on purpose: eqgame folds the help window's Activate into this same code; a CHelpWnd::Activate of our own, declared as that fold, changed the link's layout (measured) // 0x0041f6d3
    }
    if (g_pCastSpellWnd && g_pCastSpellWnd->IniVisible) {
        if (shouldReload) g_pCastSpellWnd->LoadIniInfo();
        if (g_pCharInfo->IsSpellcaster()) { // 0x004b8ea1
            g_pCastSpellWnd->Activate(); // 0x0040a267
        }
    }
    if (g_pMusicPlayerWnd && g_pMusicPlayerWnd->IniVisible) {
        if (shouldReload) g_pMusicPlayerWnd->LoadIniInfo();
        g_pMusicPlayerWnd->Activate(); // 0x00428834
    }
    if (g_pTargetWnd && g_pTargetWnd->IniVisible) {
        if (shouldReload) g_pTargetWnd->LoadIniInfo();
        g_pTargetWnd->Activate();   // Activate 0x0043777f
    }
    if (g_pHotButtonWnd && g_pHotButtonWnd->IniVisible) {
        if (shouldReload) g_pHotButtonWnd->LoadIniInfo();
        g_pHotButtonWnd->Activate(); // 0x0041fac6
    }
    if (g_pPlayerWnd && g_pPlayerWnd->IniVisible) {
        if (shouldReload) g_pPlayerWnd->LoadIniInfo();
        g_pPlayerWnd->Activate(); // 0x0042edc7
    }
    if (g_pGroupWnd && g_pGroupWnd->IniVisible) {
        if (shouldReload) g_pGroupWnd->LoadIniInfo();
        g_pGroupWnd->Activate(); // 0x0041f006
    }
    if (g_pActionsWnd && g_pActionsWnd->IniVisible) {
        if (shouldReload) g_pActionsWnd->LoadIniInfo();
        g_pActionsWnd->Activate(0); // 0x00402ae1
    }
    if (g_pSelectorWnd && g_pSelectorWnd->IniVisible) {
        if (shouldReload) g_pSelectorWnd->LoadIniInfo();
        g_pSelectorWnd->Activate(); // 0x0043210d
    }
    if (g_pPetInfoWnd && g_pPetInfoWnd->IniVisible) {
        if (shouldReload) g_pPetInfoWnd->LoadIniInfo();
        g_pPetInfoWnd->Activate(); // 0x0042cd0e
    }
    if (g_pCompassWnd && g_pCompassWnd->IniVisible) {
        if (shouldReload) g_pCompassWnd->LoadIniInfo();
        g_pCompassWnd->Activate(); // 0x0041562a
    }
    if (((char)g_pCharInfo->Expansions & 8) || g_test_server) {
        if (g_pRaidWnd && g_pRaidWnd->IniVisible) {
            if (shouldReload) g_pRaidWnd->LoadIniInfo();
            g_pRaidWnd->Activate(); // 0x0042ffbc
        }
    }
    if (g_pAlarmWnd) {
        if (shouldReload) g_pAlarmWnd->LoadIniInfo();
        g_pAlarmWnd->Activate(); // 0x00403d13
    }
    g_pCXWndManager->CursorMode = 0;   // 0x00809db4
    if (*(char*)&g_0x0063b3c4) {
        g_pEverQuest->dsp_chat((char*)&g_0x0063b3c4, 0xd, 1); // 0x00537f99; 0x0063b3c4
    }
}
#pragma optimize("y", on)
