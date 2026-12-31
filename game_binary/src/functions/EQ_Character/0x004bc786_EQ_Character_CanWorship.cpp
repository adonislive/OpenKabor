// 0x004bc786 -- EXP1: the 15 CanWorship callees are MEMBER functions (ECX=this, RET 8 cleans 2 args).
// this stays live in ECX across the classId override => override dest must be slot2/EDX => DL,
// the store sinks to the merge, and 0x80 goes to EDX.
#include "EQ_Character.h"
// 0x004bc786

char EQ_Character::CanWorship(short raceId, short classId, unsigned char deityId)
{
    if (raceId == -1)
        raceId = Race;
    unsigned char clsId;
    if (classId == -1)
        clsId = Class - 1;
    else
        clsId = (unsigned char)classId;

    switch ((int)raceId) {
    case RACE_HUMAN:     return HumanCanWorship(clsId, deityId);
    case RACE_BARBARIAN:     return BarbarianCanWorship(clsId, deityId);
    case RACE_ERUDITE:     return EruditeCanWorship(clsId, deityId);
    case RACE_WOOD_ELF:     return ElfCanWorship(clsId, deityId);
    case RACE_HIGH_ELF:     return HighElfCanWorship(clsId, deityId);
    case RACE_DARK_ELF:     return DarkElfCanWorship(clsId, deityId);
    case RACE_HALF_ELF:     return HalfElfCanWorship(clsId, deityId);
    case RACE_DWARF:     return DwarfCanWorship(clsId, deityId);
    case RACE_TROLL:     return TrollCanWorship(clsId, deityId);
    case RACE_OGRE:    return OgreCanWorship(clsId, deityId);
    case RACE_HALFLING:    return HalflingCanWorship(clsId, deityId);
    case RACE_GNOME:    return GnomeCanWorship(clsId, deityId);
    case RACE_IKSAR:  return IksarCanWorship(clsId, deityId);
    case RACE_VAH_SHIR:  return VahShirCanWorship(clsId, deityId);
    case 0x14a: return FroglokCanWorship(clsId, deityId);
    }
    return 0;
}
