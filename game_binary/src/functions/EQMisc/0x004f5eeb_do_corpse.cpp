#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
// 0x004f5eeb /corpse
// __cdecl, no params. callee-saved: EBX, ESI, EDI. EBX = zero cache (18 uses).
// Twin: 0x004f8c9b /summon - same OP 0x40c5, same pkt format (target_name[64] +
// player_name[68] + base_skill + coord_x/y/z), same __ftol pattern.
// Anchored on /summon + /kill (sister slash commands).

#include <string.h>  // strcpy, strlen, _stricmp (the real C runtime header)
extern "C" {
    // the 7 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)

    int   __cdecl send_message(int world, int op, void* buf, int size, int rel);   // 0x0054e51a
}

#include "CEverQuest.h"


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


#include "Packets.h"   // wherePlayer

#pragma optimize("y", off)

class EQPlayer;   // Mac / PPC parameter type of do_corpse
// 0x004f5eeb
void do_corpse(EQPlayer*, char*)
{
    int corpse_found_flag = 0;
    wherePlayer pkt;
    char message_buffer[256];

    int zero = 0;
    EQPlayer* target_corpse = (EQPlayer*)zero;
    EQPlayer* current;
    char* msg;

    EQPlayer* Target = g_pTarget;
    if (Target != (EQPlayer*)zero && Target->Type >= 2) {
        target_corpse = Target;
        goto FOUND;
    }
    strlen(g_pSelf->Name);  // 0x005c69d0
    current = g_pEntityList;
    if (current == (EQPlayer*)zero) goto NO_CORPSES;
    do {
        if (current != g_pSelf && current->Type >= 2) {
            char* stripped = g_pEverQuest->stripName(current->Name); // 0x00537e4b
            if (_stricmp(g_pSelf->Name, stripped) == 0) {  // 0x005ca3d0
                corpse_found_flag = 1;
                target_corpse = current;
            }
        }
        current = current->Next;
    } while (current != (EQPlayer*)zero);

FOUND:
    if (target_corpse != (EQPlayer*)zero) {
        strcpy(pkt.target, target_corpse->Name);  // 0x005c63c0
        strcpy(pkt.source, g_pSelf->Name);  // 0x005c63c0
        pkt.zoneid = g_pCharInfo->ZoneId;
        pkt.x = (int)(target_corpse)->Y;
        pkt.y = (int)(target_corpse)->X;
        pkt.z = (int)(target_corpse)->Z;
        send_message((int)&g_world, OP_GMSummon, &pkt, sizeof(pkt), 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(message_buffer), (int)(STR_SUMMONING_CORPSE), (char*)(g_pEverQuest->trimName(target_corpse->Name)), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero), (char*)((const char*)zero)) /* 0x00537d39 */;
        msg = message_buffer;
        goto PRINT;
    }
    if (corpse_found_flag != zero) return;
NO_CORPSES:
    msg = g_pStringTable->getString(STR_NO_CORPSES, (bool*)(zero)); // 0x007f9490; 0x00550efe
PRINT:
    g_pEverQuest->dsp_chat(msg); // 0x005380fd
}
