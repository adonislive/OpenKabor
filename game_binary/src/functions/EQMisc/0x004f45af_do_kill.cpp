#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004f45af /kill
// __cdecl(int unused, char* target_name) — slash command
// Modeled on 0x004f8c9b /summon (sister slash command, same struct/pattern)

#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern "C" {
    extern int g_0x0062ffe0;   // defined in EQ_Main_data.cpp
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); defined in CEverQuest_data.cpp

    EQPlayer* __cdecl GetPlayerFromName(const char* name);                          // 0x005081db
    int   __cdecl send_message(int world, int op, void* buf, int size, int rel);   // 0x0054e51a
}

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

#include "Packets.h"   // doPlayer

#pragma optimize("y", off)

class EQPlayer;   // Mac / PPC parameter type of do_kill
// 0x004f45af
void do_kill(EQPlayer* unused_param, char* target_name_arg)
{
    char chat_message_buffer[128];
    doPlayer pkt;

    if (strcmp(target_name_arg, (const char*)&g_0x0062ffe0) != 0) {  // 0x005c6940
        // name != magic
        EQPlayer* p = GetPlayerFromName(target_name_arg);   // 0x005081db
        if (p == 0 || (char)(p)->Type == 0) {
            g_pEverQuest->Kill(target_name_arg, g_pSelf->Name); // 0x0053d9bb
        } else {
            strcpy(pkt.target, target_name_arg);  // 0x005c63c0
            strcpy(pkt.source, g_pSelf->Name);  // 0x005c63c0
            send_message((int)&g_world, OP_GMKill, &pkt, sizeof(pkt), 1);   // 0x0054e51a
            build_token_string_PARAM((char*)(chat_message_buffer), (int)(STR_KILLING_COMMAND), target_name_arg, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(chat_message_buffer, 0xd, 1); // 0x00537f99
        }
    } else {
        // name == magic literal
        if (g_pTarget == 0) {
            return;
        }
        if ((char)g_pTarget->Type == 0) {
            g_pEverQuest->Kill(g_pTarget->Name, g_pSelf->Name); // 0x0053d9bb
        } else {
            build_token_string_PARAM((char*)(chat_message_buffer), (int)(STR_KILLING_COMMAND), g_pTarget->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(chat_message_buffer, 0xd, 1); // 0x00537f99
            strcpy(pkt.target, g_pTarget->Name);  // 0x005c63c0
            strcpy(pkt.source, g_pSelf->Name);  // 0x005c63c0
            send_message((int)&g_world, OP_GMKill, &pkt, sizeof(pkt), 1);   // 0x0054e51a
        }
    }
}
