#include "CRaidOptionsWnd.h"

// 0x0049dc80 CRaid_HandleAddLooter
// MMOBUGS's list (EQClasses.cpp:3248) names it; Mac's and PPC's strings have no name for it. Ours was AddLooterToList,
// as CRaidOptionsWnd::AddLooterToList 0x0042f8d7, which it calls first. It adds the name that message 0x4260 action 0x17
// sends to the options window's looter list and to the first free LooterNames entry.

#include <string.h>  // strcpy (the real C runtime header)


#include "CRaid.h"
void CRaid::HandleAddLooter(char* name)   // 0x0049dc80
{
    g_pRaidOptionsWnd->AddLooterToList(name); // 0x0042f8d7
    int i = 0;
    for (; i < 9; i++) {
        if (LooterNames[i][0] == 0) {
            strcpy(LooterNames[i], name);  // 0x005c63c0
            goto done;
        }
    }
done:;
}
