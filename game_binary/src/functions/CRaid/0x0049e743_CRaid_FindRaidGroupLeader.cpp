// 0x0049e743 CRaid_FindRaidGroupLeader
// MMOBUGS's list (EQClasses.cpp:3314, same signature) names it; Mac's and PPC's strings have no name for it. Ours was
// FindRaidMemberByGroupIndex. It returns the Members index of the group's member with IsGroupLeader set, the group's
// leader, or -1.
#include "CRaid.h"
int CRaid::FindRaidGroupLeader(int groupIndex)   // 0x0049e743
{
    int i = 0;
    do {
        if (Members[i].GroupNumber == groupIndex && Members[i].IsGroupLeader != 0)
            return i;
        i++;
    } while (i < 0x48);
    return -1;
}
