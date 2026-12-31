// 0x0050bd9d EQPlayer_LegalPlayerRace
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
int EQPlayer::LegalPlayerRace(int RaceID)   // 0x0050bd9d
{
    if (RaceID != -1) {
        if (RaceID <= 12 || RaceID == RACE_IKSAR || RaceID == RACE_VAH_SHIR)
            return 1;
    } else {
        if (Race <= 12 || Race == RACE_IKSAR || Race == RACE_VAH_SHIR)
            return 1;
    }
    return 0;
}
