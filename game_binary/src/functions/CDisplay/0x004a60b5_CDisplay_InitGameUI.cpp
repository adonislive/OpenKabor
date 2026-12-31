#include "CTargetWnd.h"
#include "CVideoModesWnd.h"
#include "CTrainWnd.h"
#include "CTradeWnd.h"
#include "CTrackingWnd.h"
#include "CSpellBookWnd.h"
#include "CSoulmarkWnd.h"
#include "CSocialEditWnd.h"
#include "CSkillsWnd.h"
#include "CSkillsSelectWnd.h"
#include "CSelectorWnd.h"
#include "CRaidWnd.h"
#include "CRaidOptionsWnd.h"
#include "CQuantityWnd.h"
#include "CPlayerWnd.h"
#include "CPlayerNotesWnd.h"
#include "CPetitionQWnd.h"
#include "CPetInfoWnd.h"
#include "COptionsWnd.h"
#include "CNoteWnd.h"
#include "CMerchantWnd.h"
#include "CLootWnd.h"
#include "CLoadskinWnd.h"
#include "CItemDisplayWnd.h"
#include "CInventoryWnd.h"
#include "CInspectWnd.h"
#include "CHotButtonWnd.h"
#include "CHelpWnd.h"
#include "CGroupWnd.h"
#include "CGiveWnd.h"
#include "CGemsGameWnd.h"
#include "CFriendsWnd.h"
#include "CFileSelectionWnd.h"
#include "CFeedbackWnd.h"
#include "CFacePick.h"
#include "CCursorAttachment.h"
#include "CContextMenuManager.h"
#include "CConfirmationDialog.h"
#include "CCompassWnd.h"
#include "CColorPickerWnd.h"
#include "CCastingWnd.h"
#include "CCastSpellWnd.h"
#include "CBugReportWnd.h"
#include "CBuffWindow.h"
#include "CBreathWnd.h"
#include "CBookWnd.h"
#include "CBazaarSearchWnd.h"
#include "CBankWnd.h"
#include "CAlarmWnd.h"
#include "CActionsWnd.h"
#include "CAAWnd.h"
#include "EQPlayer.h"
extern int g_0x00807dcc; // time-left count
#include "CXWndManager.h"
#include "CMusicPlayerWnd.h"
#include "CBazaarWnd.h"   // CBazaarWnd(int*) 0x004068b8 (masked-bytes work)
// 0x004a60b5 CDisplay_InitGameUI
// MMOBUGS's list (EQClasses.h:1557), Mac (__ZN8CDisplay10InitGameUIEv) and PPC (InitGameUI__8CDisplayFv) name it, and Zeal
// hooks this address under the same name (callbacks.cpp:315); ours was InitializeGameUserInterface.
// Singleton-init chain: if(!g) g = new T(args);  (twin: 0x004a5f85 InitCharSelectUI)

class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
#include "CEverQuest.h"

extern "C" char strings_ASpellIcons;   // 0x005fb6f4

void __cdecl ReadViewportSettingFromINI(void);   // definer's C++ declaration; 0x004ffdf5

#include "CDisplay.h"
#include "CSidlManager.h"
#include "CTextureAnimation.h"

#include "CInvSlotMgr.h"   // its ctor 0x00422a29 and size 0x714
#include "CContainerMgr.h"
#include "CChatManager.h"
// CTargetWnd: from CTargetWnd.h, included below after this file's CXStr
// CTextEntryWnd: from CTextEntryWnd.h, included below after this file's CXStr
// CTimeLeftWnd: from CTimeLeftWnd.h, included below after this file's CXStr

#include "CXStr.h"
#include "CTimeLeftWnd.h"
#include "CTextEntryWnd.h"


