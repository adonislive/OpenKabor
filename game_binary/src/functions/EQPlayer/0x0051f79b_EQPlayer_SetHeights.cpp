#include "EQ_PC.h"
// 0x0051f79b EQPlayer_SetHeights

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

extern "C" float g_0x005e6208;   // 0.2

#include "EQPlayer.h"


#include "EQ_Character.h"
#include "EQPMInfo.h"
void EQPlayer::SetHeights()   // 0x0051f79b
{
    float heightValue;
    float cho;
    float cmtf;
    unsigned short raceForOffsets;

    FitHeight = 0.0f;
    EQPMInfo* a = ActorInfo;
    if (a != 0) {
        unsigned short race0 = Race;
        if (race0 == RACE_BOAT) {
            SetNoGrav(2); // 0x0052094c
            ActorInfo->LevitationSize = 4;
            ActorInfo->LevitationMovementModifier = 0.005f;
        } else if (race0 == RACE_SHIP || race0 == RACE_LAUNCH || race0 == RACE_GHOST_SHIP) {
            a->IsAffectedByGravity = 0;
        }
    }

    if (Height <= 0.0f) {   // 0x005e6f4c
        switch (Race) {
        case RACE_WOLF: case RACE_WOLF_ELEMENTAL:
            if (Gender == GENDER_NEUTER) goto L_three;
            Height = 6.0f; break;
        case RACE_GNOME:
L_three:
            Height = 3.0f; break;
        case RACE_CLOCKWORK_GNOME:
            Height = 3.0f; break;
        case RACE_HALF_ELF:
            Height = 5.5f; break;
        case RACE_HALFLING: case RACE_RIVERVALE_CITIZEN:
            Height = 3.5f; break;
        case RACE_FAYGUARD:
            Height = 5.0f; break;
        case RACE_WOOD_ELF: case RACE_DARK_ELF: case RACE_NERIAK_CITIZEN:
            Height = 5.0f; break;
        case RACE_BEAR:
            Height = 4.7f; break;
        case RACE_TROLL: case RACE_GROBB_CITIZEN:
            Height = 8.0f; break;
        case RACE_HUMAN:
            Height = 6.0f; break;
        case RACE_ERUDITE:
            Height = 6.0f; break;
        case RACE_HIGH_ELF:
            Height = 6.0f; break;
        case RACE_FISH:
            Height = 6.0f; break;
        case RACE_ERUDITE_CITIZEN:
            Height = 6.0f; break;
        case RACE_IKSAR:
            Height = 6.0f; break;
        case RACE_BARBARIAN: case RACE_HALAS_CITIZEN: case RACE_VAH_SHIR:
            Height = 7.0f; break;
        case RACE_DWARF: case RACE_KALADIM_CITIZEN:
            Height = 4.0f; break;
        case RACE_OGRE: case RACE_OGGOK_CITIZEN:
            Height = 9.0f; break;
        default:
            Height = 6.0f; break;
        }
        heightValue = Height;
    } else {
        unsigned short r = Race;
        heightValue = Height;
        if (r == RACE_TIGER || ((r == RACE_WOLF || r == RACE_WOLF_ELEMENTAL) && Gender == GENDER_NEUTER))
            heightValue = heightValue * 0.45f;
    }

    ModelHeightOffset = 3.125f;
    CameraHeightOffset = 6.2f;
    if (ActorInfo != 0) {
        { float hv = heightValue; ActorInfo->ScaleFactor = hv * *(float*)&g_0x005e6208; }
        ModelHeightOffset = ModelHeightOffset * ActorInfo->ScaleFactor;
        CameraHeightOffset = (float)(CameraHeightOffset) * ActorInfo->ScaleFactor;   // the (float) is the name's own type but kept on purpose (measured): without it this function's code changes
    } else {
        EQTRACE((int)"LocalInfo is NULL! (in SetHeights())\n");   // 0x00402314; 0x006103bc
    }

    switch (Race) {   // race ids; the cases without a client text (GetRaceDesc names none) stay numbers
    case 0x8e: case 0x8f:
        CameraHeightOffset = 6.0f;
        ModelHeightOffset = 0.0f;
        if (ActorInfo == 0) {
L_eqtrace:
            EQTRACE((int)"LocalInfo is NULL! (in SetHeights())\n");   // 0x00402314; 0x006103bc
            goto L_fb36;
        }
        goto L_setmhm;
    case RACE_BOAT: case 0xfc:
        ModelHeightOffset = 0.1f;
        CameraHeightOffset = 1.0f;
        if (ActorInfo == 0) { EQTRACE((int)"LocalInfo is NULL! (in SetHeights())\n"); goto L_fb36; }   // 0x00402314; 0x006103bc
        goto L_setmhm;
    case RACE_GHOST_SHIP: case RACE_LAUNCH:
        ModelHeightOffset = 0.1f;
        CameraHeightOffset = 1.0f;
        if (ActorInfo == 0) { EQTRACE((int)"LocalInfo is NULL! (in SetHeights())\n"); goto L_fb36; }   // 0x00402314; 0x006103bc
        goto L_setmhm;
    case RACE_GIANT_RAT: case RACE_ALLIGATOR:
        CameraHeightOffset = 3.0f;
        FitHeight = ModelHeightOffset * 0.75f;
        goto L_fb36;
    case RACE_LAVA_DRAGON: case RACE_WURM: case RACE_GHOST_DRAGON:
        CameraHeightOffset = 34.5f;
        ModelHeightOffset = 20.0f;
        if (ActorInfo == 0) { EQTRACE((int)"LocalInfo is NULL! (in SetHeights())\n"); goto L_fb36; }   // 0x00402314; 0x006103bc
        goto L_setmhm;
    case RACE_LION:
        CameraHeightOffset = 5.0f;
        goto L_fb36;
    case RACE_SHIP:
        ModelHeightOffset = 0.1f;
        CameraHeightOffset = 1.0f;
        if (ActorInfo != 0) { ActorInfo->ScaleFactor = 2.0f; goto L_fb36; }
        goto L_eqtrace;
    case RACE_EYE_OF_ZOMM:
        cmtf = 3.0f;   // 0x005e8594
        CameraHeightOffset = cmtf;
        ModelHeightOffset = cmtf;
        if (ActorInfo != 0) { ActorInfo->ScaleFactor = 0.05f; goto L_fb36; }
        goto L_eqtrace;
    case RACE_WOLF_ELEMENTAL: case RACE_DIRE_WOLF:
        CameraHeightOffset = 3.9f;
        if (Type == 0) ModelHeightOffset = 2.5f;
        goto L_fb36;
    default:
        goto L_fb36;
    }
L_setmhm:
    ActorInfo->ScaleFactor = 1.0f;
L_fb36:
    if (ActorInfo != 0) {
        ActorInfo->JumpHeightModifier = 1.35f;
        ActorInfo->SwimJumpHeightModifier = ActorInfo->JumpHeightModifier * 2.5f;
    }
    if (ActorInfo != 0) {
        if (ModelHeightOffset >= 4.0f)
            ActorInfo->Unknown1AC = ModelHeightOffset * 0.3f;
        else
            ActorInfo->Unknown1AC = ModelHeightOffset * 0.6f;
        EQPMInfo* pa = ActorInfo;
        if (pa->Unknown1AC < 0.3f) pa->Unknown1AC = 0.3f;
        if (Race == RACE_SHIP && g_pCharInfo != 0) {
            EQ_PC* ci = g_pCharInfo;
            int cont = ci->ZoneId;
            if (cont == 0x54 || cont == 0x60 || cont == 0x5d || cont == 0x6e) {
                ActorInfo->Unknown270 = 1;
            }
        }
        InitSneakMod(); // 0x0051f72c
    }
    if (CharInfo != 0) {
        CharInfo->InitInnates(Race, (unsigned short)Class); // 0x004bd4f5
    }
    if (ModelHeightOffset == 0.0f) {   // 0x005e6f4c
        ModelHeightOffset = 0.1f;
    }
}
