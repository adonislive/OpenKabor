// n27: n25 (per-case *showHelm=0 -> correct 3-cycle coloring) but the SHARED
//   case-2 body is DEFINED FIRST in the switch, so its copy of the identical
//   tail `*showHelm=0; goto RET;` is the one c2's cross-jumper keeps (orig
//   keeps the +0x1c0 copy inside case 2, not case 1's).
#include "CDisplay.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
#pragma optimize("y", off)
// 0x004a1512 CDisplay_GetAttachedHelmITNum
// Mac (__ZN8CDisplay20GetAttachedHelmITNumEP8EQPlayeriPi) and PPC (GetAttachedHelmITNum__8CDisplayFP8EQPlayeriPi) name it,
// the same signature; ours was SwapHead2. For the helm model 0xF0 it returns the race's and sex's own helm model and sets
// the show-helm flag; it swaps nothing. Caller: SwapHead 0x004a1735 (twice).
int CDisplay::GetAttachedHelmITNum(EQPlayer* entityPtr, int headModelId, int* showHelm)
{
    int resultModelId = headModelId;
    *showHelm = 1;
    if (g_pCharInfo == 0) { return 3; }
    if (entityPtr == 0) { return 3; }
    if ((g_pCharInfo->Expansions & 0x1e) == 0) { return 3; }

    int race;

    if (resultModelId == 0xf0) {
        race = entityPtr->Race;
        switch (race) {
            case RACE_BARBARIAN:
SWITCH_CASE_2:
                if (entityPtr->Gender == GENDER_MALE) { resultModelId = 0x219; goto RET; }
                resultModelId = 0x212;
                *showHelm = 0;
                goto RET;
            case RACE_HUMAN:
                if (entityPtr->Gender == GENDER_MALE) { resultModelId = 0x273; goto RET; }
                resultModelId = 0x26c;
                *showHelm = 0;
                goto RET;
            case RACE_ERUDITE:
                *showHelm = 0;
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x23a; goto RET; }
                resultModelId = 0x23f; goto RET;
            case RACE_WOOD_ELF:
                if (entityPtr->Gender == GENDER_MALE) { resultModelId = 0x235; goto RET; }
                resultModelId = 0x231;
                *showHelm = 0;
                goto RET;
            case RACE_HIGH_ELF:
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x258; goto RET; }
                resultModelId = 0x25d; goto RET;
            case RACE_DARK_ELF:
                if (entityPtr->Gender == GENDER_MALE) { resultModelId = 0x221; goto RET; }
                resultModelId = 0x21c;
                *showHelm = 0;
                goto RET;
            case RACE_HALF_ELF:
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x24e; goto RET; }
                resultModelId = 0x253; goto RET;
            case RACE_DWARF:
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x226; goto RET; }
                resultModelId = 0x22d; goto RET;
            case RACE_TROLL:
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x28a; goto RET; }
                resultModelId = 0x28f; goto RET;
            case RACE_OGRE:
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x280; goto RET; }
                resultModelId = 0x285; goto RET;
            case RACE_HALFLING:
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x262; goto RET; }
                resultModelId = 0x267; goto RET;
            case RACE_GNOME:
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x244; goto RET; }
                resultModelId = 0x249; goto RET;
            case RACE_IKSAR:
                if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x276; goto RET; }
                resultModelId = 0x27b; goto RET;
        }
        goto RET;
    }

    if (*(volatile int*)&headModelId != 0xf1) goto RET;
    race = entityPtr->Race;
    switch (race) {
        case RACE_BARBARIAN:
            goto SWITCH_CASE_2;
        case RACE_OGRE:
            if (entityPtr->Gender != GENDER_MALE) { resultModelId = 0x281; goto RET; }
            resultModelId = 0x286; goto RET;
        case RACE_HUMAN:
        case RACE_ERUDITE:
        case RACE_WOOD_ELF:
        case RACE_HIGH_ELF:
        case RACE_DARK_ELF:
        case RACE_HALF_ELF:
        case RACE_DWARF:
        case RACE_TROLL:
        case RACE_HALFLING:
        case RACE_GNOME:
        case RACE_IKSAR:
            return 3;
    }

RET:
    return resultModelId;
}
