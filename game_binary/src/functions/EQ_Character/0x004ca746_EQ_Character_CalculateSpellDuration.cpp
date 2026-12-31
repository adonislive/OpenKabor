#include "EQ_Spell.h"
// 0x004ca746 EQ_Character_CalculateSpellDuration
// member function, ECX=this, RET 0xc cleans 3 stack args (spellData, casterLevel, isQuery)
// switch on DurationType (1..0xc + peeled case 0x32), focus-ability override to 10000
// SIZE MATCHED. Residual = 15B: the `xor ax,ax` return-0 block must sink PAST the ret
// (backward `eb f5` to the shared epilogue); c2 currently lays it before the epilogue.


#include "EQ_Character.h"
#include "EQPlayer.h"

short EQ_Character::CalculateSpellDuration(EQ_Spell* spellData, unsigned char casterLevel, char isQuery)
{
    unsigned int durationType;
    unsigned int duration;
    unsigned int maxDuration;
    int calculatedDuration;

    calculatedDuration = 0;
    if (spellData == 0) return 0;
    durationType = (unsigned int)spellData->DurationType;
    if (durationType != 0) {
    calculatedDuration = 0x32;
    switch (durationType) {
    case 1:
        calculatedDuration = casterLevel;
        if ((calculatedDuration & ~1) < 2)
            calculatedDuration = 1;
        else
            calculatedDuration = (unsigned int)calculatedDuration >> 1;
        break;
    case 2:
        if ((casterLevel & ~1) < 2)
            duration = 1;
        else
            duration = (unsigned int)(casterLevel >> 1);
        calculatedDuration = duration + 5;
        break;
    case 3:
        duration = (unsigned int)casterLevel;
        goto LAB_809;
    case 4:
        break;
    case 5:
        calculatedDuration = 2;
        break;
    case 6:
        calculatedDuration = (casterLevel >> 1) + 2;
        break;
    case 7:
        calculatedDuration = (unsigned int)casterLevel;
        break;
    case 0xc:
        calculatedDuration = (unsigned int)(casterLevel >> 2);
        if ((unsigned int)calculatedDuration < 1)
            calculatedDuration = 1;
        break;
    case 8:
        calculatedDuration = casterLevel + 10;
        break;
    case 9:
        calculatedDuration = (unsigned int)casterLevel * 2 + 10;
        break;
    case 10:
        calculatedDuration = (unsigned int)casterLevel * 3 + 10;
        break;
    case 0xb:
        duration = casterLevel + 3;
LAB_809:
        calculatedDuration = duration * 0x1e;
        break;
    case 0x32:
        return 0xffff;
    default:
        if (isQuery) return 0xfffe;
        if (durationType >= 0xc8) {
            calculatedDuration = durationType;
            break;
        }
        return 0;
    }
LAB_clamp:
    maxDuration = (unsigned int)spellData->DurationValue1;
    if (maxDuration > 0 && maxDuration < calculatedDuration)
        calculatedDuration = maxDuration;
    }
    if ((char)spellData->SpellType != 0 && durationType != 0 &&
        SpawnInfo != 0 &&
        (int)SpawnInfo->ActorInfo != 0 &&
        GetAbility(0x37) != 0 &&
        (unsigned char)(spellData)->SpellAffectIndex(0x3a) != 0) { // 0x004d79c8
        calculatedDuration = 10000;
    }
    return (short)calculatedDuration;
}
