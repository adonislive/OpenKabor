#include "CRaidWnd.h"
#include "StringTable.h"   // the constants this file now names
// 0x0049d9da CRaid_RenameMember
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
extern "C" {
}

#include "CEverQuest.h"
#include "Packets.h"   // the raid message records
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CRaid::RenameMember(char* param)   // 0x0049d9da
{
    char* oldName = ((RaidGeneral_Struct*)param)->leader_name;
    int idx = FindPlayerIndex(oldName); // 0x0049e6e2
    if (idx != -1) {
        param = (char*)&((RaidGeneral_Struct*)param)->parameter;   // label: action 2 (rename) puts the new name where RaidGeneral_Struct has parameter, from +0x84; Server's raid records (RaidGeneral_Struct, RaidAddMember_Struct, RaidCreate_Struct) have no form with it
        strcpy(Members[idx].Name, param);  // 0x005c63c0
        char buf[512];
        build_token_string_PARAM((char*)(buf), (int)(STR_S_NAME_CHANGED_TO), oldName, param, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
        if (!_stricmp(LeaderName, oldName)) {  // 0x005ca3d0
            strcpy(LeaderName, param);  // 0x005c63c0
        }
        g_pRaidWnd->UpdateMemberName(param, oldName, Members[idx].GroupNumber); // 0x0043130a
    }
}
