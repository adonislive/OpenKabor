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
#include "CPetInfoWnd.h"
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
#include "CMerchantWnd.h"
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
#include "CPlayerNotesWnd.h"
#include "CDisplay.h"
#include "CXWndManager.h"
// 0x004a7705 CDisplay_DeactivateMainUI

#include "CChatManager.h"
#include "CBankWnd.h"
// 0x004a7705
void CDisplay::DeactivateMainUI() {
    if (g_pSocialEditWnd) g_pSocialEditWnd->Deactivate();
    if (g_pInspectWnd) g_pInspectWnd->Deactivate();
    if (g_pTrackingWnd) g_pTrackingWnd->Deactivate();
    if (g_pGemsGameWnd) g_pGemsGameWnd->Deactivate();
    if (g_pBazaarWnd) g_pBazaarWnd->Deactivate();
    if (g_pBazaarSearchWnd) g_pBazaarSearchWnd->Deactivate();
    if (g_pTradeWnd) g_pTradeWnd->Deactivate();
    if (g_pGiveWnd) g_pGiveWnd->Deactivate();
    if (g_pMerchantWnd) g_pMerchantWnd->Deactivate();
    if (g_pLootWnd) g_pLootWnd->Deactivate(1); // 0x00426559
    if (g_pBankWnd) g_pBankWnd->Deactivate(0); // 0x00404877
    if (g_pInventoryWnd) g_pInventoryWnd->Deactivate();
    if (g_pSpellBookWnd) g_pSpellBookWnd->Deactivate();
    if (g_pCastSpellWnd) g_pCastSpellWnd->Deactivate();
    if (g_pCastingWnd) g_pCastingWnd->Deactivate();
    if (g_pCursorAttachment) g_pCursorAttachment->Deactivate();
    if (g_pContextMenuManager) g_pContextMenuManager->Deactivate();
    if (g_pChatManager) g_pChatManager->Deactivate(); // 0x0063d5d0; 0x00410871
    if (g_pBuffWindow) g_pBuffWindow->Deactivate();
    if (g_pItemDisplayWnd) g_pItemDisplayWnd->Deactivate();
    if (g_pNoteWnd) g_pNoteWnd->Deactivate();
    if (g_pHelpWnd) g_pHelpWnd->Deactivate();
    if (g_pBookWnd) g_pBookWnd->Deactivate();
    if (g_pFriendsWnd) g_pFriendsWnd->Deactivate();
    if (g_pMusicPlayerWnd) g_pMusicPlayerWnd->Deactivate();
    if (g_pAlarmWnd) g_pAlarmWnd->Deactivate();
    if (g_pLoadskinWnd) g_pLoadskinWnd->Deactivate();
    if (g_pPetInfoWnd) g_pPetInfoWnd->Deactivate();
    if (g_pTrainWnd) g_pTrainWnd->Deactivate();
    if (g_pSkillsWnd) g_pSkillsWnd->Deactivate();
    if (g_pSkillsSelectWnd) g_pSkillsSelectWnd->Deactivate();
    if (g_pAAWnd) g_pAAWnd->Deactivate();
    if (g_pGroupWnd) g_pGroupWnd->Deactivate();
    if (g_pRaidWnd) g_pRaidWnd->Deactivate();
    if (g_pRaidOptionsWnd) g_pRaidOptionsWnd->Deactivate();
    if (g_pBreathWnd) g_pBreathWnd->Deactivate();
    if (g_pTargetWnd) g_pTargetWnd->Deactivate();
    if (g_pColorPickerWnd) g_pColorPickerWnd->Deactivate();
    if (g_pHotButtonWnd) g_pHotButtonWnd->Deactivate();
    if (g_pPlayerWnd) g_pPlayerWnd->Deactivate();
    if (g_pConfirmationDialog) g_pConfirmationDialog->Deactivate();   // 0x0063d5d4
    if (g_pFacePick) g_pFacePick->Deactivate();
    if (g_pQuantityWnd) g_pQuantityWnd->Deactivate();
    if (g_pTextEntryWnd) g_pTextEntryWnd->Deactivate();
    if (g_pFileSelectionWnd) g_pFileSelectionWnd->Deactivate();
    if (g_pActionsWnd) g_pActionsWnd->Deactivate();
    if (g_pSelectorWnd) g_pSelectorWnd->Deactivate();
    if (g_pCompassWnd) g_pCompassWnd->Deactivate();
    if (g_pPlayerNotesWnd) g_pPlayerNotesWnd->Deactivate();
    g_pCXWndManager->CursorMode = 0;   // 0x00809db4
}
