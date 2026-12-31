#include "EQ_PC.h"
#include "StringTable.h"   // the constants this file now names
// 0x0049dffc CRaid_SendLeadershipChange
extern "C" unsigned char g_0x008092d8;

#include "CEverQuest.h"


#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CRaid::SendLeadershipChange(char* targetName)   // 0x0049dffc
{
    if (!g_bNewUI)
        return;
    if (!((char)State & 4))
        return;
    if (!IsRaidLeader()) // 0x0049d29b
        return;
    if (!targetName) {
        int idx = TargetIndex;
        if (idx < 0)
            return;
        char* name = Members[idx].Name;
        if (!*name)
            return;
        SendRaidMsg(0x14, g_pCharInfo->Name, name, 0);   // 0x0049e9b3
    } else {
        if (IsRaidMember(targetName)) { // 0x0049e71f
            SendRaidMsg(0x14, g_pCharInfo->Name, targetName, 0);   // 0x0049e9b3
        } else {
            char buf[512];
            build_token_string_PARAM((char*)(buf), (int)(STR_IS_NOT_IN_YOUR_RAID), targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(buf); // 0x005380fd
        }
    }
}
