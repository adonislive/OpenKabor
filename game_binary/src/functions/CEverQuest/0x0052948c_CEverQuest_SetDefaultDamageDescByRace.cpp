// 0x0052948c CEverQuest_SetDefaultDamageDescByRace
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names


#include "StringTable.h"



void __stdcall CEverQuest_SetDefaultDamageDescByRace(char* outputBuffer, short raceId, unsigned char unused)   // 0x0052948c
{
    switch (raceId) {
    case RACE_WERE_WOLF: case RACE_KERRA: case RACE_GRIFFIN: case RACE_LAVA_DRAGON: case RACE_LION: case RACE_TIGER:
    case RACE_PUMA: case RACE_HARPIE: case RACE_SABERTOOTH_CAT: case RACE_WURM: case RACE_VELIOUS_DRAGONS: case RACE_GHOST_DRAGON:
    case RACE_ROCKHOPPER: case RACE_SCARLET_CHEETAH: case 0x130:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_CLAWS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_CLAW, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    case RACE_BEETLE: case RACE_FISH: case RACE_GIANT_BAT: case RACE_GIANT_RAT: case RACE_GIANT_SNAKE: case RACE_GIANT_SPIDER:
    case RACE_WOLF: case RACE_SHARK: case RACE_PIRANHA: case RACE_SKUNK: case RACE_SNAKE_ELEMENTAL: case RACE_ARMADILLO:
    case RACE_ALLIGATOR: case RACE_FROGLOK_TADPOLE: case RACE_DRIXIE: case RACE_WOLF_ELEMENTAL: case RACE_KUNARK_FISH: case RACE_DIRE_WOLF:
    case RACE_SNOW_BUNNY: case RACE_SEA_TURTLE: case RACE_ZELNIAK: case RACE_LIGHTCRAWLER: case 0x146: case 0x147:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_BITES, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_BITE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    case RACE_BEAR: case RACE_WALRUS: case 0x131:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_MAULS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_MAUL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    case RACE_SPECTRE: case RACE_SWORDFISH: case RACE_COLD_SPECTRE:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_SLICES, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_SLICE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    case RACE_BIXIE: case RACE_WASP: case RACE_SCORPION: case RACE_MOSQUITO: case RACE_MANTICORE:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_STINGS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_STING, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    case RACE_MAMMOTH: case RACE_RHINO: case RACE_BRONTOTHERIUM: case RACE_WALRUS_MAN:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_GORES, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_GORE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    case RACE_SHIKNAR:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_SLASHES, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_SLASH, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    case RACE_STONEGRABBER:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_SMASHES, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_SMASH, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    case RACE_NETHERBIAN:
        if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_RENDS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        else        strcpy(outputBuffer, g_pStringTable->getString(STR_REND, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        return;
    default:
        if (raceId <= 0xc || raceId == RACE_IKSAR) {
            if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_PUNCHES, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            else        strcpy(outputBuffer, g_pStringTable->getString(STR_PUNCH, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        } else {
            if (unused) strcpy(outputBuffer, g_pStringTable->getString(STR_HITS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            else        strcpy(outputBuffer, g_pStringTable->getString(STR_HIT_STRING, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        }
        return;
    }
}
