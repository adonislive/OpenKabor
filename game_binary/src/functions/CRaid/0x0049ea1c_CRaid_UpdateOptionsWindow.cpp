#include "CRaidOptionsWnd.h"

// 0x0049ea1c CRaid_UpdateOptionsWindow
extern "C" unsigned char g_0x008092d8;
extern "C" int __cdecl UTF8_stricmp(char*, char*);   // 0x00555d15


#include "CRaid.h"
#include "EQMisc.h"   // g_bNewUI
void CRaid::UpdateOptionsWindow()   // 0x0049ea1c
{
    if (!g_bNewUI) return;
    g_pRaidOptionsWnd->ClearLooterList(); // 0x0042f943
    char* ldr = LeaderName;
    if (*ldr)
        g_pRaidOptionsWnd->AddLooterToList(ldr); // 0x0042f8d7
    switch (LootType) {
    case 2: {
        int i = 0;
        do {
            if (Members[i].IsGroupLeader && MemberPresent[i] &&
                UTF8_stricmp(ldr, Members[i].Name) != 0)   // 0x00555d15
                g_pRaidOptionsWnd->AddLooterToList(Members[i].Name); // 0x0042f8d7
            i++;
        } while (i < 0x48);
        break;
    }
    case 3: {
        for (int j = 0; j < 9; j++) {
            if (LooterNames[j][0])
                g_pRaidOptionsWnd->AddLooterToList(LooterNames[j]); // 0x0042f8d7
        }
        break;
    }
    }
}
