#include "EQ_PC.h"
#include "StringTable.h"   // the constants this file now names
// 0x0049debd CRaid_SendInviteResponse

#include <string.h>  // memset (the real C runtime header)
extern "C" unsigned char g_0x008092d8;
extern "C" class EQPlayer* __cdecl GetPlayerFromName(const char*);   // 0x005081db

#include "CEverQuest.h"
#include "CRaid.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CRaid::SendInviteResponse(bool accept)   // 0x0049debd
{
    if (!g_bNewUI) return;
    if (!((char)State & 2)) return;
    char* senderName = InviterName;
    if (accept) {
        EQPlayer* player = GetPlayerFromName(senderName);   // 0x005081db
        char buf[512];
        if (!player) {
            build_token_string_PARAM((char*)(buf), (int)(STR_CANNOT_JOIN_RAID), senderName, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(buf, 0xD, 1); // 0x00537f99
            memset(senderName, 0, 0x40);  // 0x005c6810
            State = 1;
            return;
        }
        build_token_string_PARAM((char*)(buf), (int)(STR_YOU_NOTIFY_THAT_YOU_AGREE_TO_JOIN_THE_RAID), senderName, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf); // 0x005380fd
        int cmd = 1;
        if (InviterHasNoRaid) {
            InviterHasNoRaid = 0;
            cmd = 4;
        }
        SendRaidMsg(cmd, senderName, g_pCharInfo->Name, 0);   // 0x0049e9b3
    } else {
        char buf[512];
        build_token_string_PARAM((char*)(buf), (int)(STR_YOU_DECLINED_THE_INVITATION_TO_JOIN), senderName, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf); // 0x005380fd
        State = 1;
        SendRaidMsg(0x15, senderName, g_pCharInfo->Name, 0x13D9);   // 0x0049e9b3
    }
    memset(senderName, 0, 0x40);  // 0x005c6810
}