void CDisplay::InitGameUI()   // 0x004a60b5
{
    if (!g_pContextMenuManager) g_pContextMenuManager = new CContextMenuManager(0, 0, CXRect(0, 0, 1, 1));
    if (!g_pCursorAttachment) g_pCursorAttachment = new CCursorAttachment(0);
    if (!g_pSocialEditWnd) g_pSocialEditWnd = new CSocialEditWnd(0);
    if (!g_pInvSlotMgr) g_pInvSlotMgr = new CInvSlotMgr();   // 0x0063d6b4
    if (!g_pContainerMgr) g_pContainerMgr = new CContainerMgr();   // 0x0063d6b8
    if (!g_pChatManager) g_pChatManager = new CChatManager();   // 0x0063d5d0
    if (!g_pConfirmationDialog) g_pConfirmationDialog = new CConfirmationDialog(0);   // 0x0063d5d4
    if (!g_pFacePick) g_pFacePick = new CFacePick(0);
    if (!g_pItemDisplayWnd) g_pItemDisplayWnd = new CItemDisplayWnd(0);
    if (!g_pNoteWnd) g_pNoteWnd = new CNoteWnd(0);
    if (!g_pHelpWnd) g_pHelpWnd = new CHelpWnd(0);
    if (!g_pBookWnd) g_pBookWnd = new CBookWnd(0);
    if (!g_pFriendsWnd) g_pFriendsWnd = new CFriendsWnd(0);
    if (!g_pMusicPlayerWnd) {
        CMusicPlayerWnd* p = new CMusicPlayerWnd(0);   // 0x004285e3 (masked-bytes work)
        g_pMusicPlayerWnd = p;
        p->AutoStart(); // 0x004288c8
    }
    if (!g_pAlarmWnd) g_pAlarmWnd = new CAlarmWnd(0);   // 0x0063d610
    if (!g_pLoadskinWnd) g_pLoadskinWnd = new CLoadskinWnd(0);   // 0x0063d60c
    if (!g_pPetInfoWnd) g_pPetInfoWnd = new CPetInfoWnd(0);
    if (!g_pTrainWnd) g_pTrainWnd = new CTrainWnd(0);
    if (!g_pSkillsWnd) g_pSkillsWnd = new CSkillsWnd(0);   // 0x0063d5f8
    if (!g_pSkillsSelectWnd) g_pSkillsSelectWnd = new CSkillsSelectWnd(0);
    if (!g_pAAWnd) g_pAAWnd = new CAAWnd(0);
    if (!g_pGroupWnd) g_pGroupWnd = new CGroupWnd(0);
    if (!g_pRaidWnd) g_pRaidWnd = new CRaidWnd(0);
    if (!g_pRaidOptionsWnd) g_pRaidOptionsWnd = new CRaidOptionsWnd(0);
    if (!g_pBreathWnd) g_pBreathWnd = new CBreathWnd(0);   // 0x0063d620
    if (!g_pOptionsWnd) g_pOptionsWnd = new COptionsWnd(0);
    if (!g_pBuffWindow) g_pBuffWindow = new CBuffWindow(0);
    if (!g_pTargetWnd) g_pTargetWnd = new CTargetWnd(0);   // CTargetWnd ctor 0x0043770b
    if (!g_pColorPickerWnd) g_pColorPickerWnd = new CColorPickerWnd(0);   // 0x0063d62c
    if (!g_pHotButtonWnd) g_pHotButtonWnd = new CHotButtonWnd(0);
    if (!g_pPlayerWnd) g_pPlayerWnd = new CPlayerWnd(0);
    if (!g_pCastingWnd) g_pCastingWnd = new CCastingWnd(0);   // 0x0063d644
    if (!g_pCastSpellWnd) g_pCastSpellWnd = new CCastSpellWnd(0);
    if (!g_pSpellBookWnd) g_pSpellBookWnd = new CSpellBookWnd(0);
    if (!g_pInventoryWnd) g_pInventoryWnd = new CInventoryWnd(0);
    if (!g_pBankWnd) g_pBankWnd = new CBankWnd(0);   // 0x0063d654
    if (!g_pQuantityWnd) g_pQuantityWnd = new CQuantityWnd(0);   // 0x0063d658
    if (!g_pTextEntryWnd) g_pTextEntryWnd = new CTextEntryWnd(0);   // 0x0063d694; CTextEntryWnd ctor 0x004377db
    if (!g_pFileSelectionWnd) g_pFileSelectionWnd = new CFileSelectionWnd(0);   // 0x0063d698
    if (!g_pLootWnd) g_pLootWnd = new CLootWnd(0);
    if (!g_pActionsWnd) g_pActionsWnd = new CActionsWnd(0);
    if (!g_pMerchantWnd) g_pMerchantWnd = new CMerchantWnd(0);   // 0x0063d664
    if (!g_pTradeWnd) g_pTradeWnd = new CTradeWnd(0);
    if (!g_pBazaarWnd) g_pBazaarWnd = new CBazaarWnd(0);   // 0x004068b8 (masked-bytes work)
    if (!g_pBazaarSearchWnd) g_pBazaarSearchWnd = new CBazaarSearchWnd(0);
    if (!g_pGiveWnd) g_pGiveWnd = new CGiveWnd(0);
    if (!g_pSelectorWnd) g_pSelectorWnd = new CSelectorWnd(0);
    if (!g_pTrackingWnd) g_pTrackingWnd = new CTrackingWnd(0);
    if (!g_pInspectWnd) g_pInspectWnd = new CInspectWnd(0);
    if (!g_pFeedbackWnd) g_pFeedbackWnd = new CFeedbackWnd(0);   // 0x0063d688
    if (!g_pBugReportWnd) g_pBugReportWnd = new CBugReportWnd(0);   // 0x0063d68c
    if (!g_pVideoModesWnd) g_pVideoModesWnd = new CVideoModesWnd(0);
    if (!g_pCompassWnd) g_pCompassWnd = new CCompassWnd(0);
    if (!g_pPlayerNotesWnd) g_pPlayerNotesWnd = new CPlayerNotesWnd(0);   // 0x0063d6a0
    if (!g_pGemsGameWnd) g_pGemsGameWnd = new CGemsGameWnd(0);

    if ((char)g_pSelf->IsGameMaster && g_pEverQuest->NewUIReady) {
        if (!g_pPetitionQWnd) g_pPetitionQWnd = new CPetitionQWnd(0);
        if (!g_pSoulmarkWnd) g_pSoulmarkWnd = new CSoulmarkWnd(0);   // 0x0063d6b0
    }

    if (!g_pTimeLeftWnd && g_0x00807dcc > 0) {   // 0x0063d6a8
        CTimeLeftWnd* p = new CTimeLeftWnd(0, g_0x00807dcc);   // CTimeLeftWnd ctor 0x00437c5b
        g_pTimeLeftWnd = p;   // 0x0063d6a8
        p->Activate();   // Activate 0x00437d8b
    }

    g_pCXWndManager->UpdateChildAndSiblingInfo(); // 0x00809db4; 0x0059e720

    {
        CTextureAnimation* a = g_pSidlManager->FindAnimation(CXStr("A_InvEar")); // 0x00809dbc; 0x0059b290; 0x00604518
        if (a) a->Preload(); // 0x00596530
    }
    {
        CTextureAnimation* a = g_pSidlManager->FindAnimation(CXStr((const char*)"A_DragItem")); // 0x00809dbc; 0x0059b290; 0x005fcb00
        if (a) a->Preload(); // 0x00596530
    }
    {
        CTextureAnimation* a = g_pSidlManager->FindAnimation(CXStr((const char*)&strings_ASpellIcons)); // 0x00809dbc; 0x0059b290; 0x005fb6f4
        if (a) a->Preload(); // 0x00596530
    }
    {
        CTextureAnimation* a = g_pSidlManager->FindAnimation(CXStr("A_SpellBook01")); // 0x00809dbc; 0x0059b290; 0x00604508
        if (a) a->Preload(); // 0x00596530
    }
    {
        CTextureAnimation* a = g_pSidlManager->FindAnimation(CXStr("A_SpellBook02")); // 0x00809dbc; 0x0059b290; 0x006044f8
        if (a) a->Preload(); // 0x00596530
    }
    {
        CTextureAnimation* a = g_pSidlManager->FindAnimation(CXStr("A_SpellBook03")); // 0x00809dbc; 0x0059b290; 0x006044e8
        if (a) a->Preload(); // 0x00596530
    }
    {
        CTextureAnimation* a = g_pSidlManager->FindAnimation(CXStr("A_SpellBook04")); // 0x00809dbc; 0x0059b290; 0x006044d8
        if (a) a->Preload(); // 0x00596530
    }

    ReadViewportSettingFromINI();   // 0x004ffdf5
    UpdateCameraAfterModeSwitch(); // 0x004acb64
}
