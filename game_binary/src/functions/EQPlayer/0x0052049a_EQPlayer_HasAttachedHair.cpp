// 0x0052049a EQPlayer_HasAttachedHair
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPMInfo.h"
struct SubInfo_0x0052049a {
    char pad[0x3b0];
    char IsLuclinModel;
};
unsigned char EQPlayer::HasAttachedHair()   // 0x0052049a
{
    unsigned char result = 1;
    if (ActorInfo && ((SubInfo_0x0052049a*)ActorInfo->Prototype) && (((SubInfo_0x0052049a*)ActorInfo->Prototype))->IsLuclinModel) {
        int race = Race;
        if (race != RACE_ERUDITE) {
            if (race > 8) {
                if (race > 0xa) {
                    if (race == RACE_IKSAR || race == RACE_VAH_SHIR)
                        result = 0;
                } else {
                    if (Gender == GENDER_MALE)
                        result = 0;
                }
            }
            return result;
        }
        return 2;
    }
    return 0;
}
