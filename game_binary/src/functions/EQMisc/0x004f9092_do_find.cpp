#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x004f9092 /find
// Use function pointer typedefs like AcceptGroupInvite/GuildLeader

#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x0062ffe0;

extern "C" EQPlayer* __cdecl GetPlayerFromName(const char*);   // 0x005081db
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

#include "Packets.h"   // wherePlayer

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_find
// 0x004f9092
void do_find(EQPlayer* unused_param, char* player_name)
{
    int zero = 0;
    char chat_buf[128];
    wherePlayer packet;

    if ((char)g_pSelf->IsGameMaster == zero) return;

    if (strcmp(player_name, &g_0x0062ffe0) != zero) {  // 0x005c6940
        if ((int)GetPlayerFromName(player_name) != zero) {   // 0x005081db
            g_pTarget = GetPlayerFromName(player_name);   // 0x005081db
        }
        strcpy(packet.target, player_name);  // 0x005c63c0
        strcpy(packet.source, g_pSelf->Name);  // 0x005c63c0
        send_message((int)&g_world, OP_GMFind, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(chat_buf), (int)(STR_SEARCHING_FOR), player_name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        g_pEverQuest->dsp_chat(chat_buf, 0xd, 1); // 0x00537f99
    }
    else {
        if (g_pTarget == (EQPlayer*)zero) return;

        strcpy(packet.target, g_pTarget->Name);  // 0x005c63c0
        strcpy(packet.source, g_pSelf->Name);  // 0x005c63c0
        send_message((int)&g_world, OP_GMFind, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(chat_buf), (int)(STR_SEARCHING_FOR), g_pTarget->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        g_pEverQuest->dsp_chat(chat_buf, 0xd, 1); // 0x00537f99
    }
}
#pragma optimize("y", on)
