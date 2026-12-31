#include "CRaidWnd.h"
#include "CListWnd.h"
// 0x0042fc89 CRaidWnd::CRaidWnd
// __thiscall(this, CXWnd* parent) -> this, RET 4, this=ESI
// SEH __EH_prolog cookie 0x5d97e0
// Twin: CGroupWnd::CGroupWnd (base ctor overload 0x0056e1e0), CRaidOptionsWnd::CRaidOptionsWnd (two-list setup)



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x0042fc89 CRaidWnd::CRaidWnd
CRaidWnd::CRaidWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr((const char*)"RaidWindow"), -1, 0)   // 0x005fe05c
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        Activated = 0;
        PlayerList = (CListWnd*)GetChildItem(CXStr("RAID_PlayerList"));   // 0x005fe1a8
        PlayerListLabel     = (CLabel*)GetChildItem(CXStr("RAID_PlayerListLabel"));   // 0x005fe190
        NotInGroupPlayerList = (CListWnd*)GetChildItem(CXStr("RAID_NotInGroupPlayerList"));   // 0x005fe174
        NotInGroupPlayerListLabel     = (CLabel*)GetChildItem(CXStr("RAID_NotInGroupPlayerListLabel"));   // 0x005fe154
        PlayerCountLabel     = (CLabel*)GetChildItem(CXStr("RAID_PlayerCountLabel"));   // 0x005fe13c
        LevelAverageLabel     = (CLabel*)GetChildItem(CXStr("RAID_LevelAverageLabel"));   // 0x005fe124
        RaidInviteButton     = (CButtonWnd*)GetChildItem(CXStr("Raid_InviteButton"));   // 0x005fe110
        RaidDisbandButton     = (CButtonWnd*)GetChildItem(CXStr("Raid_DisbandButton"));   // 0x005fe0fc
        RaidAcceptButton     = (CButtonWnd*)GetChildItem(CXStr("Raid_AcceptButton"));   // 0x005fe0e8
        RaidDeclineButton     = (CButtonWnd*)GetChildItem(CXStr("Raid_DeclineButton"));   // 0x005fe0d4
        RaidMakeLeaderButton     = (CButtonWnd*)GetChildItem(CXStr("Raid_MakeLeaderButton"));   // 0x005fe0bc
        RaidOptionsButton     = (CButtonWnd*)GetChildItem(CXStr("Raid_OptionsButton"));   // 0x005fe0a8
        RaidAddLooterButton     = (CButtonWnd*)GetChildItem(CXStr("Raid_AddLooterButton"));   // 0x005fe090
        RaidRemoveLooterButton     = (CButtonWnd*)GetChildItem(CXStr("Raid_RemoveLooterButton"));   // 0x005fe078
        PlayerList->SetColors(-1, 0xffffff00, 0xff808080);
        PlayerList->SetColumnJustification(0, 1);
        PlayerList->SetColumnJustification(1, 0);
        PlayerList->SetColumnJustification(2, 1);
        PlayerList->SetColumnJustification(3, 0);
        PlayerList->SetColumnJustification(4, 0);
        PlayerList->HeaderTextColor = 0xff8aa3ff;
        PlayerList->ColumnsSizable = 1;
        NotInGroupPlayerList->SetColors(-1, 0xffffff00, 0xff808080);
        NotInGroupPlayerList->SetColumnJustification(0, 1);
        NotInGroupPlayerList->SetColumnJustification(1, 0);
        NotInGroupPlayerList->SetColumnJustification(2, 1);
        NotInGroupPlayerList->SetColumnJustification(3, 0);
        NotInGroupPlayerList->SetColumnJustification(4, 0);
        NotInGroupPlayerList->HeaderTextColor = 0xff8aa3ff;
        NotInGroupPlayerList->ColumnsSizable = 1;
        Unknown1F8 = 0;
        LastUpdateTime = 0;
        InitializeClassColors();   // 0x0043182f
    }
}
