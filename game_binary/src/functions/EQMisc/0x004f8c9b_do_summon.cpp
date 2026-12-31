#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"


#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern "C" {
    // the 6 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern int g_0x0062ffe0;   // EQ_Main_data.cpp
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); CEverQuest_data.cpp

    int __cdecl send_message(int world, int op, void* buf, int size, int rel);   // 0x0054e51a
}

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

#include "Packets.h"   // wherePlayer

#pragma optimize("y", off)

class EQPlayer;   // Mac / PPC parameter type of do_summon
// 0x004f8c9b
void do_summon(EQPlayer* unused_param, char* target_name_arg)
{
    char chat_message_buffer[128];
    wherePlayer pkt;

    if (strcmp(target_name_arg, (const char*)&g_0x0062ffe0) != 0) {  // 0x005c6940
        strcpy(pkt.target, target_name_arg);  // 0x005c63c0
        strcpy(pkt.source, g_pSelf->Name);  // 0x005c63c0
        pkt.zoneid = g_pCharInfo->ZoneId;
        pkt.x = (int)g_pSelf->Y;
        pkt.y = (int)g_pSelf->X;
        pkt.z = (int)g_pSelf->Z;
        send_message((int)&g_world, OP_GMSummon, &pkt, sizeof(pkt), 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(chat_message_buffer), (int)(STR_SUMMONING_TARGET), target_name_arg, 0, 0, 0, 0, 0, 0, 0, 0);
    } else {
        if (g_pTarget == 0) {
            return;
        }
        strcpy(pkt.target, g_pTarget->Name);  // 0x005c63c0
        strcpy(pkt.source, g_pSelf->Name);  // 0x005c63c0
        pkt.zoneid = g_pCharInfo->ZoneId;
        pkt.x = (int)g_pSelf->Y;
        pkt.y = (int)g_pSelf->X;
        pkt.z = (int)g_pSelf->Z;
        send_message((int)&g_world, OP_GMSummon, &pkt, sizeof(pkt), 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(chat_message_buffer), (int)(STR_SUMMONING_TARGET), g_pTarget->Name, 0, 0, 0, 0, 0, 0, 0, 0);
    }

    g_pEverQuest->dsp_chat(chat_message_buffer, 0xd, 1); // 0x00537f99
}
