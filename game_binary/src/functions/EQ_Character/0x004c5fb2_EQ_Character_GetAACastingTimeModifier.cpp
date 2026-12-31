#include "EQ_Spell.h"
// 0x004c5fb2 EQ_Character_GetAACastingTimeModifier  member fn, ECX=this, RET 4
// this = EQ_Character*, 1 stack param = EQ_Spell* spellData


#include "EQ_Character.h"
#include "EQPlayer.h"

int EQ_Character::GetAACastingTimeModifier(EQ_Spell* spellData)
{
    if (SpawnInfo == 0) return 0;
    if ((int)SpawnInfo->ActorInfo == 0) return 0;
    if (spellData == 0) return 0;

    unsigned int castingTime = spellData->CastTime;
    int percentModifier = 100;
    int rank;

    if ((char)spellData->SpellType != 0) {
        if (castingTime >= 4000 && spellData->DurationType != 0) {
            rank = GetAbility(0x1b);
            if (rank != 0) {
                if (rank == 1) percentModifier = 0x5f;
                else if (rank == 2) percentModifier = 0x55;
                else if (rank == 3) percentModifier = 0x4b;
                castingTime = (percentModifier * castingTime) / 100;
            }
            rank = GetAbility(0x30);
            if (rank != 0) {
                if (rank == 1) percentModifier = 0x5a;
                else if (rank == 2) percentModifier = 0x4b;
                else if (rank == 3) percentModifier = 0x32;
                castingTime = (percentModifier * castingTime) / 100;
            }
        }
        if ((char)spellData->SpellType != 0)
            goto LAB_60cd;
    }

    if (castingTime >= 4000 && spellData->DurationType == 0
        && spellData->SpellAffectIndex(0) != 0 // 0x004d79c8
        && GetAbility(0x17) == 3) {
        rank = GetAbility(0x2c);
        if (rank == 1) percentModifier = 0x62;
        else if (rank == 2) percentModifier = 0x5f;
        else if (rank == 3) percentModifier = 0x5a;
        castingTime = (percentModifier * castingTime) / 100;
    }

LAB_60cd:
    if (spellData->SpellAffectIndex(0x58) != 0 // 0x004d79c8
        && (rank = GetAbility(0x2a)) != 0) {
        if (rank == 1) percentModifier = 0x5a;
        else if (rank == 2) percentModifier = 0x4b;
        else if (rank == 3) percentModifier = 0x32;
        castingTime = (percentModifier * castingTime) / 100;
    }

    if (Class == CLASS_MAGICIAN
        && (spellData->SpellAffectIndex(0x20) != 0 // 0x004d79c8
            || spellData->SpellAffectIndex(0x21) != 0 // 0x004d79c8
            || spellData->ID == 0x790
            || spellData->ID == 0x6eb)
        && (rank = GetAbility(0xdf)) != 0) {
        if (rank == 1) percentModifier = 0x5a;
        else if (rank == 2) percentModifier = 0x4b;
        else if (rank == 3) percentModifier = 0x32;
        castingTime = (percentModifier * castingTime) / 100;
    }

    unsigned char level = Level;
    if (level > 0x32) {
        char classType = Class;
        if (classType == CLASS_RANGER || classType == CLASS_SHADOWKNIGHT || classType == CLASS_PALADIN || classType == CLASS_BEASTLORD) {
            if (castingTime >= 3000 && (char)spellData->SpellType == 0) {
                castingTime = (int)((100.0f - (level - 0x32) * 3.0f) * 0.01f * (double)castingTime);
            }
        }
    }

    return castingTime - spellData->CastTime;
}
