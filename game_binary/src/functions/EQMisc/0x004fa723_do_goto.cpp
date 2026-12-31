#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strcmp (the real C runtime header)
// 0x004fa723 do_goto
// Mac __Z7do_gotoP8EQPlayerPc, PPC do_goto__FP8EQPlayerPc; the old label was EQ::/goto (no class EQ in our code).
// __cdecl(EQPlayer* unused_param, char* target_name)

extern "C" {
    // the 8 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)
    extern char g_0x0062ffe0;  // EmptyStringValue (EQ_Main_data.cpp)
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
    extern char g_0x00806154;  // numbuffer1 (CEverQuest_data.cpp)
    extern char g_0x008060d4;  // numbuffer2 (CItemDisplayWnd_data.cpp)
    extern char g_0x008060f4;  // numbuffer3 (EQMisc_data.cpp)

    EQPlayer* GetPlayerFromName(const char* name);                                // 0x005081db
    void send_message(void* world, int op, char* buf, int sz, int reliable); // 0x0054e51a; send_message
}




#include "Packets.h"   // wherePlayer

class EQPlayer;   // Mac / PPC parameter type of do_goto
// 0x004fa723
void do_goto(EQPlayer* unused_param, char* target_name)
{
    int zero = 0;
    char message_buffer[128];
    wherePlayer packet;

    if (g_pSelf->IsGameMaster != zero) {
        if (strcmp(target_name, &g_0x0062ffe0) != zero) {  // 0x005c6940
            if ((int)GetPlayerFromName(target_name) != zero) {   // 0x005081db
                g_pTarget = GetPlayerFromName(target_name);   // 0x005081db
            }
            strcpy(packet.target, target_name);  // 0x005c63c0
            strcpy(packet.source, g_pSelf->Name);  // 0x005c63c0
            send_message(&g_world, OP_GMGoto, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
            build_token_string_PARAM((char*)(message_buffer), (int)(STR_TELEPORTING_TO_PLAYER), (char*)(packet.target), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
            g_pEverQuest->dsp_chat(message_buffer, 0xd, 1); // 0x00537f99
        } else {
            if (g_pTarget != (EQPlayer*)zero) {
                strcpy(packet.target, g_pTarget->Name);  // 0x005c63c0
                strcpy(packet.source, g_pSelf->Name);  // 0x005c63c0
                send_message(&g_world, OP_GMGoto, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
                sprintf(&g_0x00806154, "%6.2f",g_pTarget->Y);  // 0x005c5f6c; 0x0060cae4
                sprintf(&g_0x008060d4, "%6.2f",g_pTarget->X);  // 0x005c5f6c; 0x0060cae4
                sprintf(&g_0x008060f4, "%6.2f",g_pTarget->Z);  // 0x005c5f6c; 0x0060cae4
                build_token_string_PARAM((char*)(message_buffer), (int)(STR_TELEPORTING_TO_LOCATION), (char*)(packet.target), (char*)((int)&g_0x00806154), (char*)((int)&g_0x008060d4), (char*)((int)&g_0x008060f4), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
                g_pEverQuest->dsp_chat(message_buffer, 0xd, 1); // 0x00537f99
            }
        }
    }
}
