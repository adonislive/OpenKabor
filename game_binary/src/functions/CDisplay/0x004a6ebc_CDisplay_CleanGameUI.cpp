#include "CVideoModesWnd.h"
#include "CTrainWnd.h"
#include "CTradeWnd.h"
#include "CTrackingWnd.h"
#include "CTargetWnd.h"
#include "CSpellBookWnd.h"
#include "CSocialEditWnd.h"
#include "CSkillsSelectWnd.h"
#include "CSelectorWnd.h"
#include "CRaidWnd.h"
#include "CRaidOptionsWnd.h"
#include "CPlayerWnd.h"
#include "CPetitionQWnd.h"
#include "CPetInfoWnd.h"
#include "COptionsWnd.h"
#include "CNoteWnd.h"
#include "CMusicPlayerWnd.h"
#include "CLootWnd.h"
#include "CItemDisplayWnd.h"
#include "CInventoryWnd.h"
#include "CInspectWnd.h"
#include "CHotButtonWnd.h"
#include "CHelpWnd.h"
#include "CGroupWnd.h"
#include "CGiveWnd.h"
#include "CGemsGameWnd.h"
#include "CFriendsWnd.h"
#include "CFacePick.h"
#include "CCursorAttachment.h"
#include "CContextMenuManager.h"
#include "CCompassWnd.h"
#include "CCastSpellWnd.h"
#include "CBuffWindow.h"
#include "CBookWnd.h"
#include "CBazaarWnd.h"
#include "CBazaarSearchWnd.h"
#include "CActionsWnd.h"
#include "CAAWnd.h"
#include "CChatManager.h"
// 0x004a6ebc CDisplay::CleanGameUI -- named-local zero recipe from
// solved 0x0053b28f CEverQuest::SetDefaultGameValues (int zero = 0; used in
// compares AND stores -> zero enters the VARIABLE list, const nodes drop a slot)
#include "CDisplay.h"
#include "CMerchantWnd.h"
#include "CBankWnd.h"
#include "CCastingWnd.h"
#include "CAlarmWnd.h"
#include "CLoadskinWnd.h"
#include "CSkillsWnd.h"
#include "CBreathWnd.h"
#include "CColorPickerWnd.h"
#include "CConfirmationDialog.h"
#include "CQuantityWnd.h"
#include "CTextEntryWnd.h"
#include "CFileSelectionWnd.h"
#include "CFeedbackWnd.h"
#include "CBugReportWnd.h"
#include "CSoulmarkWnd.h"
#include "CPlayerNotesWnd.h"
#include "CTimeLeftWnd.h"
#include "CContainerMgr.h"
#include "CInvSlotMgr.h"


extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager



