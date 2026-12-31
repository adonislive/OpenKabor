// 0x00520863 EQPlayer_GetAllowedHairColorIndexRange
#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
void EQPlayer::GetAllowedHairColorIndexRange(int raceId, int *minColor, int *maxColor)   // 0x00520863
{
    int race = raceId;
    if (race < 0) {
        race = Race;
    }
    switch (race) {
    case RACE_DARK_ELF:
        *minColor = 0xb;
        *maxColor = 0x13;
        break;
    case RACE_HIGH_ELF:
        *minColor = 4;
        *maxColor = 0x11;
        break;
    case RACE_HUMAN:
        *minColor = 0;
        *maxColor = 0x12;
        break;
    case RACE_BARBARIAN:
        *minColor = 0;
        *maxColor = 0x12;
        break;
    case RACE_ERUDITE:
        *minColor = 0;
        *maxColor = 0x12;
        break;
    case RACE_WOOD_ELF:
        *minColor = 0;
        *maxColor = 0x12;
        break;
    case RACE_HALF_ELF:
        *minColor = 0;
        *maxColor = 0x12;
        break;
    case RACE_DWARF:
        *minColor = 0;
        *maxColor = 0x12;
        break;
    case RACE_GNOME:
        *minColor = 0;
        *maxColor = 0x16;
        break;
    case RACE_TROLL:
    case RACE_OGRE:
        *minColor = 0;
        *maxColor = 0x17;
        break;
    case RACE_HALFLING:
        *minColor = 0;
        *maxColor = 0x12;
        break;
    case RACE_IKSAR:
    case RACE_VAH_SHIR:
        *minColor = 0;
        *maxColor = 0;
        break;
    default:
        *minColor = 0;
        *maxColor = 0x12;
        break;
    }
}
