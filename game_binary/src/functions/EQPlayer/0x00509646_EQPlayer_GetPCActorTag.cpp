#include <string.h>  // strcpy, strcat (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#pragma optimize("y", off)
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
extern "C" void __cdecl EQPlayer_TackOnNeuterChar(char *buf, unsigned short race);   // 0x0050839c
extern "C" char g_0x6101c4;
extern "C" char g_0x6101c8;
extern "C" char g_0x6101bc, g_0x6101b8, g_0x6101b4;
extern "C" char g_0x6101a4; // was g_0x60cc20 (was g_0x60cc24) (g_0x0060cc24 was extern "C"); 0x0060cc24 "M" (shared with TackOnNeuterChar 0x0050839c, GetActorTag 0x0050845d; defined in EQPlayer_data.cpp)

// 0x00509646 EQPlayer_GetPCActorTag: a C function standing for the static EQPlayer::GetPCActorTag(char*, unsigned short,
// unsigned char) of Mac, PPC and MMOBUGS; as that member, MainThread 0x005589d1's pinned scope table $T5879 becomes $T5883
//.
extern "C" void __cdecl EQPlayer_GetPCActorTag(char *buf, unsigned short raceId, unsigned char gender)   // 0x00509646
{
    int race = (int)raceId;
    int cmp80 = 0x80;
    if (race <= cmp80) {
        if (race != cmp80) {
            race--;
            if ((unsigned)race > 0xb) goto use_default;
            switch (race) {
            case 0: goto use_default;
            case RACE_HALF_ELF: strcpy(buf, &g_0x6101c8); goto do_gender;  // 0x005c63c0
            case RACE_TROLL: strcpy(buf, "OG"); goto do_gender;  // 0x005c63c0; 0x0060912c
            case RACE_ERUDITE: strcpy(buf, &g_0x6101c4); goto do_gender;  // 0x005c63c0
            case RACE_HUMAN: strcpy(buf, "BA"); goto do_gender;  // 0x005c63c0; 0x00609168
            case RACE_HIGH_ELF: strcpy(buf, "DA"); goto do_gender;  // 0x005c63c0; 0x006091b8
            case RACE_DWARF: strcpy(buf, "TR"); goto do_gender;  // 0x005c63c0; 0x006101c0
            case RACE_OGRE: strcpy(buf, "HO"); goto do_gender;  // 0x005c63c0; 0x00609154
            case RACE_HALFLING: strcpy(buf, &g_0x6101bc); goto do_gender;  // 0x005c63c0
            case RACE_WOOD_ELF: strcpy(buf, "HI"); goto do_gender;  // 0x005c63c0; 0x006091b4
            case RACE_DARK_ELF: strcpy(buf, "HA"); goto do_gender;  // 0x005c63c0; 0x006091b0
            case RACE_BARBARIAN: strcpy(buf, "ER"); goto do_gender;  // 0x005c63c0; 0x0060916c
            }
        } else {
            strcpy(buf, &g_0x6101b8); goto do_gender;  // 0x005c63c0
        }
    }
    // gt80 checks with JZ forward
    if (race != RACE_VAH_SHIR) {
        if (race != 0x14a) goto use_default;
        strcpy(buf, "FR"); goto do_gender;  // 0x005c63c0; 0x0060fdbc
    }
    strcpy(buf, &g_0x6101b4); goto do_gender;  // 0x005c63c0

use_default:
    strcpy(buf, "HU");  // 0x005c63c0; 0x00609170

do_gender:
    switch (gender) {
    case GENDER_MALE:
        if (raceId != RACE_SHIP) strcat(buf, "M");  // 0x005c63d0; 0x0060cc24
        break;
    case GENDER_FEMALE:
        strcat(buf, "F");  // 0x005c63d0; 0x0060cc20
        break;
    case GENDER_NEUTER:
        EQPlayer_TackOnNeuterChar(buf, raceId);   // 0x0050839c
        break;
    default:
        EQTRACE(&g_0x6101a4, (int)gender);   // 0x00402314
        strcat(buf, "M");  // 0x005c63d0; 0x0060cc24
        break;
    }
}
#pragma optimize("", on)
