#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
// 0x004f418d /kick
// GM kick command. __cdecl, callee-save ESI (zero cache), EBP frame.
// The "target" and "self" name buffers are two fields of ONE packet struct
// at [EBP-0x84]: kickedName @ +0x00, gmName @ +0x40. send() ships 0x81 bytes.

#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern "C" char g_0x0062ffe0;     // EmptyStringValue ""

extern "C" void  __cdecl send_message(int, int, char*, int, int);    // 0x0054e51a

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

#include "Packets.h"   // doPlayer

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_kick
// 0x004f418d
void do_kick(EQPlayer* unused_param, char* player_name)
{
    char chat_message_buffer[128];
    doPlayer pkt;

    if (strcmp(player_name, &g_0x0062ffe0) != 0) {  // 0x005c6940
        strcpy(pkt.target, player_name);  // 0x005c63c0
        strcpy(pkt.source, g_pSelf->Name);  // 0x005c63c0
        send_message((int)&g_world, OP_GMKick, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(chat_message_buffer), (int)(STR_BOOTING), player_name, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(chat_message_buffer, 0xd, 1); // 0x00537f99
    }
    else {
        if (g_pTarget == 0) return;
        strcpy(pkt.target, g_pTarget->Name);  // 0x005c63c0
        strcpy(pkt.source, g_pSelf->Name);  // 0x005c63c0
        send_message((int)&g_world, OP_GMKick, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(chat_message_buffer), (int)(STR_BOOTING), g_pTarget->Name, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(chat_message_buffer, 0xd, 1); // 0x00537f99
    }
}
#pragma optimize("y", on)
