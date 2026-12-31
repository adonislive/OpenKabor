#include "CRaidWnd.h"
// 0x0049dae6 CRaid_RaidGroupLeaderChange
extern "C" void g_0x0062ffe0();
#include "Packets.h"   // RaidGeneral_Struct, the raid messages
#include "CRaid.h"
void CRaid::RaidGroupLeaderChange(int param1)   // 0x0049dae6
{
    int groupIndex = (int)((RaidGeneral_Struct*)param1)->parameter;
    char* name = ((RaidGeneral_Struct*)param1)->leader_name;
    int newIdx = FindPlayerIndex(name); // 0x0049e6e2
    char* prevName = 0;
    if (newIdx == -1) return;
    int prevIdx = FindRaidGroupLeader(groupIndex); // 0x0049e743
    if (prevIdx != -1)
        prevName = Members[prevIdx].Name;
    Members[newIdx].IsGroupLeader = 1;
    g_pRaidWnd->ChangeRaidGroupLeader(name, groupIndex, prevName); // 0x00430d30
    int leaderIdx = FindPlayerIndex(LeaderName); // 0x0049e6e2
    if (prevIdx != -1) {
        Members[prevIdx].IsGroupLeader = 0;
        if (leaderIdx != prevIdx)
            g_pRaidWnd->SetRaidMemberRank( // 0x00430982
                Members[prevIdx].Name,
                (char*)&g_0x0062ffe0, groupIndex);
    }
    if (leaderIdx != newIdx)
        g_pRaidWnd->SetRaidMemberRank( // 0x00430982
            Members[newIdx].Name, "Group Leader", groupIndex);   // 0x00602330
}
