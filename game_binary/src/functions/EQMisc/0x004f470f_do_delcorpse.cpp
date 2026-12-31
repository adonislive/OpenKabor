#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004f470f /delcorpse
// __cdecl, 2 params: char unused, char* target_name

#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern "C" char  g_0x0062ffe0[];   // EmptyStringValue
extern "C" char  g_0x007952fc[];   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" EQPlayer* __cdecl GetPlayerFromName(const char*);                           // 0x005081db
extern "C" void  __cdecl send_message(char*, int, void*, int, int);           // 0x0054e51a



#include "StringTable.h"


#include "CEverQuest.h"

#include "Packets.h"   // doPlayer

class EQPlayer;   // Mac / PPC parameter type of do_delcorpse
// 0x004f470f
void do_delcorpse(EQPlayer* unused, char* target_name)
{
    doPlayer packet;
    EQPlayer* entity;

    if (strcmp(target_name, g_0x0062ffe0)) {  // 0x005c6940
        entity = GetPlayerFromName(target_name);   // 0x005081db
        if (entity == 0 || entity->Type <= 1) goto err;
        strcpy(packet.target, target_name);  // 0x005c63c0
        strcpy(packet.source, g_pSelf->Name);  // 0x005c63c0
        send_message(g_world, OP_GMDelCorpse, &packet, sizeof(packet), 1);   // 0x0054e51a
        return;
    } else {
        entity = g_pTarget;
        if (entity == 0 || entity->Type <= 1) goto err;
        strcpy(packet.target, entity->Name);  // 0x005c63c0
        strcpy(packet.source, g_pSelf->Name);  // 0x005c63c0
        send_message(g_world, OP_GMDelCorpse, &packet, sizeof(packet), 1);   // 0x0054e51a
        return;
    }

err:
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_THE_SPECIFIED_PLAYER_MUST_BE_A, 0) // 0x007f9490; 0x00550efe
    );
}
