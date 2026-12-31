// 0x004c0dab EQ_Character_CanIBreathe
#include "EQ_Character.h"
#include "EQWorldData.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004c0dab
// It returns unsigned char, as MMOBUGS declares it (ours returned char).
unsigned char EQ_Character::CanIBreathe() {
    int canBreathe = 0;
    if(g_pEQWorldData->IsNoAirZone(ZoneId)) // 0x00523f31
        canBreathe = 1;
    EQPlayer* spawn = SpawnInfo;
    EQPMInfo* actor = spawn->ActorInfo;
    if(actor->HeadEnvironment < 5 && !canBreathe) goto can_breathe;
    if((short)(spawn)->Deity == DEITY_MNPC) goto can_breathe;
    { short r = Race;
    if(r == RACE_PIRANHA || r == RACE_FISH || r == RACE_GIANT_EEL) goto can_breathe; }
    if(TotalSpellAffects(0x0E, 1, (short*)(0)) > 0) goto ret_ok;
    CannotBreathe = 1;
    return 0;
can_breathe:
    CannotBreathe = 0;
ret_ok:
    return 1;
}
