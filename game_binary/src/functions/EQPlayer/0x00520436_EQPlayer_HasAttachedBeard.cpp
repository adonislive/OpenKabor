// 0x00520436 EQPlayer_HasAttachedBeard
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPMInfo.h"
struct SubInfo_0x00520436 {
    char pad[0x3b0];
    char IsLuclinModel;
};
unsigned char EQPlayer::HasAttachedBeard()   // 0x00520436
{
    unsigned char result = 0;
    if (ActorInfo && ((SubInfo_0x00520436*)ActorInfo->Prototype) && (((SubInfo_0x00520436*)ActorInfo->Prototype))->IsLuclinModel) {
        if (Gender == GENDER_FEMALE) {
            if (Race == RACE_DWARF) result = 2;
            return result;
        }
        switch (Race) {
        case RACE_HUMAN: case RACE_BARBARIAN: case RACE_ERUDITE:
        case RACE_DWARF:
        case RACE_HALFLING: case RACE_GNOME:
            result = 1;
            break;
        case RACE_HIGH_ELF: case RACE_DARK_ELF: case RACE_HALF_ELF:
            result = 2;
            break;
        }
        return result;
    }
    return 0;
}
