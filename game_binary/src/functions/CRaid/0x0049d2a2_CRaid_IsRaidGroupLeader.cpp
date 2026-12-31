#include "EQ_PC.h"

// 0x0049d2a2 CRaid_IsRaidGroupLeader

#include "CRaid.h"
bool CRaid::IsRaidGroupLeader()   // 0x0049d2a2
{
    char* name = g_pCharInfo->Name;
    int idx = FindPlayerIndex(name); // 0x0049e6e2
    return Members[idx].IsGroupLeader;
}
