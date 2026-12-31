#include "EQPlayer.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
// 0x0049e54c CRaid_HandleCreateInviteRaid
#include <string.h>  // strcpy (the real C runtime header)


#include "StringTable.h"

#include "CEverQuest.h"


#pragma optimize("y", off)
#include "Packets.h"   // RaidGeneral_Struct, the raid messages
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
// 0x0049e54c
void CRaid::HandleCreateInviteRaid(RaidGeneral_Struct* param1)   // 0x0049e54c; message 0x425F, actions 0 and 3
{
    char buf[512];
    char* name = param1->leader_name;
    build_token_string_PARAM((char*)(buf), (int)(STR_INVITES_YOU_TO_JOIN_A_RAID), name, 0, 0, 0, 0, 0, 0, 0, 0);
    g_pEverQuest->dsp_chat(buf); // 0x005380fd
    int flags = State;
    if (flags & 2) {
        SendRaidMsg(0x15, name, g_pSelf->Name, 0x13CA);   // 0x0049e9b3
        return;
    }
    if (flags & 4) {
        SendRaidMsg(0x15, name, g_pSelf->Name, 0x13C4);   // 0x0049e9b3
        return;
    }
    if (g_InvitePending) {   // 0x007f6afa
        SendRaidMsg(0x15, name, g_pSelf->Name, 0x2FE8);   // 0x0049e9b3
        return;
    }
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_TO_JOIN_THE_RAID_CLICK_THE, 0)); // 0x007f9490; 0x00550efe
    State = 2;
    strcpy(InviterName, name);  // 0x005c63c0
    if (param1->action == 3)
        InviterHasNoRaid = 1;
}
#pragma optimize("y", on)
