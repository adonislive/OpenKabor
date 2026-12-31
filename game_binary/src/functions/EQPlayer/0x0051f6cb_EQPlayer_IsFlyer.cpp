
// 0x0051f6cb EQPlayer_IsFlyer (Mac, PPC, MMOBUGS EQClasses.h:5602; our earlier name IsEntityFlying)
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPMInfo.h"
bool EQPlayer::IsFlyer()   // 0x0051f6cb
{
    int r = (int)Race;
    EQPMInfo* a;
    if(r <= 0x4F) goto low;
    switch(r) {
    case RACE_WASP: case RACE_HARPIE: case RACE_DRIXIE: return 1;
    case RACE_GHOST_SHIP: case RACE_BOAT: goto ret_false;
    }
check_actor:
    a = ActorInfo;
    if(a && (char)(a)->IsAffectedByGravity == 0) return 1;
ret_false: return 0;
low:
    if(r == RACE_BIXIE || r == RACE_FAIRY || r == RACE_GIANT_BAT || r == RACE_GRIFFIN || r == RACE_PIXIE || r == RACE_WILL_O_WISP)
        return 1;
    if(r <= 0x47) goto check_actor;
    if(r <= 0x49) goto ret_false;
    goto check_actor;
}
