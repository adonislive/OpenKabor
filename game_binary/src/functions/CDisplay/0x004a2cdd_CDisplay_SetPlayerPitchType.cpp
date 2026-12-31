// 0x004a2cdd CDisplay_SetPlayerPitchType
// Callee = t3dSetActorSurfacePitchType (ghidra decompile).
#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // t3dSetActorSurfacePitchType



// 0x004a2cdd
int CDisplay::SetPlayerPitchType(EQPlayer *entity)
{
    int inst;
    if (entity != 0 && entity->ActorInfo != 0 && (inst = (int)entity->ActorInfo->ActorInstance) != 0) {
        if (entity->StandingState == 0x78 || entity->StandingState == 0x73) {
            t3dSetActorSurfacePitchType(inst, 3);   // 0x007f9ad0
            return 1;
        }
        switch (entity->Race) {   // race ids; the cases without a client text (GetRaceDesc names none) stay numbers
        case RACE_WERE_WOLF: case RACE_CENTAUR: case RACE_GORILLA: case RACE_WOLF: case RACE_BEAR:
        case RACE_KOBOLD: case RACE_LAVA_DRAGON: case RACE_LION: case RACE_TIGER: case RACE_PUMA:
        case RACE_SKUNK: case RACE_ARMADILLO: case RACE_MAMMOTH: case RACE_SABERTOOTH_CAT: case RACE_WOLF_ELEMENTAL:
        case RACE_GORGON: case RACE_DRAGON_SKELETON: case RACE_UNICORN: case RACE_RHINO: case RACE_WURM:
        case RACE_GHOST_DRAGON: case RACE_SHIKNAR: case RACE_ROCKHOPPER: case RACE_OWLBEAR: case RACE_HORSE:
        case RACE_SHISSAR: case RACE_SCARLET_CHEETAH: case RACE_SONIC_WOLF: case RACE_LUJEIN: case 0xf5:
        case 0x111: case 0x118: case 0x11a: case 0x11f: case 0x129:
        case 0x130: case 0x131: case 0x13a: case 0x13f: case 0x141:
            t3dSetActorSurfacePitchType(inst, 2);   // 0x007f9ad0
            break;
        case RACE_BEETLE: case RACE_GELATINOUS_CUBE: case RACE_GIANT_RAT: case RACE_GIANT_SNAKE: case RACE_GIANT_SPIDER:
        case RACE_DRACNID: case RACE_REANIMATED_HAND: case RACE_SNAKE_ELEMENTAL: case RACE_ALLIGATOR: case RACE_SCORPION:
        case RACE_GOO: case RACE_IKSAR_SCORPION: case RACE_UNDERBULK: case RACE_VACUUM_WORM: case RACE_LIGHTCRAWLER:
        case RACE_GROUND_SHAKER: case RACE_ENT: case 0xf6: case 0x103: case 0x114:
        case 0x119: case 0x12e: case 0x13c: case 0x146: case 0x147:
            t3dSetActorSurfacePitchType(inst, 3);   // 0x007f9ad0
            break;
        default:
            t3dSetActorSurfacePitchType(inst, 1);   // 0x007f9ad0
            break;
        }
        return 1;
    }
    return 0;
}

