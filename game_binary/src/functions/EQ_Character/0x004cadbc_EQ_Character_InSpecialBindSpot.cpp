#include "EQPlayer.h"
// 0x004cadbc EQ_Character_InSpecialBindSpot - real C++
// this in ECX, entity stack param, RET 4 (thiscall shape -> member fn)
// 0 callees. Pure float-comparison decision tree on zoneId.
// KEY: single result var (cached 0 in ESI, survives FNSTSW AX), one exit.
// KEY: entity member on LEFT of every compare -> FLD[member];FCOMP[const]
// KEY: flat else-if chain in asm order 6e,5c,4e,d,54,5d,72,71 (Ghidra's
//      nested !=0x5d was reconstruction). 6 main zones tail-merge one tail.


#include "EQ_Character.h"

int EQ_Character::InSpecialBindSpot(EQPlayer* entity)
{
    int result = 0;

    if (entity == 0)
        return 0;
    int zoneId = ZoneId;
    if (zoneId == 0x6e) {
        if (entity->Y <= 5270.0f) goto done;
        if (entity->Y >= 5365.0f) goto done;
        if (entity->X >= 510.0f) goto done;
        if (entity->X <= 325.0f) goto done;
        result = 1;
    }
    else if (zoneId == 0x5c) {
        if (entity->Y <= -2250.0f) goto done;
        if (entity->Y >= -2100.0f) goto done;
        if (entity->X >= 1560.0f) goto done;
        if (entity->X <= 1180.0f) goto done;
        result = 1;
    }
    else if (zoneId == 0x4e) {
        if (entity->Y <= -2250.0f) goto done;
        if (entity->Y >= -1200.0f) goto done;
        if (entity->X >= 275.0f) goto done;
        if (entity->X <= -550.0f) goto done;
        result = 1;
    }
    else if (zoneId == 0xd) {
        if (entity->Y <= -720.0f) goto done;
        if (entity->Y >= -550.0f) goto done;
        if (entity->X >= -73.0f) goto done;
        if (entity->X <= -260.0f) goto done;
        result = 1;
    }
    else if (zoneId == 0x54) {
        if (entity->Y <= -4410.0f) goto done;
        if (entity->Y >= -2397.0f) goto done;
        if (entity->X >= 3492.0f) goto done;
        if (entity->X <= 1194.0f) goto done;
        result = 1;
    }
    else if (zoneId == 0x5d) {
        if (entity->Y <= 2344.0f) goto done;
        if (entity->Y >= 3538.0f) goto done;
        if (entity->X >= 3852.0f) goto done;
        if (entity->X <= 2011.0f) goto done;
        result = 1;
    }
    else if (zoneId == 0x72) {
        if (entity->Y >= -320.0f && entity->Y <= 535.0f &&
            entity->X >= -930.0f && entity->X <= -200.0f &&
            entity->Z >= -10.0f && entity->Z <= 60.0f) {
            result = 1;
            goto done;
        }
        if (entity->Y < 535.0f) goto done;
        if (entity->Y > 1000.0f) goto done;
        if (entity->X < -800.0f) goto done;
        if (entity->X > -200.0f) goto done;
        if (entity->Z < -10.0f) goto done;
        if (entity->Z > 120.0f) goto done;
        result = 1;
    }
    else if (zoneId == 0x71) {
        if (entity->Y >= -176.0f && entity->Y <= 17.0f &&
            entity->X >= -657.0f && entity->X <= -603.0f) {
            result = 1;
            goto done;
        }
        if (entity->Y < -287.0f) goto done;
        if (entity->Y > -102.0f) goto done;
        if (entity->X < 3139.0f) goto done;
        if (entity->X > 3196.0f) goto done;
        result = 1;
    }
done:
    return result;
}
