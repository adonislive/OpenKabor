// 0x004bfcfc EQ_Character_IAmDead
// MMOBUGS's list names it (EQClasses.cpp:4096, IAmDead(_EQMissileHitinfo*, int), the first of its run, as here); Mac and PPC have
// none. Ours was SendDeathMessage. It marks the character dead (StunnedState 4) and sends message 0x404A, who killed it with
// what. Callers: ApplyDamage 0x004c0150, DoPassageOfTime 0x004c131d.
extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "CEverQuest.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "Packets.h"   // Death_Struct, message 0x404A out; Action_Struct, the hit that killed us

#pragma optimize("y", off)
void EQ_Character::IAmDead(Action_Struct* hit, int damage)   // hit: the hit that killed us (message 0x4046's record)
{
    unsigned char* statePtr = &StunnedState;
    if (*statePtr == 4)
        return;
    if (*statePtr != 7)
        *statePtr = 4;

    Death_Struct death;   // message 0x404A: we died, and who killed us with what
    char lv = Level;
    death.spawn_level = lv;
    death.spell_id = hit->spell;
    death.attack_skill = hit->type;
    short attackerId = hit->source;
    death.damage = damage;
    death.spawn_id = (short)SpawnInfo->SpawnId;
    death.is_PC = 0;
    death.killer_id = attackerId;
    if ((char)SpawnInfo->Type == 0)
        death.is_PC = 1;

    send_message((int)&g_world, OP_Death, (char*)&death, sizeof(death), 1);   // 0x0054e51a
    g_pEverQuest->ReportDeath(&death); // 0x00528e16
}
#pragma optimize("", on)
