#include "CRaidWnd.h"

// 0x0049e644 CRaid_SetRaidLeader
// Mac (__ZN5CRaid13SetRaidLeaderEPc) and MMOBUGS's list (EQClasses.cpp:3302) name it; PPC's strings have no name for it.
// Ours was RaidGroupLeaderChange, an overload of RaidGroupLeaderChange 0x0049dae6. It copies the name to LeaderName and
// gives that member the rank "Raid Leader": it changes the raid's leader.

#include <string.h>  // strcpy (the real C runtime header)


#include "CRaid.h"
extern "C" char string_RaidLeader[];   // 0x00602324
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
void CRaid::SetRaidLeader(char* name)   // 0x0049e644
{
    char* p = LeaderName;
    int idx1 = FindPlayerIndex(p); // 0x0049e6e2
    int idx2 = FindPlayerIndex(name); // 0x0049e6e2
    strcpy(p, name);  // 0x005c63c0
    if (idx1 != -1) {
        if (Members[idx1].IsGroupLeader != 0)
            g_pRaidWnd->SetRaidMemberRank(Members[idx1].Name, "Group Leader", Members[idx1].GroupNumber); // 0x00430982; 0x00602330
        else
            g_pRaidWnd->SetRaidMemberRank(Members[idx1].Name, g_0x0062ffe0, Members[idx1].GroupNumber); // 0x00430982; 0x0062ffe0
    }
    if (idx2 != -1) {
        g_pRaidWnd->SetRaidMemberRank(Members[idx2].Name, string_RaidLeader, Members[idx2].GroupNumber); // 0x00430982; 0x00602324
    }
    UpdateOptionsWindow(); // 0x0049ea1c
}
