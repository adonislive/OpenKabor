#include "CActionsWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
// 0x00403213 CActionsWnd_MainPageOnProcessFrame
// thiscall, returns 0

extern "C" char g_0x0079140c[64];      // GroupLeader name buffer
extern "C" int  compareStrings(const char* first, const char* second);  // 0x00404de7; compareStrings (the definer's parameter types)

#include "CXWnd.h"



#include "EQMisc.h"   // g_GroupLeader
int CActionsWnd::MainPageOnProcessFrame()   // 0x00403213
{
    if (g_pSelf->IsInvited() && ((CXWnd*)FollowButton)->IsVisible == 0) { // 0x0050c209
        ((CXWnd*)FollowButton)->Show(1, 1); // 0x00572310
        ((CXWnd*)InviteButton)->Show(0, 1); // 0x00572310
    } else if (!g_pSelf->IsInvited() && ((CXWnd*)InviteButton)->IsVisible == 0) { // 0x0050c209
        ((CXWnd*)InviteButton)->Show(1, 1); // 0x00572310
        ((CXWnd*)FollowButton)->Show(0, 1); // 0x00572310
    }

    if (g_pSelf->StandingState == 'n' && ((CXWnd*)StandButton)->IsVisible == 0) {
        ((CXWnd*)StandButton)->Show(1, 1); // 0x00572310
        ((CXWnd*)SitButton)->Show(0, 1); // 0x00572310
    } else if (g_pSelf->StandingState != 'n' && ((CXWnd*)SitButton)->IsVisible == 0) {
        ((CXWnd*)SitButton)->Show(1, 1); // 0x00572310
        ((CXWnd*)StandButton)->Show(0, 1); // 0x00572310
    }

    char g = g_RunMode;   // 0x0079856d
    if (g == 1) {
        if (((CXWnd*)WalkButton)->IsVisible == 0) {
            ((CXWnd*)WalkButton)->Show(1, 1); // 0x00572310
            ((CXWnd*)RunButton)->Show(0, 1); // 0x00572310
        }
    } else if (g == 0) {
        if (((CXWnd*)RunButton)->IsVisible == 0) {
            ((CXWnd*)RunButton)->Show(1, 1); // 0x00572310
            ((CXWnd*)WalkButton)->Show(0, 1); // 0x00572310
        }
    }

    char r = (g_GroupLeader[0] != 0 || g_pSelf->IsInvited()); // 0x0050c209
    ((CXWnd*)DisbandButton)->IsEnabled = r;
    ((CXWnd*)InviteButton)->IsEnabled = 0;

    if (g_pTarget != 0 && (char)g_pTarget->Type == 0 && g_pTarget != g_pSelf) {
        if (g_GroupLeader[0] == 0) {
            goto set140;
        } else if (compareStrings(g_GroupLeader, g_pCharInfo->Name) == 0) {   // 0x00404de7
            for (int member = 0; member < 5; member++) {
                if (g_GroupNames[member][0] == 0) goto set140;
            }
        }
    }
    goto done;
set140:
    ((CXWnd*)InviteButton)->IsEnabled = 1;
done:
    return 0;
}
