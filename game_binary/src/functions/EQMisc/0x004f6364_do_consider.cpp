#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x004f6364 /consider
// __cdecl, 213 bytes, EBP frame, 0x18 locals
// Branch: corpse path FIRST so JC takes us into consider+race path

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(void*, int, void*, int, int);   // 0x0054e51a



#include "StringTable.h"


#include "CEverQuest.h"

#include "Packets.h"   // msgNpcReaction

extern "C" void __cdecl do_consider(EQPlayer* entity, char* entity_name)   // 0x004f6364
{
    int zero = 0;
    msgNpcReaction packet;

    if (entity == (EQPlayer*)zero || *entity_name == zero) {
        entity = g_pTarget;
    }
    if (entity == (EQPlayer*)zero) {
        char* msg = g_pStringTable->getString(STR_CONSIDER_WHOM, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        return;
    }
    if (entity->Type >= 2) {
        packet.id = g_pSelf->SpawnId;
        packet.npcid = entity->SpawnId;
        send_message(&g_world, OP_ConsiderCorpse, &packet, sizeof(packet), 1);   // 0x0054e51a
        return;
    }
    unsigned short race = entity->Race;
    if (race == RACE_SHIP || race == RACE_BOAT || race == RACE_LAUNCH || race == RACE_GHOST_SHIP) {
        char* msg = g_pStringTable->getString(STR_YOU_CANT_CONSIDER_THAT, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        return;
    }
    packet.id = g_pSelf->SpawnId;
    packet.npcid = entity->SpawnId;
    send_message(&g_world, OP_Consider, &packet, sizeof(packet), 1);   // 0x0054e51a
}
