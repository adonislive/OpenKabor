// 0x004c3fb0 EQ_Character_GetAbility - real C++

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004c3fb0
// A const method, as MMOBUGS (EQClasses.cpp:4183) declares it (ours was not).
int EQ_Character::GetAbility(int abilityId) const
{
    if (SpawnInfo) {
        EQPMInfo* p = SpawnInfo->ActorInfo;
        if (p) {
            if (abilityId > 0 && abilityId < 0xe3)
                return p->AltAdvAbilities[abilityId];
        }
    }
    return 0;
}
