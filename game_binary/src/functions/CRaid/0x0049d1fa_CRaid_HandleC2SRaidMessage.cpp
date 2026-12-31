
// 0x0049d1fa CRaid_HandleC2SRaidMessage

#include "CEverQuest.h"


#include "Packets.h"   // RaidGeneral_Struct, the raid messages
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
// 0x0049d1fa
void CRaid::HandleC2SRaidMessage(RaidGeneral_Struct* param)   // 0x0049d1fa; message 0x425F in
{
    char buf[0x200];
    int zero = 0;
    int type = param->action;
    if (type == zero || type == 3) {
        HandleCreateInviteRaid(param); // 0x0049e54c
    } else if (type == 0x15) {
        build_token_string_PARAM((char*)(buf), (int)(param->parameter), param->leader_name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        g_pEverQuest->dsp_chat((char*)buf, 0x111, 1); // 0x00537f99
    }
}
