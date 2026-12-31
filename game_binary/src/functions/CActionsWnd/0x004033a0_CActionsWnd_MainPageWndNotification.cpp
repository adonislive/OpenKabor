#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "CCursorAttachment.h"
#include "EQPlayer.h"
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
// 0x004033a0 CActionsWnd_MainPageWndNotification — __thiscall RET 12

extern "C" {
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
    extern int g_0x0062ffe0;     // EmptyStringValue (defined in EQ_Main_data.cpp)
}

#include "CEverQuest.h"



#pragma optimize("y", off)
#include "CActionsWnd.h"
#include "CButtonWnd.h"
int CActionsWnd::MainPageWndNotification(CXWnd* sourceWindow, unsigned int notificationType, void*)   // 0x004033a0
{
    int zero = 0;
    int result = zero;
    int cursorSlot = 5;

    if (notificationType == 1) {
        if (sourceWindow == WhoButton) {
            if (passed_solo != (char)zero) goto done;
            g_pEverQuest->Who((char*)((int)&g_0x0062ffe0)); // 0x0052f614
            goto done;
        }
        if (sourceWindow == InviteButton) {
            if (g_pSelf->IsInvited()) goto done; // 0x0050c209
            g_pEverQuest->Invite(); // 0x005302c1
            goto done;
        }
        if (sourceWindow == FollowButton) {
            if (!g_pSelf->IsInvited()) goto done; // 0x0050c209
            g_pEverQuest->AcceptGroupInvite(); // 0x0053069c
            goto done;
        }
        if (sourceWindow == DisbandButton) {
            g_pEverQuest->Disband(); // 0x00530829
            goto done;
        }
        if (sourceWindow == CampButton) {
            g_pEverQuest->Camp(); // 0x00530c7b
            goto done;
        }
        if (sourceWindow == SitButton) {
            if (g_pSelf->StandingState == 0x6e) goto done;
        } else if (sourceWindow == StandButton) {
            if (g_pSelf->StandingState != 0x6e) goto done;
        } else if (sourceWindow == RunButton) {
            g_RunMode = 1;   // 0x0079856d
            goto done;
        } else if (sourceWindow == WalkButton) {
            g_RunMode = (char)zero;   // 0x0079856d
            goto done;
        } else {
            result = -1;
            goto done;
        }
        g_pEverQuest->Sit(); // 0x00530bd1
        goto done;
    }

    if (notificationType == 0x16) {
        if (g_pCursorAttachment->IsOkToActivate(cursorSlot)) { // 0x0063d640; 0x00419444
            if (sourceWindow == WhoButton) {
                g_pCursorAttachment->Activate((CTextureAnimation*)(zero), cursorSlot, zero, -1);   // 0x0063d640; 0x00418abb
            } else if (sourceWindow == InviteButton) {
                goto act1;
            } else if (sourceWindow == FollowButton) {
                act1:
                g_pCursorAttachment->Activate((CTextureAnimation*)(zero), cursorSlot, 1, -1);   // 0x0063d640; 0x00418abb
            } else if (sourceWindow == DisbandButton) {
                g_pCursorAttachment->Activate((CTextureAnimation*)(zero), cursorSlot, 2, -1);   // 0x0063d640; 0x00418abb
            } else if (sourceWindow == CampButton) {
                g_pCursorAttachment->Activate((CTextureAnimation*)(zero), cursorSlot, 3, -1);   // 0x0063d640; 0x00418abb
            } else if (sourceWindow == SitButton) {
                goto act4;
            } else if (sourceWindow == StandButton) {
                act4:
                g_pCursorAttachment->Activate((CTextureAnimation*)(zero), cursorSlot, 4, -1);   // 0x0063d640; 0x00418abb
            } else if (sourceWindow == RunButton) {
                goto act5;
            } else if (sourceWindow == WalkButton) {
                act5:
                g_pCursorAttachment->Activate((CTextureAnimation*)(zero), cursorSlot, cursorSlot, -1);   // 0x0063d640; 0x00418abb
            } else {
                result = -1;
            }
            goto done;
        }
    }

    result = -1;
done:
    return result;
}
#pragma optimize("", on)
