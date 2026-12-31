
// 0x0049e71f CRaid_IsRaidMember
#include "CRaid.h"
bool CRaid::IsRaidMember(char* name)   // 0x0049e71f
{
    if (FindPlayerIndex(name) == -1) return 0; // 0x0049e6e2
    return 1;
}
