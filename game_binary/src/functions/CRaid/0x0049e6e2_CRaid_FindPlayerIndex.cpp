
// 0x0049e6e2 CRaid_FindPlayerIndex
// MMOBUGS's list (EQClasses.cpp:3305, same signature) names it; Mac's and PPC's strings have no name for it. Ours was
// FindRaidMemberIndex. It returns the Members index of the named player, or -1.

extern "C" int __cdecl UTF8_stricmp(char*, char*);   // 0x00555d15

#include "CRaid.h"
int CRaid::FindPlayerIndex(char* playerName)   // 0x0049e6e2
{
    if (MemberCount > 0) {
        int i = 0;
        for (; i < 0x48; i++) {
            if (Members[i].Name[0] == 0)
                continue;
            if (UTF8_stricmp(playerName, Members[i].Name) == 0)   // 0x00555d15
                return i;
        }
    }
    return -1;
}
