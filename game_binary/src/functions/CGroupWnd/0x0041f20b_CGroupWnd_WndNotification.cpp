#include "CGroupWnd.h"
#pragma optimize("y", off)


#include "CEverQuest.h"


#include "CSidlScreenWnd.h"
int CGroupWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0041f20b
{
    if (msg == 1) {
        if ((int)sender == (int)FollowButton) {
            g_pEverQuest->AcceptGroupInvite(); // 0x0053069c
            return 1;
        }
        if ((int)sender == (int)InviteButton) {
            g_pEverQuest->Invite(); // 0x005302c1
            return 1;
        }
        if ((int)sender == (int)DeclineButton) {
            g_pEverQuest->Disband(); // 0x00530829
            return 1;
        }
        if ((int)sender == (int)DisbandButton) {
            g_pEverQuest->Disband(); // 0x00530829
            return 1;
        }
    }
    else if (msg == 0x13 && (int)data == 0x32) {
        ShowPets ^= 1;
        UpdateButtons(); // 0x0041f06e
        UpdateContextMenu(); // 0x0041f41a
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
