#include "CBankWnd.h"
#include "CVideoModesWnd.h"
#include "CTrainWnd.h"
#include "CTradeWnd.h"
#include "CTrackingWnd.h"
#include "CSpellBookWnd.h"
#include "CSocialEditWnd.h"
#include "COptionsWnd.h"
#include "CNoteWnd.h"
#include "CLootWnd.h"
#include "CItemDisplayWnd.h"
#include "CInventoryWnd.h"
#include "CInspectWnd.h"
#include "CHelpWnd.h"
#include "CGemsGameWnd.h"
#include "CFacePick.h"
#include "CContextMenuManager.h"
#include "CBookWnd.h"
#include "CBazaarWnd.h"
#include "CBazaarSearchWnd.h"
#include "CAAWnd.h"
#include "CCursorAttachment.h"
#include "CQuantityWnd.h"
#include "CMerchantWnd.h"
#include "CSkillsWnd.h"
#include "CFeedbackWnd.h"
#include "CBugReportWnd.h"
#include "CTextEntryWnd.h"
#include "CFileSelectionWnd.h"
#include "CSidlScreenWnd.h"
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
#include "CDisplay.h"
class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager

#include "CContainerMgr.h"



#include "EQMisc.h"   // g_WaitingForServerAck
// 0x004a7a7c
void CDisplay::NewUIProcessEscape()
{
    int zero = 0;
    CXWnd* activeWindow;

    if (g_WaitingForServerAck == zero) {
        activeWindow = g_pContextMenuManager;            // Windows
        if (g_pContextMenuManager->IsVisible == zero) {
            if (g_pCursorAttachment->RemoveAttachment()) return; // 0x00419474
            activeWindow = g_pGemsGameWnd;        // Gems
            if (g_pGemsGameWnd->GameActive == zero
              && (activeWindow = g_pItemDisplayWnd, g_pItemDisplayWnd->IsActivated == zero)   // ItemDisplay
              && (activeWindow = g_pQuantityWnd, g_pQuantityWnd->Activated == zero)) { // Quantity
                if (g_pTextEntryWnd->Activated != zero) { g_pTextEntryWnd->Callback(zero) /* Callback 0x00437a7f */; return; }
                if (g_pFileSelectionWnd->Activated != zero) { g_pFileSelectionWnd->Callback(zero); return; } // 0x0041b382
                activeWindow = g_pInspectWnd;    // Inspect
                if (g_pInspectWnd->Activated == zero) {
                    if (g_pBankWnd->Activated != zero) { g_pBankWnd->Deactivate(1); /* 0x00404877 */ return; }
                    activeWindow = g_pMerchantWnd; // Merchant
                    if (g_pMerchantWnd->Activated == zero
                      && (activeWindow = g_pLootWnd, g_pLootWnd->Activated == zero)   // Loot
                      && (activeWindow = g_pTradeWnd, g_pTradeWnd->Activated == zero)   // Trade
                      && (activeWindow = g_pTrackingWnd, g_pTrackingWnd->Activated == zero)   // Tracking
                      && (activeWindow = g_pBookWnd, g_pBookWnd->Activated == zero)   // Book
                      && (activeWindow = g_pNoteWnd, g_pNoteWnd->Activated == zero)) { // Note
                        if (g_pHelpWnd->Activated != zero) {
                            g_pHelpWnd->Deactivate();
                            g_pHelpWnd->StoreIniVis();   // 0x005701e0
                            return;
                        }
                        activeWindow = g_pFacePick; // FacePick
                        if (g_pFacePick->Activated == zero
                          && (activeWindow = g_pAAWnd, g_pAAWnd->Activated == zero)   // AA
                          && (activeWindow = g_pSkillsWnd, g_pSkillsWnd->Activated == zero)) { // Skills
                            if (g_pContainerMgr->CloseAllContainers()) return; /* 0x00416a43 */   // 0x0063d6b8
                            activeWindow = g_pOptionsWnd; // Options
                            if (g_pOptionsWnd->Activated == zero
                              && (activeWindow = g_pSpellBookWnd, g_pSpellBookWnd->Activated == zero)   // SpellBook
                              && (activeWindow = g_pTrainWnd, g_pTrainWnd->Activated == zero)   // Train
                              && (activeWindow = g_pSocialEditWnd, g_pSocialEditWnd->Activated == zero)   // SocialEdit
                              && (activeWindow = g_pInventoryWnd, g_pInventoryWnd->Activated == zero)   // Inventory
                              && (activeWindow = g_pFeedbackWnd, g_pFeedbackWnd->Activated == zero)   // Feedback
                              && (g_pBugReportWnd->Activated == zero)                                // BugReport (no assign)
                              && (activeWindow = g_pVideoModesWnd, g_pVideoModesWnd->Activated == zero)   // VideoModes
                              && (activeWindow = g_pBazaarSearchWnd, g_pBazaarSearchWnd->Activated == zero)   // BazaarSearch
                              && (activeWindow = g_pBazaarWnd, g_pBazaarWnd->Activated == zero)) { // Bazaar
                                return;
                            }
                        }
                    }
                }
            }
        }
        activeWindow->Deactivate();
    }
}