#pragma optimize("s", on)
// 0x004a6ebc
void CDisplay::CleanGameUI()
{




    if (g_pInspectWnd) { delete g_pInspectWnd; g_pInspectWnd = 0; }
    if (g_pTrackingWnd) { delete g_pTrackingWnd; g_pTrackingWnd = 0; }
    if (g_pGemsGameWnd) { delete g_pGemsGameWnd; g_pGemsGameWnd = 0; }
    if (g_pBazaarWnd) { delete g_pBazaarWnd; g_pBazaarWnd = 0; }
    if (g_pBazaarSearchWnd) { delete g_pBazaarSearchWnd; g_pBazaarSearchWnd = 0; }
    if (g_pGiveWnd) { delete g_pGiveWnd; g_pGiveWnd = 0; }
    if (g_pTradeWnd) { delete g_pTradeWnd; g_pTradeWnd = 0; }
    if (g_pMerchantWnd) { delete g_pMerchantWnd; g_pMerchantWnd = 0; }
    if (g_pLootWnd) { delete g_pLootWnd; g_pLootWnd = 0; }
    if (g_pBankWnd) { delete g_pBankWnd; g_pBankWnd = 0; }
    if (g_pInventoryWnd) { delete g_pInventoryWnd; g_pInventoryWnd = 0; }
    if (g_pSpellBookWnd) { delete g_pSpellBookWnd; g_pSpellBookWnd = 0; }
    if (g_pCastSpellWnd) { delete g_pCastSpellWnd; g_pCastSpellWnd = 0; }
    if (g_pCastingWnd) { delete g_pCastingWnd; g_pCastingWnd = 0; }
    if (g_pBuffWindow) { delete g_pBuffWindow; g_pBuffWindow = 0; }
    if (g_pItemDisplayWnd) { delete g_pItemDisplayWnd; g_pItemDisplayWnd = 0; }
    if (g_pNoteWnd) { delete g_pNoteWnd; g_pNoteWnd = 0; }
    if (g_pHelpWnd) { delete g_pHelpWnd; g_pHelpWnd = 0; }
    if (g_pBookWnd) { delete g_pBookWnd; g_pBookWnd = 0; }
    if (g_pFriendsWnd) { delete g_pFriendsWnd; g_pFriendsWnd = 0; }
    if (g_pMusicPlayerWnd) { delete g_pMusicPlayerWnd; g_pMusicPlayerWnd = 0; }
    if (g_pAlarmWnd) { delete g_pAlarmWnd; g_pAlarmWnd = 0; }
    if (g_pLoadskinWnd) { delete g_pLoadskinWnd; g_pLoadskinWnd = 0; }
    if (g_pPetInfoWnd) { delete g_pPetInfoWnd; g_pPetInfoWnd = 0; }
    if (g_pTrainWnd) { delete g_pTrainWnd; g_pTrainWnd = 0; }
    if (g_pSkillsWnd) { delete g_pSkillsWnd; g_pSkillsWnd = 0; }
    if (g_pSkillsSelectWnd) { delete g_pSkillsSelectWnd; g_pSkillsSelectWnd = 0; }
    if (g_pAAWnd) { delete g_pAAWnd; g_pAAWnd = 0; }
    if (g_pGroupWnd) { delete g_pGroupWnd; g_pGroupWnd = 0; }
    if (g_pRaidWnd) { delete g_pRaidWnd; g_pRaidWnd = 0; }
    if (g_pRaidOptionsWnd) { delete g_pRaidOptionsWnd; g_pRaidOptionsWnd = 0; }
    if (g_pBreathWnd) { delete g_pBreathWnd; g_pBreathWnd = 0; }
    if (g_pTargetWnd) { delete g_pTargetWnd; g_pTargetWnd = 0; }
    if (g_pColorPickerWnd) { delete g_pColorPickerWnd; g_pColorPickerWnd = 0; }
    if (g_pHotButtonWnd) { delete g_pHotButtonWnd; g_pHotButtonWnd = 0; }
    if (g_pPlayerWnd) { delete g_pPlayerWnd; g_pPlayerWnd = 0; }
    if (g_pFacePick) { delete g_pFacePick; g_pFacePick = 0; }
    if (g_pOptionsWnd) { delete g_pOptionsWnd; g_pOptionsWnd = 0; }
    if (g_pConfirmationDialog) { delete g_pConfirmationDialog; g_pConfirmationDialog = 0; }   // 0x0063d5d4
    if (g_pCursorAttachment) { delete g_pCursorAttachment; g_pCursorAttachment = 0; }
    if (g_pQuantityWnd) { delete g_pQuantityWnd; g_pQuantityWnd = 0; }
    if (g_pTextEntryWnd) { delete g_pTextEntryWnd; g_pTextEntryWnd = 0; }
    if (g_pFileSelectionWnd) { delete g_pFileSelectionWnd; g_pFileSelectionWnd = 0; }
    if (g_pActionsWnd) { delete g_pActionsWnd; g_pActionsWnd = 0; }
    if (g_pSelectorWnd) { delete g_pSelectorWnd; g_pSelectorWnd = 0; }
    if (g_pSocialEditWnd) { delete g_pSocialEditWnd; g_pSocialEditWnd = 0; }
    if (g_pFeedbackWnd) { delete g_pFeedbackWnd; g_pFeedbackWnd = 0; }
    if (g_pBugReportWnd) { delete g_pBugReportWnd; g_pBugReportWnd = 0; }
    if (g_pVideoModesWnd) { delete g_pVideoModesWnd; g_pVideoModesWnd = 0; }
    if (g_pPetitionQWnd) { delete g_pPetitionQWnd; g_pPetitionQWnd = 0; }
    if (g_pSoulmarkWnd != 0) { delete g_pSoulmarkWnd; g_pSoulmarkWnd = 0; }
    if (g_pCompassWnd != 0) { delete g_pCompassWnd; g_pCompassWnd = 0; }
    if (g_pPlayerNotesWnd != 0) { delete g_pPlayerNotesWnd; g_pPlayerNotesWnd = 0; }
    if (g_pTimeLeftWnd != 0) { delete g_pTimeLeftWnd; g_pTimeLeftWnd = 0; }
    if (g_pChatManager != 0) {   // 0x0063d5d0
        CChatManager* chat = g_pChatManager;   // 0x0063d5d0
        if (chat) {
            delete chat;   // ~CChatManager 0x004107d0, then operator delete 0x005c63b3
        }
        g_pChatManager = 0;   // 0x0063d5d0
    }
    if (g_pContextMenuManager) { delete g_pContextMenuManager; g_pContextMenuManager = 0; }
    if (g_pContainerMgr) { delete g_pContainerMgr; g_pContainerMgr = 0; }   // 0x0063d6b8
    if (g_pInvSlotMgr) { delete g_pInvSlotMgr; g_pInvSlotMgr = 0; }   // 0x0063d6b4
}







