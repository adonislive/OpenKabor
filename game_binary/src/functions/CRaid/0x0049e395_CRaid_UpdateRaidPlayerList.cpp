#include "CRaidWnd.h"
// 0x0049e395 CRaid_UpdateRaidPlayerList
#include <string.h>  // strcpy (the real C runtime header)
extern "C" unsigned char g_0x008092d8;
extern "C" int UTF8_stricmp(char*, char*);   // 0x00555d15

#include "CRaid.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" char string_RaidLeader[];   // 0x00602324
void CRaid::UpdateRaidPlayerList()   // 0x0049e395
{
    if (!g_bNewUI) return;
    char rankBuf[128];
    rankBuf[0] = 0;
    int i = 0;
    do {
        if (MemberPresent[i] == 1) {
            if (Members[i].IsGroupLeader)
                strcpy(rankBuf, "Group Leader");  // 0x005c63c0; 0x00602330
            if (UTF8_stricmp(Members[i].Name, LeaderName) == 0)   // 0x00555d15
                strcpy(rankBuf, string_RaidLeader);  // 0x005c63c0; 0x00602324
            ((*(CRaidWnd**)&g_pRaidWnd)->*(void (CRaidWnd::*)(char*, char*, char*, char*, int, unsigned short, unsigned char))&CRaidWnd::AddPlayertoList)(   // 0x0042fffa (definer: ..., int, short, bool)
                rankBuf, Members[i].Name, Members[i].Class, Members[i].PlayerLevel,
                Members[i].GroupNumber, Members[i].ClassValue, Members[i].IsGroupLeader);
            rankBuf[0] = 0;
        }
        i++;
    } while (i < 0x48);
    g_pRaidWnd->SetRaidCount(MemberCount); // 0x00430762
}
