
// 0x0049f7c7 CDisplay_GetRaceSexITOffset
// Mac (__ZN8CDisplay18GetRaceSexITOffsetEP8EQPlayer) and PPC (GetRaceSexITOffset__8CDisplayFP8EQPlayer) name it, the same
// signature; ours was GetRaceOffsetForAttachmentITs. It returns the model-number offset for the player's race, plus 0x1E for a
// female. Callers: SetHairOrBeard 0x0049f884, SetDefaultITAttachments 0x004a02e8 (twice), SwapFace 0x004a0e67.
#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPlayer.h"
// 0x0049f7c7
int CDisplay::GetRaceSexITOffset(EQPlayer* characterData)
{
    int raceOffset = 0;
    if ((char)characterData->Gender == GENDER_FEMALE)
        raceOffset = 0x1e;

    unsigned short raceId = characterData->Race;
    switch (raceId) {
        case RACE_HALF_ELF:  raceOffset += 0x3c;  break;
        case RACE_DWARF:  raceOffset += 0x78;  break;
        case RACE_DARK_ELF:  raceOffset += 0xb4;  break;
        case RACE_WOOD_ELF:  raceOffset += 0xf0;  break;
        case RACE_HIGH_ELF:  raceOffset += 0x12c; break;
        case RACE_HUMAN:  raceOffset += 0x168; break;
        case RACE_ERUDITE:  raceOffset += 0x1e0; break;
        case RACE_BARBARIAN:  raceOffset += 0x21c; break;
        case RACE_TROLL:  raceOffset += 0x294; break;
        case RACE_OGRE: raceOffset += 0x2d0; break;
        case RACE_HALFLING: raceOffset += 0x30c; break;
        case RACE_IKSAR: raceOffset += 0x1a4; break;
        case RACE_VAH_SHIR: raceOffset += 0x258; break;
    }
    return raceOffset;
}
