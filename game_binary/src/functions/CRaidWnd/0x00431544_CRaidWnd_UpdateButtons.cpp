#include "CRaidWnd.h"
#include "CButtonWnd.h"
#include "EQPlayer.h"
#include "CRaid.h"
// 0x00431544 CRaidWnd_UpdateButtons
// Mac (__ZN8CRaidWnd13UpdateButtonsEv), PPC (UpdateButtons__8CRaidWndFv) and MMOBUGS's list (EQClasses.h:3859,
// EQClasses.cpp:2534); ours: UpdateRaidWindowUI. It shows, hides, enables and disables the raid buttons from the raid's
// state. Callers: Init 0x0042ff98, OnProcessFrame 0x00431502.
// __thiscall, this=ESI, EBP=0 cache, EBX=1 cache, EDI=&g_RaidInfo (0x007914d0)

#include "CXWnd.h"



void CRaidWnd::UpdateButtons()   // 0x00431544
{
    if ((int)SidlPiece == 0) return;
    if (RaidAcceptButton == 0) return;
    if (RaidDeclineButton == 0) return;

    RaidMakeLeaderButton->IsEnabled = 0;
    RaidOptionsButton->IsEnabled = g_RaidInfo.IsInRaid(); // 0x0049d260
    if (g_RaidInfo.IsInvited() != 0) { // 0x0049d26c
        ((CXWnd*)RaidAcceptButton)->Show(1, 1); // 0x00572310
        ((CXWnd*)RaidDeclineButton)->Show(1, 1); // 0x00572310
        ((CXWnd*)RaidInviteButton)->Show(0, 1); // 0x00572310
        ((CXWnd*)RaidDisbandButton)->Show(0, 1); // 0x00572310
    } else {
        ((CXWnd*)RaidAcceptButton)->Show(0, 1); // 0x00572310
        ((CXWnd*)RaidDeclineButton)->Show(0, 1); // 0x00572310
        ((CXWnd*)RaidInviteButton)->Show(1, 1); // 0x00572310
        ((CXWnd*)RaidDisbandButton)->Show(1, 1); // 0x00572310
    }
    RaidDisbandButton->IsEnabled = g_RaidInfo.IsInRaid(); // 0x0049d260
    RaidInviteButton->IsEnabled = 0;

    EQPlayer* target = g_pTarget;
    if (target != 0 && (char)(target)->Type == 0 && target != g_pSelf) {
        CButtonWnd* p;
        if (g_RaidInfo.IsInRaid() == 0) { // 0x0049d260
            p = RaidInviteButton;
        } else {
            if (g_RaidInfo.IsRaidLeader() == 0) goto skip; // 0x0049d29b
            if (g_RaidInfo.GetNumRaidMembers() < 0x48) { // 0x0049e619
                RaidInviteButton->IsEnabled = 1;
            }
            p = RaidMakeLeaderButton;
        }
        p->IsEnabled = 1;
    }
skip:
    if (g_RaidInfo.IsInRaid() != 0 && g_RaidInfo.IsRaidLeader() != 0) { // 0x0049d260 ; 0x0049d29b
        RaidAddLooterButton->IsEnabled = 1;
        RaidRemoveLooterButton->IsEnabled = 1;
    } else {
        RaidAddLooterButton->IsEnabled = 0;
        RaidRemoveLooterButton->IsEnabled = 0;
    }
}
