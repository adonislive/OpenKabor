#include "CListWnd.h"
#include "CSidlScreenWnd.h"
#include "CRaidWnd.h"
#include "CRaidOptionsWnd.h"
#include "CRaid.h"
// 0x004316ae CRaidWnd_WndNotification - t3: explicit local CXStr, no chaining

#include "CXStr.h"






int CRaidWnd::WndNotification(CXWnd* pWnd, unsigned int uiMessage, void* pData)   // 0x004316ae
{
    int result = 0;
    if ((int)SidlPiece) {
        result = 1;
        if ((*(unsigned int*)&uiMessage) == 1) {
            if (((void*)pWnd) == (void*)RaidAcceptButton) {
                g_RaidInfo.SendInviteResponse(1); // 0x0049debd
                return result;
            }
            if (((void*)pWnd) == (void*)RaidInviteButton) {
                g_RaidInfo.CreateInviteRaid(); // 0x0049dd01
                return result;
            }
            if (((void*)pWnd) == (void*)RaidDeclineButton) {
                g_RaidInfo.SendInviteResponse(0); // 0x0049debd
                return result;
            }
            if (((void*)pWnd) == (void*)RaidDisbandButton) {
                g_RaidInfo.RemoveRaidMember(); // 0x0049e0a6
                return result;
            }
            if (((void*)pWnd) == PlayerList) {
                CXStr text = PlayerList->GetItemText((int)pData, 1);   // 0x00578ed0
                g_RaidInfo.SetTargetRaidPlayer(((CXStr*)(&text))->operator char*()); // 0x00577e80 ; 0x0049d2c2
            }
            else if (((void*)pWnd) == NotInGroupPlayerList) {
                CXStr text = NotInGroupPlayerList->GetItemText((int)pData, 1);   // 0x00578ed0
                g_RaidInfo.SetTargetRaidPlayer(((CXStr*)(&text))->operator char*()); // 0x00577e80 ; 0x0049d2c2
            }
            else if (((void*)pWnd) == (void*)RaidMakeLeaderButton) {
                g_RaidInfo.SendLeadershipChange(0); // 0x0049dffc
            }
            else if (((void*)pWnd) == (void*)RaidOptionsButton) {
                if (g_pRaidOptionsWnd) {
                    g_pRaidOptionsWnd->Activate(); // 0x0042f8b2
                }
            }
            else if (((void*)pWnd) == (void*)RaidAddLooterButton) {
                g_RaidInfo.AddRaidLooter(); // 0x0049e1d6
            }
            else if (((void*)pWnd) == (void*)RaidRemoveLooterButton) {
                g_RaidInfo.RemoveRaidLooter(); // 0x0049e26f
            }
        }
        result = CSidlScreenWnd::WndNotification((CXWnd*)(((void*)pWnd)), (*(unsigned int*)&uiMessage), pData); // 0x0056e920
    }
    return result;
}
