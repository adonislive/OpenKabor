#include "CRaidWnd.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_PC.h"   // the real class
// 0x0049d680 CRaid_AddRaidMember — isolated test
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "CEverQuest.h"
#include "Packets.h"   // RaidGeneral_Struct, the raid messages
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char string_CRaidAddRaidMemberFindOpenIndexReturn1[];   // 0x00602340
void CRaid::AddRaidMember(int param1)   // 0x0049d680
{
    if (MemberCount == 0x48) return;
    int idx = FindOpenIndex(); // 0x0049e731
    if (idx != -1) {
        RaidAddMember_Struct* src = (RaidAddMember_Struct*)param1;   // message 0x4260, action 0
        strcpy(Members[idx].Name, src->raidGen.leader_name);  // 0x005c63c0
        Members[idx].IsGroupLeader = src->isGroupLeader;
        Members[idx].GroupNumber = (int)src->raidGen.parameter;
        ++MemberCount;
        MemberPresent[idx] = 1;
        char rankBuf[100];
        if (Members[idx].IsGroupLeader)
            strcpy(rankBuf, "Group Leader");  // 0x005c63c0; 0x00602330
        else
            rankBuf[0] = 0;
        char* cn = (g_pCharInfo->*(char* (EQ_Character::*)(unsigned short, unsigned short, int, int))&EQ_Character::KunarkClass)(   // 0x004bc06a (definer: int (unsigned short, unsigned short, unsigned char, char))
            (unsigned short)src->_class,
            (unsigned short)src->level,
            0x18C, 1);
        strcpy(Members[idx].Class, cn);  // 0x005c63c0
        _itoa(  // 0x005d65ab
            src->level, Members[idx].PlayerLevel, 10);
        Members[idx].ClassValue = (unsigned short)src->_class;
        TotalLevels += src->level;
        UpdateLevelAverage(); // 0x0049eaf5
        ((*(CRaidWnd**)&g_pRaidWnd)->*(void (CRaidWnd::*)(char*, char*, char*, char*, int, unsigned short, unsigned char))&CRaidWnd::AddPlayertoList)(   // 0x0042fffa (definer: ..., int, short, bool)
            rankBuf, src->raidGen.leader_name, Members[idx].Class, Members[idx].PlayerLevel,
            (int)src->raidGen.parameter, (unsigned short)src->_class,
            Members[idx].IsGroupLeader);
        g_pRaidWnd->SetRaidCount(MemberCount); // 0x00430762
        char buf[512];
        build_token_string_PARAM((char*)(buf), (int)(STR_JOINED_THE_RAID), Members[idx].Name, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
    } else {
        fdebug(string_CRaidAddRaidMemberFindOpenIndexReturn1);   // 0x00564b10; 0x00602340
    }
}
