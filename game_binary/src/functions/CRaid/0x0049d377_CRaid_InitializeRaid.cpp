#include "EQMisc.h"   // g_EverQuestinfo
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "CRaidWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"   // the real class
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
// 0x0049d377 CRaid_InitializeRaid
#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy, strcpy, strlen (the real C runtime header)
// UdpLibrary::UdpMisc::GetValue32 0x0049eb21 (UdpMisc.h)
extern "C" int UTF8_stricmp(char*, char*);                    // 0x00555d15; UTF8_stricmp


#include "StringTable.h"
#include "CEverQuest.h"

#include "CRaid.h"
extern "C" char string_RaidLeader[];   // 0x00602324
void CRaid::InitializeRaid(char* data)   // 0x0049d377
{
    char rankText[100];
    unsigned int state;
    int value;
    unsigned char playerClass;
    unsigned char level;

    state = State;
    if (g_pSelf->IsInvited()) { // 0x0050c209
        g_pSelf->SetInvited(0); // 0x0050c216
        g_InvitePending = 0;   // 0x007f6afa
        g_EverQuestinfo.InviterName[0] = 0;   // 0x007f6f7d
        g_EverQuestinfo.InviteParty[0] = 0;   // 0x007f6fbd
    }
    DetermineRaidChanges(data); // 0x0049e7ec
    g_pRaidWnd->ClearPlayerList(); // 0x004307eb
    ResetRaid(); // 0x0049e76b

    unsigned char* p = (unsigned char*)data + 4;   // label: message 0x4260, action 6: after the 4-byte action comes a packed stream (strings, 32-bit values read with UdpMisc::GetValue32, then the members), so a moving pointer reads it; no fixed record (Server's raid records have none for it)
    p += strlen((char*)p) + 1;  // 0x005c69d0
    Id = UdpLibrary::UdpMisc::GetValue32(p);
    p += 4;
    int count = UdpLibrary::UdpMisc::GetValue32(p);
    p += 4;
    MemberCount = count;
    int idx = 0;
    if (count > 0) {
        do {
            value = UdpLibrary::UdpMisc::GetValue32(p);
            p += 4;
            Members[idx].GroupNumber = value;
            strcpy(Members[idx].Name, (char*)p);  // 0x005c63c0
            p += strlen((char*)p) + 1;  // 0x005c69d0
            memcpy(&playerClass, p, 1);  // 0x005c6c50
            p += 1;
            memcpy(&level, p, 1);  // 0x005c6c50
            p += 1;
            Members[idx].Unknown00CA = (p[0] != 0);
            p += 1;
            Members[idx].IsGroupLeader = (p[0] != 0);
            p += 1;
            _itoa(level, Members[idx].PlayerLevel, 10);  // 0x005d65ab
            char* src = (g_pCharInfo->*(char* (EQ_Character::*)(unsigned short, unsigned short, int, int))&EQ_Character::KunarkClass)(playerClass, level, 0x18c, 1);   // 0x004bc06a (definer: int (unsigned short, unsigned short, unsigned char, char); the caller's form kept)
            strcpy(Members[idx].Class, src);  // 0x005c63c0
            Members[idx].ClassValue = playerClass;
            TotalLevels += level;
            MemberPresent[idx] = 1;
            if (Members[idx].IsGroupLeader != 0) {
                strcpy(rankText, "Group Leader");  // 0x005c63c0; 0x00602330
            } else {
                rankText[0] = 0;
            }
            (g_pRaidWnd->*(void (CRaidWnd::*)(char*, char*, char*, char*, int, unsigned short, char))&CRaidWnd::AddPlayertoList)(   // 0x0042fffa (CRaidWnd.h: (..., int, short, bool); the caller's types kept)
                rankText, Members[idx].Name, Members[idx].Class, Members[idx].PlayerLevel, value, playerClass, Members[idx].IsGroupLeader);
            idx++;
        } while (idx < MemberCount);
    }
    g_pRaidWnd->SetRaidCount(MemberCount); // 0x00430762

    LootType = UdpLibrary::UdpMisc::GetValue32(p);
    p += 4;
    count = UdpLibrary::UdpMisc::GetValue32(p);
    p += 4;
    if (count > 0) {
        // On purpose: a row pointer over LooterNames, not LooterNames[j]. The index form builds the row pointer
        // after the value store and in eax (eqgame: lea ecx before it); measured, both orders.
        char (*dst)[0x40] = LooterNames;   // row pointer on purpose, see above
        value = count;
        do {
            strcpy(*dst, (char*)p);  // 0x005c63c0
            p += strlen((char*)p) + 1;  // 0x005c69d0
            dst++;   // the next LooterNames row (on purpose, see above)
            value--;
        } while (value != 0);
    }
    UpdateOptionsWindow(); // 0x0049ea1c
    UpdateLevelAverage(); // 0x0049eaf5
    SetRaidLeader((char*)p);   // 0x0049e644
    State = 4;
    if (UTF8_stricmp(LeaderName, g_pCharInfo->Name) == 0) {   // 0x00555d15
        IsLeader = 1;
    }
    int found = FindPlayerIndex(LeaderName); // 0x0049e6e2
    if (found != -1) {
        g_pRaidWnd->SetRaidMemberRank( // 0x00430982
            Members[found].Name, string_RaidLeader,   // 0x00602324
            Members[found].GroupNumber);
    }
    if (!(state & 4)) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_JOINED_THE_RAID, 0), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    }
}
