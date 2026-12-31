#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_PC.h"
// 0x0052f49e CEverQuest::GuildLeader
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a


#include "StringTable.h"

#include "CEverQuest.h"
#pragma optimize("y", off)
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::GuildLeader(char* targetPlayerName)   // 0x0052f49e
{
    char buffer[256];
    char newLeaderName[64];
    EQ_PC* charInfo = g_pCharInfo;
    if (charInfo->GuildId == -1) {
        dsp_chat(
            (char*)(int)g_pStringTable->getString(STR_GUILD_NOT_MEMBER, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }
    if ((char)(charInfo)->GuildStatus != 2) {
        dsp_chat(
            (char*)(int)g_pStringTable->getString(STR_ONLY_THE_GUILD_LEADER_MAY_TRANSFER, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        return;
    }
    int zero = 0;
    if (*targetPlayerName == (char)zero) {
        EQPlayer* target = g_pTarget;
        if (target != (EQPlayer*)zero) {
            strcpy(targetPlayerName, target->Name);  // 0x005c63c0
        }
    }
    build_token_string_PARAM((char*)(buffer), (int)(STR_TRYING_TO_TRANSFER_LEADERSHIP_OF_THE), targetPlayerName, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(buffer, 0x111, 1); // 0x00537f99
    strcpy(newLeaderName, targetPlayerName);  // 0x005c63c0
    send_message((int)&g_world, OP_GuildLeader, newLeaderName, 0x40, 1);   // 0x0054e51a
}
#pragma optimize("", on)
