#include "EQ_PC.h"

// 0x0049d628 CRaid_RaidCreated
// MMOBUGS's list (EQClasses.cpp:3221, RaidCreated(CreateRaidMessage*)) names it; Mac's and PPC's strings have no name
// for it. Ours was SetRaidLeader, Mac's and MMOBUGS's name for 0x0049e644. It handles message 0x4260 action 8: it
// stores State 4, Id and IsLeader and prints "You formed a raid".

#include "CEverQuest.h"

#include "StringTable.h"

#include "Packets.h"   // the raid message records
#include "CRaid.h"
void CRaid::RaidCreated(int* param)   // 0x0049d628
{
    SetRaidLeader(g_pCharInfo->Name); // 0x0049e644
    int val = (int)((RaidCreate_Struct*)param)->leader_id;   // message 0x4260, action 8
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(   // 0x007f9490; 0x00550efe
            (State = 4,
             Id = val,
             IsLeader = 1,
             STR_YOU_FORMED_A_RAID), 0),
        0x111, 1);
}
