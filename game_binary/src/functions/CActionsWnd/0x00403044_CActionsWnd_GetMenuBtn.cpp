#include "CActionsWnd.h"
#include "EQMisc.h"   // g_RunMode
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c: EQMisc.h's g_RunMode macro (0x0079856D) reads through it

// 0x00403044 CActionsWnd_GetMenuBtn
// Our descriptive name: GetActionButton. It returns the main page's button i: Who, Invite or Follow, Disband, Camp, Sit or Stand, Run or Walk. GetMenuBtn is the name in Mac, PPC and MMOBUGS's list (EQClasses.cpp, which also gives the CButtonWnd* return).

#include "EQPlayer.h"


CButtonWnd* CActionsWnd::GetMenuBtn(int index)   // 0x00403044
{
    CButtonWnd* result = 0;
    switch (index) {
    case 0:
        result = WhoButton;
        break;
    case 1:
        if (g_pSelf->IsInvited()) // 0x0050c209
            result = FollowButton;
        else
            result = InviteButton;
        break;
    case 2:
        result = DisbandButton;
        break;
    case 3:
        result = CampButton;
        break;
    case 4:
        if ((char)g_pSelf->StandingState == 0x6e)
            result = StandButton;
        else
            result = SitButton;
        break;
    case 5:
        if (g_RunMode == 1)   // 0x0079856d
            result = WalkButton;
        else
            result = RunButton;
        break;
    }
    return result;
}
