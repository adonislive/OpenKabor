#include "CRaidWnd.h"
// 0x0049da8d CRaid_HandlePositionChange
// MMOBUGS's list (EQClasses.cpp:3236, HandlePositionChange(SCRaidMessage*)) names it; Mac's and PPC's strings have no
// name for it. Ours was HandleS2CRaidMessage2__. It moves a member to another group: it calls CRaidWnd::ChangePosition
// 0x00430a5f, then stores the member's new GroupNumber.

#include "Packets.h"   // RaidGeneral_Struct, the raid messages
#include "CRaid.h"
void CRaid::HandlePositionChange(int param1)   // 0x0049da8d
{
    int idx = FindPlayerIndex(((RaidGeneral_Struct*)param1)->leader_name); // 0x0049e6e2
    if (idx != -1) {
        ((*(CRaidWnd**)&g_pRaidWnd)->*(void (CRaidWnd::*)(char*, int, int, unsigned short, unsigned char))&CRaidWnd::ChangePosition)(   // 0x00430a5f (the definer takes char*, int, int, short, bool); cast kept on purpose (measured): the call without it, which converts the unsigned short and unsigned char fields to short and bool, builds 0 of 4
            Members[idx].Name,
            Members[idx].GroupNumber,
            (int)((RaidGeneral_Struct*)param1)->parameter,
            Members[idx].ClassValue,
            Members[idx].IsGroupLeader);
        Members[idx].GroupNumber = (int)((RaidGeneral_Struct*)param1)->parameter;
    }
}
