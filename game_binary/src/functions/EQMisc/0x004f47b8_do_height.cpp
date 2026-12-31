#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x004f47b8 /height

extern "C" {
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (defined in CEverQuest_data.cpp)

    double __cdecl atof(const char*);
    int __cdecl sprintf(char* dest, const char* fmt, ...);
    int __cdecl send_message(int world, int opcode, char* packet, int size, int reliable);   // 0x0054e51a
}

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


#include "Packets.h"   // spawnAppearance
extern "C" char g_0x00806154[];   // 0x00806154
extern "C" char g_0x008060d4[];   // 0x008060d4

void __cdecl do_height(EQPlayer* unused_a1, char* heightString)   // 0x004f47b8
{
    char msgBuf[0x200];
    spawnAppearance pkt;

    EQPlayer* target = g_pTarget;
    float v = (float)atof(heightString);
    if (target == 0)
        target = g_pSelf;

    if (v > 0.0f) {   // 0x005e6f4c
        if (passed_solo == 0 && passed_tutorial == 0) {
            // normal: no special state
            sprintf(g_0x00806154, "%f", (double)(target)->Height);   // 0x00806154; 0x0060c930
            sprintf(g_0x008060d4, "%f", (double)v);   // 0x008060d4; 0x0060c930
            build_token_string_PARAM((char*)(msgBuf), (int)(STR_REQUESTING_TO_CHANGE_S_HEIGHT_FROM), (char*)(target->Name), (char*)(g_0x00806154), (char*)(g_0x008060d4), (char*)((const char*)0), (char*)((const char*)0), (char*)((const char*)0), (char*)((const char*)0), (char*)((const char*)0), (char*)((const char*)0));   // 0x00806154; 0x008060d4
            g_pEverQuest->dsp_chat(msgBuf); // 0x005380fd

            pkt.spawn_id = (short)(target)->SpawnId;
            pkt.type = 0x1d;
            pkt.value = (int)v;
            send_message((int)&g_world, OP_SpawnAppearance, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
        } else {
            // special state branch
            sprintf(g_0x00806154, "%f", (double)(target)->Height);   // 0x00806154; 0x0060c930
            sprintf(g_0x008060d4, "%f", (double)v);   // 0x008060d4; 0x0060c930
            build_token_string_PARAM((char*)(msgBuf), (int)(STR_S_HEIGHT_CHANGED_FROM_TO), (char*)(target->Name), (char*)(g_0x00806154), (char*)(g_0x008060d4), (char*)((const char*)0), (char*)((const char*)0), (char*)((const char*)0), (char*)((const char*)0), (char*)((const char*)0), (char*)((const char*)0));   // 0x00806154; 0x008060d4
            g_pEverQuest->dsp_chat(msgBuf); // 0x005380fd
            target->ChangeHeight(v); // 0x0050c160
        }
    }
}
