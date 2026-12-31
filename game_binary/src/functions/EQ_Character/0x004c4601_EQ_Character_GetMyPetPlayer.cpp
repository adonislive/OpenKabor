#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

// 0x004c4601 EQ_Character_GetMyPetPlayer
// MMOBUGS's list names it (EQClasses.cpp:4207, right after DoesSpellMatchFocusFilters 0x004c4432, as here); Mac and PPC have
// none. Ours was IsFlyer (the callgraph's EQPlayer_IsFlyer). It returns the entity of the actor's PetID, the character's pet
// (nothing about flying); it returns EQPlayer*, as MMOBUGS declares it (ours returned int). An EQ_Character member: this = the character (CastSpell 0x004c483b calls it on itself).
// Was declared on a stand-in that padded to +0xD74 (SpawnInfo).
EQPlayer* EQ_Character::GetMyPetPlayer()   // 0x004c4601
{
    if (SpawnInfo) {
        EQPMInfo*ai = (EQPMInfo*)SpawnInfo->ActorInfo;
        if (ai) {
            unsigned short id = (unsigned short)ai->PetID;
            if (id != 0 && id > 0 && id < 5000) {
                return g_EntityArray[id];
            }
        }
    }
    return 0;
}
