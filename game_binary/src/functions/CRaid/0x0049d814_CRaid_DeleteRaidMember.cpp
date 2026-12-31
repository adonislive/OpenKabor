#include "CRaidWnd.h"
#include "EQ_PC.h"
// 0x0049d814 CRaid_DeleteRaidMember
// Mac (__ZN5CRaid16DeleteRaidMemberEP13SCRaidMessage), PPC (DeleteRaidMember__5CRaidFP13SCRaidMessage) and MMOBUGS's
// list (EQClasses.cpp:3227) name it as this label did; the code and the file name had it cut off, DeleteRaidMembe.
#include <stdlib.h>  // atoi (the real C runtime header)
#include <string.h>  // memset (the real C runtime header)
extern "C" int UTF8_stricmp(char*, char*);   // 0x00555d15

#include "StringTable.h"

#include "CEverQuest.h"
#include "Packets.h"   // RaidGeneral_Struct, the raid messages
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CRaid::DeleteRaidMember(int param1)   // 0x0049d814
{
    char* name = ((RaidGeneral_Struct*)param1)->leader_name;
    if (UTF8_stricmp(name, g_pCharInfo->Name) == 0) {   // 0x00555d15
        ResetRaid(); // 0x0049e76b
        g_pRaidWnd->ClearPlayerList(); // 0x004307eb
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_WERE_REMOVED_FROM_THE_RAID, 0), // 0x007f9490; 0x00550efe
            0x111, 1);
    } else {
        int idx = FindPlayerIndex(name); // 0x0049e6e2
        if (idx == -1) return;
        MemberPresent[idx] = 0;
        --MemberCount;
        char* memberName = Members[idx].Name;
        g_pRaidWnd->RemovePlayerFromList( // 0x004305fc
            memberName, Members[idx].GroupNumber);
        g_pRaidWnd->SetRaidCount( // 0x00430762
            MemberCount);
        char* levelStr = Members[idx].PlayerLevel;
        TotalLevels -= atoi(levelStr);  // 0x005c67f6
        UpdateLevelAverage(); // 0x0049eaf5
        memset(&Members[idx], 0, sizeof(RaidMember));  // 0x005c6810
        char buf[512];
        build_token_string_PARAM((char*)(buf), (int)(STR_HAS_LEFT_THE_RAID), name, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
        UpdateOptionsWindow(); // 0x0049ea1c
    }
}
