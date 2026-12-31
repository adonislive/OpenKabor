// 0x004effec setSkillsByLevel

#include "SkillManager.h"
class EQ_PC;
extern "C" int GetMaxSkill(EQ_PC* playerPtr, short skillIndex);        // 0x004ef9e6
#include "EQMisc.h"
#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQ_PC.h"

int __cdecl setSkillsByLevel(EQ_PC* playerData)   // 0x004effec
{
    short levelDifference;
    int skillLimit;
    int cap;
    short skillIndex;
    short* currentSkillPtr;
    unsigned char minLevel;
    EQ_PC* playerPtr;
    SkillManager** dictWalker;

    playerPtr = playerData;
    playerPtr->PracticePoints = (playerPtr->Level + 1) * 5;
    for (skillIndex = 0, dictWalker = SkillDict, currentSkillPtr = playerPtr->Skills; skillIndex < 100; ) {
        if (*currentSkillPtr != 0xff) {
            minLevel = (*dictWalker)->MinLevel[playerPtr->Class];
            levelDifference = (unsigned short)playerPtr->Level - (unsigned short)minLevel;
            if (levelDifference >= 0) {
                *currentSkillPtr = ((unsigned short)minLevel + levelDifference) * 2 + 2;
                skillLimit = GetMaxSkill(playerPtr, skillIndex);   // 0x004ef9e6
                if (*currentSkillPtr > skillLimit) {
                    cap = GetMaxSkill(playerPtr, skillIndex);   // 0x004ef9e6
                    *currentSkillPtr = (short)cap;
                }
            }
            else {
                *currentSkillPtr = 0xfe;
            }
        }
        dictWalker++;
        skillIndex = skillIndex + 1;
        currentSkillPtr = currentSkillPtr + 1;
    }

    switch (playerPtr->Class) {
    case CLASS_WARRIOR:
        setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(1), (short)(5));
        setskill(playerPtr, (unsigned char)(3), (short)(5));
        setskill(playerPtr, (unsigned char)(2), (short)(5));
        setskill(playerPtr, (unsigned char)(0x24), (short)(5));
        setskill(playerPtr, (unsigned char)(10), (short)(5));
        setskill(playerPtr, (unsigned char)(7), (short)(5));
        setskill(playerPtr, (unsigned char)(0x14), (short)(5));
        setskill(playerPtr, (unsigned char)(0x22), (short)(5));
        setskill(playerPtr, (unsigned char)(0x13), (short)(5));
        setskill(playerPtr, (unsigned char)(0x25), (short)(5));
        setskill(playerPtr, (unsigned char)(0x10), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1e), (short)(5));
        setskill(playerPtr, (unsigned char)(0x16), (short)(5));
        setskill(playerPtr, (unsigned char)(0x49), (short)(5));
        break;
    case CLASS_CLERIC:
        setskill(playerPtr, (unsigned char)(0x21), (short)(4));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(0), (short)(4));
        setskill(playerPtr, (unsigned char)(2), (short)(4));
        setskill(playerPtr, (unsigned char)(0x13), (short)(4));
        setskill(playerPtr, (unsigned char)(9), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1f), (short)(4));
        setskill(playerPtr, (unsigned char)(4), (short)(5));
        setskill(playerPtr, (unsigned char)(5), (short)(5));
        setskill(playerPtr, (unsigned char)(0xd), (short)(5));
        setskill(playerPtr, (unsigned char)(0xe), (short)(5));
        setskill(playerPtr, (unsigned char)(0x12), (short)(5));
        setskill(playerPtr, (unsigned char)(0x18), (short)(5));
        goto LAB_004f06c5;
    case CLASS_PALADIN:
        setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(1), (short)(5));
        setskill(playerPtr, (unsigned char)(3), (short)(5));
        setskill(playerPtr, (unsigned char)(2), (short)(5));
        setskill(playerPtr, (unsigned char)(10), (short)(5));
        setskill(playerPtr, (unsigned char)(0x14), (short)(5));
        setskill(playerPtr, (unsigned char)(0x22), (short)(5));
        setskill(playerPtr, (unsigned char)(0x13), (short)(5));
        setskill(playerPtr, (unsigned char)(0x25), (short)(5));
        setskill(playerPtr, (unsigned char)(0x10), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1f), (short)(5));
        setskill(playerPtr, (unsigned char)(4), (short)(5));
        setskill(playerPtr, (unsigned char)(5), (short)(5));
        setskill(playerPtr, (unsigned char)(0xd), (short)(5));
        setskill(playerPtr, (unsigned char)(0xe), (short)(5));
        setskill(playerPtr, (unsigned char)(0x12), (short)(5));
        setskill(playerPtr, (unsigned char)(0x18), (short)(5));
        setskill(playerPtr, (unsigned char)(0x49), (short)(5));
        break;
    case CLASS_RANGER:
        setskill(playerPtr, (unsigned char)(0x35), (short)(5));
        setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(1), (short)(5));
        setskill(playerPtr, (unsigned char)(3), (short)(5));
        setskill(playerPtr, (unsigned char)(0x24), (short)(5));
        setskill(playerPtr, (unsigned char)(10), (short)(5));
        setskill(playerPtr, (unsigned char)(7), (short)(5));
        setskill(playerPtr, (unsigned char)(0x16), (short)(5));
        setskill(playerPtr, (unsigned char)(0x14), (short)(5));
        setskill(playerPtr, (unsigned char)(0x22), (short)(5));
        setskill(playerPtr, (unsigned char)(0x13), (short)(5));
        setskill(playerPtr, (unsigned char)(0x25), (short)(5));
        setskill(playerPtr, (unsigned char)(0x10), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1e), (short)(5));
        setskill(playerPtr, (unsigned char)(0x16), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1f), (short)(5));
        setskill(playerPtr, (unsigned char)(4), (short)(5));
        setskill(playerPtr, (unsigned char)(5), (short)(5));
        setskill(playerPtr, (unsigned char)(0xd), (short)(5));
        setskill(playerPtr, (unsigned char)(0xe), (short)(5));
        setskill(playerPtr, (unsigned char)(0x12), (short)(5));
        setskill(playerPtr, (unsigned char)(0x18), (short)(5));
        setskill(playerPtr, (unsigned char)(0x49), (short)(5));
        break;
    case CLASS_SHADOWKNIGHT:
        setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(1), (short)(5));
        setskill(playerPtr, (unsigned char)(3), (short)(5));
        setskill(playerPtr, (unsigned char)(2), (short)(5));
        setskill(playerPtr, (unsigned char)(10), (short)(5));
        setskill(playerPtr, (unsigned char)(0x24), (short)(5));
        setskill(playerPtr, (unsigned char)(0x14), (short)(5));
        setskill(playerPtr, (unsigned char)(0x22), (short)(5));
        setskill(playerPtr, (unsigned char)(0x13), (short)(5));
        setskill(playerPtr, (unsigned char)(0x25), (short)(5));
        setskill(playerPtr, (unsigned char)(0x10), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1f), (short)(5));
        setskill(playerPtr, (unsigned char)(4), (short)(5));
        setskill(playerPtr, (unsigned char)(5), (short)(5));
        setskill(playerPtr, (unsigned char)(0xd), (short)(5));
        setskill(playerPtr, (unsigned char)(0xe), (short)(5));
        setskill(playerPtr, (unsigned char)(0x12), (short)(5));
        setskill(playerPtr, (unsigned char)(0x18), (short)(5));
        break;
    case CLASS_DRUID:
        setskill(playerPtr, (unsigned char)(0x21), (short)(4));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(0), (short)(4));
        setskill(playerPtr, (unsigned char)(2), (short)(4));
        setskill(playerPtr, (unsigned char)(0x13), (short)(4));
        setskill(playerPtr, (unsigned char)(9), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1f), (short)(5));
        setskill(playerPtr, (unsigned char)(4), (short)(5));
        setskill(playerPtr, (unsigned char)(5), (short)(5));
        setskill(playerPtr, (unsigned char)(0xd), (short)(5));
        setskill(playerPtr, (unsigned char)(0xe), (short)(5));
        setskill(playerPtr, (unsigned char)(0x12), (short)(5));
        setskill(playerPtr, (unsigned char)(0x18), (short)(5));
        setskill(playerPtr, (unsigned char)(0x32), (short)(5));
        goto LAB_004f06c5;
    case CLASS_MONK:
        setskill(playerPtr, (unsigned char)(0x16), (short)(7));
        if (playerPtr->Level >= 0xf)
            setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        else
            setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        if (playerPtr->Level >= 0x12) {
            setskill(playerPtr, (unsigned char)(0), (short)(5));
            setskill(playerPtr, (unsigned char)(2), (short)(5));
            setskill(playerPtr, (unsigned char)(0x1c), (short)(5));
        }
        else {
            setskill(playerPtr, (unsigned char)(0), (short)(5));
            setskill(playerPtr, (unsigned char)(2), (short)(5));
            setskill(playerPtr, (unsigned char)(0x1c), (short)(5));
        }
        setskill(playerPtr, (unsigned char)(0x33), (short)(5));
        setskill(playerPtr, (unsigned char)(0x19), (short)(5));
        setskill(playerPtr, (unsigned char)(0x20), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1e), (short)(5));
        setskill(playerPtr, (unsigned char)(0xb), (short)(5));
        setskill(playerPtr, (unsigned char)(0x13), (short)(5));
        setskill(playerPtr, (unsigned char)(0x14), (short)(5));
        setskill(playerPtr, (unsigned char)(0x10), (short)(5));
        setskill(playerPtr, (unsigned char)(0x25), (short)(5));
        setskill(playerPtr, (unsigned char)(0x27), (short)(5));
        setskill(playerPtr, (unsigned char)(0x26), (short)(5));
        setskill(playerPtr, (unsigned char)(0x34), (short)(5));
        setskill(playerPtr, (unsigned char)(0x17), (short)(5));
        setskill(playerPtr, (unsigned char)(0x15), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1a), (short)(5));
        break;
    case CLASS_BARD:
        setskill(playerPtr, (unsigned char)(0x16), (short)(5));
        setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(0), (short)(5));
        setskill(playerPtr, (unsigned char)(1), (short)(5));
        setskill(playerPtr, (unsigned char)(0x24), (short)(5));
        setskill(playerPtr, (unsigned char)(0x33), (short)(5));
        setskill(playerPtr, (unsigned char)(0x13), (short)(5));
        setskill(playerPtr, (unsigned char)(0xc), (short)(5));
        setskill(playerPtr, (unsigned char)(0x29), (short)(5));
        setskill(playerPtr, (unsigned char)(0x31), (short)(5));
        setskill(playerPtr, (unsigned char)(0x36), (short)(5));
        break;
    case CLASS_ROGUE:
        setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(1), (short)(5));
        setskill(playerPtr, (unsigned char)(3), (short)(5));
        setskill(playerPtr, (unsigned char)(7), (short)(5));
        setskill(playerPtr, (unsigned char)(0x24), (short)(5));
        setskill(playerPtr, (unsigned char)(0x33), (short)(5));
        setskill(playerPtr, (unsigned char)(0x13), (short)(5));
        setskill(playerPtr, (unsigned char)(8), (short)(5));
        setskill(playerPtr, (unsigned char)(0x14), (short)(5));
        setskill(playerPtr, (unsigned char)(0x22), (short)(5));
        setskill(playerPtr, (unsigned char)(0x25), (short)(5));
        setskill(playerPtr, (unsigned char)(0x16), (short)(5));
        break;
    case CLASS_SHAMAN:
        setskill(playerPtr, (unsigned char)(0x21), (short)(4));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(0), (short)(4));
        setskill(playerPtr, (unsigned char)(2), (short)(4));
        setskill(playerPtr, (unsigned char)(0x13), (short)(4));
        setskill(playerPtr, (unsigned char)(9), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1f), (short)(5));
        setskill(playerPtr, (unsigned char)(4), (short)(5));
        setskill(playerPtr, (unsigned char)(5), (short)(5));
        setskill(playerPtr, (unsigned char)(0xd), (short)(5));
        setskill(playerPtr, (unsigned char)(0xe), (short)(5));
        setskill(playerPtr, (unsigned char)(0x12), (short)(5));
        setskill(playerPtr, (unsigned char)(0x18), (short)(5));
        goto LAB_004f06c5;
    case CLASS_NECROMANCER:
    case CLASS_WIZARD:
    case CLASS_MAGICIAN:
    case CLASS_ENCHANTER:
        setskill(playerPtr, (unsigned char)(0x21), (short)(3));
        setskill(playerPtr, (unsigned char)(0xf), (short)(3));
        setskill(playerPtr, (unsigned char)(0x24), (short)(3));
        setskill(playerPtr, (unsigned char)(0x33), (short)(3));
        setskill(playerPtr, (unsigned char)(0x13), (short)(3));
        setskill(playerPtr, (unsigned char)(0x1f), (short)(5));
        setskill(playerPtr, (unsigned char)(4), (short)(5));
        setskill(playerPtr, (unsigned char)(5), (short)(5));
        setskill(playerPtr, (unsigned char)(0xd), (short)(5));
        setskill(playerPtr, (unsigned char)(0xe), (short)(5));
        setskill(playerPtr, (unsigned char)(0x12), (short)(5));
        setskill(playerPtr, (unsigned char)(0x18), (short)(5));
