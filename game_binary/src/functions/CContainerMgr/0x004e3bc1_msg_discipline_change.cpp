#include "EQPlayer.h"
#include "Packets.h"   // ClientDiscipline_Struct, message 0x41F2
#include "EQPMInfo.h"

// 0x004e3bc1 msg_discipline_change
// PPC names it, msg_discipline_change(const disciplineChange*); ours was setActorMovementParameters. Message 0x41F2
// (DisciplineChange): it sets ActiveDiscipline.
void __cdecl msg_discipline_change(const ClientDiscipline_Struct* msg) { int pSpawn = (int)g_pSelf; if (pSpawn) { int actor = (int)((EQPlayer*)pSpawn)->ActorInfo; if (actor) { ((EQPMInfo*)actor)->ActiveDiscipline = msg->disc_id; } } }   // 0x004e3bc1
