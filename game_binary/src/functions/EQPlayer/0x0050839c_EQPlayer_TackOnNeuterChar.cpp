#include <string.h>  // strcat (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
// 0x0050839c EQPlayer_TackOnNeuterChar
// A C function standing for the static EQPlayer::TackOnNeuterChar(char*, unsigned short) of Mac, PPC and MMOBUGS: as that
// member, MainThread 0x005589d1's pinned scope table $T5879 becomes $T5882.


extern "C" void EQPlayer_TackOnNeuterChar(char *dest, unsigned short raceId)   // 0x0050839c
{
    switch (raceId) {
    case RACE_AVIAK:
    case RACE_GIANT_SPIDER:
        strcat(dest, "I");  // 0x005c63d0; 0x0060fa44
        break;
    case RACE_CENTAUR:
    case RACE_TENTACLE:
    case RACE_CLOCKWORK_GNOME:
    case RACE_KALADIM_CITIZEN:
    case RACE_IKSAR_CITIZEN:
    case RACE_GRIMLING:
    case RACE_HORSE:
    case RACE_SHISSAR:
    case RACE_AKHEVA:
    case RACE_GROUND_SHAKER:
    case RACE_RECUSO:
    case RACE_TELEPORT_MAN:
        strcat(dest, "N");  // 0x005c63d0; 0x005fe83c
        break;
    case RACE_GOLEM:
    case RACE_WOLF:
    case RACE_WALRUS:
        strcat(dest, "L");  // 0x005c63d0; 0x005fe844
        break;
    case RACE_GARGOYLE:
        strcat(dest, "R");  // 0x005c63d0; 0x005fe854
        break;
    case RACE_RATMAN:
        strcat(dest, "M");  // 0x005c63d0; 0x0060cc24
        break;
    case RACE_COLDAIN:
        strcat(dest, "K");  // 0x005c63d0; 0x0060fb30
        break;
    case RACE_STORM_GIANT:
        strcat(dest, "G");  // 0x005c63d0; 0x005fe840
        break;
    }
}
