extern unsigned char g_0x00606460[]; // cityStartingMatrix (a table, was spelled as its first element -- TB)
extern int g_0x00799758; // g_zoneGravityOverride
// 0x004bcbe9 EQ_Character_CityCanStart
#include "EQ_Character.h"
// 0x004bcbe9
char EQ_Character::CityCanStart(short cityId, short raceId, short deityId, short classId)
{
    int race = raceId + 1;
    if (race == RACE_IKSAR) {
        char r = cityId == 0xc;
        return r;
    }
    if (race == RACE_VAH_SHIR) {
        char r = cityId == 0xd;
        return r;
    }
    if (cityId > 0xb) {
        return 0;
    }
    {
        short deity = deityId;
        if (race == RACE_HUMAN &&
            !((cityId == 4 ||
               (deity != 6 && deity != 7 && deity != 4 &&
                (classId + 1 != 7 || deity != 10))) &&
              (cityId == 1 ||
               (deity != 1 && deity != 8 && deity != 5 &&
                (classId + 1 != 7 ||
                 ((g_0x00799758 != 4 || deity != 0xf) && deity != 0)))) &&
              (classId + 1 != 6 || cityId == 1) &&
              (classId + 1 != 4 || cityId == 1) && (race = raceId + 1, 1))) {
            return 0;
        }
        if (race == RACE_HALF_ELF) {
            if (!((((g_0x00799758 != 2 || cityId == 9 || cityId == 10) &&
                    (cityId == 4 || (deity != 4 && deity != 6 && deity != 7)) &&
                    (cityId == 1 || (deity != 1 && deity != 5 && deity != 8)) &&
                    (classId + 1 != 4 || ((cityId == 1 || cityId == 9) && (deity == 0xe || cityId != 9)))) &&
                   (((classId + 1 != 1 || deity != 0xe) || cityId == 9) &&
                    ((classId + 1 != 9 || deity != 0xe) || cityId == 9) &&
                    ((classId + 1 != 6 || deity != 0xe) || (cityId == 9 || cityId == 1)))))) {
                return 0;
            }
            if (classId + 1 == 3 && deity == 0xe) {
                if (cityId != 10) {
                    return 0;
                }
            }
            else if (cityId != 10) {
                goto LAB_bcdba;
            }
            if (classId + 1 != 3 || deity != 0xe) {
                return 0;
            }
        }
    }
LAB_bcdba:
    return ((unsigned char *)g_0x00606460)[raceId * 0xc + (int)cityId];
}
