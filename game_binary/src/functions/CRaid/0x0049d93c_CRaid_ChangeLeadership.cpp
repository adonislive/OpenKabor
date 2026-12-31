#include "EQ_PC.h"
#include "StringTable.h"   // the constants this file now names

// 0x0049d93c CRaid_ChangeLeadership

extern "C" int __cdecl UTF8_stricmp(char*, char*);  // 0x00555d15; UTF8_stricmp

#include "CEverQuest.h"

#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CRaid::ChangeLeadership(char* newLeader)   // 0x0049d93c
{
    char buf[0x200];
    SetRaidLeader(newLeader); // 0x0049e644
    if (UTF8_stricmp(newLeader, g_pCharInfo->Name) == 0) {   // 0x00555d15
        int zero = 0;
        build_token_string_PARAM((char*)(buf), (int)(STR_YOU_ARE_NOW_THE_LEADER_OF_THE), (char*)zero, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        IsLeader = 1;
    } else {
        int zero = 0;
        build_token_string_PARAM((char*)(buf), (int)(STR_IS_NOW_THE_LEADER_OF_YOUR_RAID), (char*)(LeaderName), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        IsLeader = zero;
    }
    g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
}
