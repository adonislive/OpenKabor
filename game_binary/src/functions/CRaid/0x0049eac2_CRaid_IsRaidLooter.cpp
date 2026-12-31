extern "C" int UTF8_stricmp(char*, char*);   // 0x00555d15

// 0x0049eac2 CRaid_IsRaidLooter
// MMOBUGS's list (EQClasses.cpp:3329, same signature) names it; Mac's and PPC's strings have no name for it. Ours was
// IsPlayerInRaidLooterList. It returns 1 if the name is in LooterNames, otherwise 0.
#include "CRaid.h"
bool CRaid::IsRaidLooter(char* playerName)   // 0x0049eac2
{
    int i = 0;
    for (; i < 9; i++) {
        if (LooterNames[i][0] == 0)
            continue;
        if (UTF8_stricmp(playerName, LooterNames[i]) == 0)   // 0x00555d15
            return 1;
    }
    return 0;
}
