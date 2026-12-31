
// 0x0049dcc4 CRaid_HandleRemoveLooter
// MMOBUGS's list (EQClasses.cpp:3257) names it; Mac's and PPC's strings have no name for it. Ours was AddLooterToList1,
// but it removes the name that message 0x4260 action 0x18 sends from LooterNames, then calls UpdateOptionsWindow
// 0x0049ea1c.

#include <string.h>  // memset (the real C runtime header)
extern "C" int __cdecl UTF8_stricmp(char*, char*);   // 0x00555d15

#include "CRaid.h"
void CRaid::HandleRemoveLooter(char* name)   // 0x0049dcc4
{
    for (int i = 0; i < 9; i++) {
        if (UTF8_stricmp(LooterNames[i], name) == 0) {   // 0x00555d15
            memset(LooterNames[i], 0, sizeof(LooterNames[i]));  // 0x005c6810
        }
    }
    UpdateOptionsWindow(); // 0x0049ea1c
}
