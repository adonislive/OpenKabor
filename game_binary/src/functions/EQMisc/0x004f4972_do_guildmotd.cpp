#include <stdio.h>  // sprintf (the real C runtime header)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // strcpy, strlen (the real C runtime header)
// 0x004f4972 /guildmotd
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

char* __cdecl UTF8_truncate(char* str, int maxLen);   // definer's C++ declaration; 0x0055601a
extern "C" void __cdecl send_message(void*, int, char*, int, int); // 0x0054e51a; send_message


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQPlayer.h"

#include "Packets.h"   // guildmotdSet

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_guildmotd
// 0x004f4972
void do_guildmotd(EQPlayer* playerData, char* motdText)
{
    char tempBuffer[1024];
    guildmotdSet packet;

    short g = playerData->GuildId;
    if (g == -1 || g >= 0x200) {
        int errorMessage = (int)g_pStringTable->getString(STR_GUILD_NOT_MEMBER2, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat((char*)(errorMessage)); // 0x005380fd
        return;
    }
    if ((short)playerData->GuildStatus > 0 && strlen(motdText) > 0) {  // 0x005c69d0
        if ((unsigned int)(strlen(playerData->Name) + 5 + strlen(motdText)) < 0x200) {  // 0x005c69d0
            sprintf(tempBuffer, "%s - %s",playerData->Name, motdText);  // 0x005c5f6c; 0x0060c934
            UTF8_truncate(tempBuffer, 0x1ff);   // 0x0055601a
            strcpy(packet.message, tempBuffer);  // 0x005c63c0
            goto send;
        }
    }
    packet.message[0] = '\0';
send:
    strcpy(packet.name, playerData->Name);  // 0x005c63c0
    packet.guild = playerData->GuildId;
    send_message(&g_world, OP_SetGuildMOTD, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
