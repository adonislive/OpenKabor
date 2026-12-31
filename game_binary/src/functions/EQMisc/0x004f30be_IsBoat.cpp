
// 0x004f30be IsBoat
// Mac (__Z6IsBoatP8EQPlayer) and PPC (IsBoat__FP8EQPlayer) name it as our code does; the label said isSpecialRace_allBoatTypes.
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
int __cdecl IsBoat(EQPlayer* entity)   // 0x004f30be
{
    unsigned short raceId = entity->Race;
    if (raceId == RACE_BOAT || raceId == RACE_SHIP || raceId == RACE_LAUNCH || raceId == RACE_GHOST_SHIP) {
        return 1;
    }
    return 0;
}