LAB_004f06c5:
        playerPtr->Skills[SKILL_SPECIALIZE_ABJURE] = 0x31;
        playerPtr->Skills[SKILL_SPECIALIZE_ALTERATION] = 0x31;
        playerPtr->Skills[SKILL_SPECIALIZE_CONJURATION] = 0x31;
        playerPtr->Skills[SKILL_SPECIALIZE_DIVINATION] = 0x31;
        playerPtr->Skills[SKILL_SPECIALIZE_EVOCATION] = 0x31;
        break;
    case CLASS_BEASTLORD:
        setskill(playerPtr, (unsigned char)(0x16), (short)(5));
        setskill(playerPtr, (unsigned char)(0x21), (short)(5));
        setskill(playerPtr, (unsigned char)(0xf), (short)(5));
        setskill(playerPtr, (unsigned char)(0), (short)(5));
        setskill(playerPtr, (unsigned char)(2), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1c), (short)(5));
        setskill(playerPtr, (unsigned char)(0x24), (short)(5));
        setskill(playerPtr, (unsigned char)(0x33), (short)(5));
        setskill(playerPtr, (unsigned char)(0xb), (short)(5));
        setskill(playerPtr, (unsigned char)(0x13), (short)(5));
        setskill(playerPtr, (unsigned char)(0x25), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1e), (short)(5));
        setskill(playerPtr, (unsigned char)(0x1f), (short)(5));
        setskill(playerPtr, (unsigned char)(4), (short)(5));
        setskill(playerPtr, (unsigned char)(5), (short)(5));
        setskill(playerPtr, (unsigned char)(0xd), (short)(5));
        setskill(playerPtr, (unsigned char)(0xe), (short)(5));
        setskill(playerPtr, (unsigned char)(0x12), (short)(5));
        setskill(playerPtr, (unsigned char)(0x18), (short)(5));
        break;
    }

    switch ((unsigned short)playerPtr->Race) {
    case RACE_WOOD_ELF:
        playerPtr->Skills[SKILL_FORAGE] = 0x32;
        break;
    case RACE_HALFLING:
        playerPtr->Skills[SKILL_SNEAK] = 0x32;
        break;
    case RACE_DWARF:
        playerPtr->Skills[SKILL_SENSE_HEADING] = 0x32;
        goto LAB_004f0828;
    case RACE_GNOME:
        playerPtr->Skills[SKILL_TINKERING] = 0x32;
        goto LAB_004f0828;
    case RACE_IKSAR:
        playerPtr->Skills[SKILL_SWIMMING] = 100;
        playerPtr->Skills[SKILL_FORAGE] = 0x32;
        goto LAB_004f0828;
    case RACE_VAH_SHIR:
        playerPtr->Skills[SKILL_SNEAK] = 0x32;
        playerPtr->Skills[SKILL_HIDE] = 0x32;
        playerPtr->Skills[SKILL_SAFE_FALL] = 100;
        goto LAB_004f0828;
    default:
        goto LAB_004f0828;
    }
    playerPtr->Skills[SKILL_HIDE] = 0x32;
LAB_004f0828:
    if ((char)playerPtr->SpawnInfo->IsGameMaster != '\0') {
        setskill(playerPtr, (unsigned char)(0x38), (short)(5));
        setskill(playerPtr, (unsigned char)(0x39), (short)(5));
        setskill(playerPtr, (unsigned char)(0x3a), (short)(5));
        setskill(playerPtr, (unsigned char)(0x3b), (short)(5));
        setskill(playerPtr, (unsigned char)(0x3c), (short)(5));
        setskill(playerPtr, (unsigned char)(0x3d), (short)(5));
        setskill(playerPtr, (unsigned char)(0x3f), (short)(5));
        setskill(playerPtr, (unsigned char)(0x40), (short)(5));
        setskill(playerPtr, (unsigned char)(0x41), (short)(5));
        setskill(playerPtr, (unsigned char)(0x40), (short)(5));
        setskill(playerPtr, (unsigned char)(0x44), (short)(5));
        setskill(playerPtr, (unsigned char)(0x45), (short)(5));
    }
    return 1;
}
