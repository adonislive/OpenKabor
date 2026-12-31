
// 0x004cac0d EQ_Character_eqspa_levitation
// MMOBUGS's list (EQClasses.cpp:4303, between eqspa_movement_rate 0x004caaba and eqspa_locate_corpse 0x004cac8a, as here)
// names it; Mac's and PPC's strings have no name for it. Ours was Levitate. It is the levitation spell effect's handler, as its
// eqspa_ neighbours are; HandleSpecialPCAffects 0x004c62bd and HitBySpell 0x004c8492 call it.
extern "C" void __cdecl send_message(int* connectionPtr, int opCode, void* messageData, int messageSize, int isReliable);   // the definer's declaration; 0x0054e51a
#include "EQPlayer.h"
#include "Packets.h"   // spawnAppearance, message 0x40F5 out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQPMInfo.h"
#include "EQ_Character.h"
#pragma optimize("y", off)
// 0x004cac0d
void EQ_Character::eqspa_levitation() {
    EQPlayer* spawn = SpawnInfo;
    if(!spawn) return;
    if(!spawn->ActorInfo) return;
    spawn->SetNoGrav(2); // 0x0052094c
    EQPMInfo* actor = SpawnInfo->ActorInfo;
    EQPlayer* mount = actor->Mount;
    if(mount) mount->SetNoGrav(2); // 0x0052094c
    spawn = SpawnInfo;
    spawnAppearance pkt;   // message 0x40F5: type 0x13, this player's levitation state
    pkt.type = 0x13;
    pkt.spawn_id = spawn->SpawnId;
    pkt.value = (int)(short)spawn->LevitationState;
    send_message((int*)&g_world, OP_SpawnAppearance, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
}
#pragma optimize("", on)
