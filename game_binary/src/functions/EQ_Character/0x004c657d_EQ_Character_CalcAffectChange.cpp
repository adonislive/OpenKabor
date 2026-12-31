#include "EQ_Spell.h"
// 0x004c657d EQ_Character_CalcAffectChange

#include <stdlib.h>  // abs (the real C runtime header)

#include "EQMisc.h"

#include "EQ_Character.h"
// 0x004c657d

short EQ_Character::CalcAffectChange(EQ_Spell* spellData, unsigned char casterLevel, unsigned char effectIndex, _GAMEBUFFINFO* buffSlotPtr)   // buffSlotPtr: the buff record (a buff slot or an item's), or 0
{
    int t;
    short effectValue = 0;
    short baseEffectValue = (short)abs((int)spellData->Base[effectIndex]);  // 0x005c7180
    if (BardCastBard(spellData, Class)) {
        int bardSkillBonus = 0;
        int ab = GetAbility(0x5e);
        if (ab != 0) {
            if (ab == 1) bardSkillBonus = 1;
            else if (ab == 2) bardSkillBonus = 3;
            else if (ab == 3) bardSkillBonus = 5;
            casterLevel = casterLevel + (unsigned char)bardSkillBonus;
        }
    }
    int calc = (int)(signed char)spellData->Calc[effectIndex];
    int r;
    switch (calc) {
    case 0x64:
        effectValue = 0;
        break;
    case 0x65:
        casterLevel = casterLevel >> 1;
        effectValue = casterLevel;
        break;
    case 0x66:
        effectValue = casterLevel;
        break;
    case 0x67:
        effectValue = casterLevel * 2;
        break;
    case 0x68:
        effectValue = casterLevel * 3;
        break;
    case 0x69:
        effectValue = casterLevel * 4;
        break;
    case 0x6d:
        casterLevel = casterLevel >> 2;
        effectValue = casterLevel;
        break;
    case 0x6e:
        effectValue = (int)casterLevel / 6;
        break;
    case 0x6f: {
        short v = casterLevel -0x10;
        if (v > 0) effectValue = v * 3 * 2;
        break;
    }
    case 0x70: {
        short v = casterLevel -0x18;
        if (v > 0) effectValue = v * 8;
        break;
    }
    case -0x80: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v * 5;
        break;
    }
    case -0x7c: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v * 0x19;
        break;
    }
    case 0x78:
        if (spellData->DurationType != 0 && buffSlotPtr != 0) {
            short d = CalculateSpellDuration(spellData, casterLevel, 0);
            effectValue = (unsigned short)(d - buffSlotPtr->Ticks) * 5;
            if (baseEffectValue >= 0) effectValue = -effectValue;
        }
        break;
    case 0x7a:
        if (spellData->DurationType != 0 && buffSlotPtr != 0) {
            short d = CalculateSpellDuration(spellData, casterLevel, 0);
            effectValue = (unsigned short)(d - buffSlotPtr->Ticks) * 0xc;
            if (baseEffectValue >= 0) effectValue = -effectValue;
        }
        break;
    case 0x77:
        casterLevel = casterLevel >> 3;
        effectValue = casterLevel;
        break;
    case 0x79:
        effectValue = (int)casterLevel / 3;
        break;
    case 0x71: {
        short v = casterLevel -0x22;
        if (v > 0) effectValue = v * 5 * 2;
        break;
    }
    case 0x72: {
        short v = casterLevel -0x2c;
        if (v > 0) effectValue = v * 0xf;
        break;
    }
    case 0x73: {
        short v = casterLevel -0xf;
        if (v > 0) effectValue = v * 7;
        break;
    }
    case 0x74: {
        short v = casterLevel -0x18;
        if (v > 0) effectValue = v * 5 * 2;
        break;
    }
    case 0x75: {
        short v = casterLevel -0x22;
        if (v > 0) effectValue = v * 0xd;
        break;
    }
    case 0x76: {
        short v = casterLevel -0x2c;
        if (v > 0) effectValue = v * 5 * 4;
        break;
    }
    case -0x7e: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v * 0xf;
        break;
    }
    case 0x6b:
        if (spellData->DurationType != 0 && buffSlotPtr != 0) {
            short d = CalculateSpellDuration(spellData, casterLevel, 0);
            short u = d - buffSlotPtr->Ticks;
            effectValue = baseEffectValue < 0 ? u : -u;
        }
        break;
    case 0x6c:
        if (spellData->DurationType != 0 && buffSlotPtr != 0) {
            short d = CalculateSpellDuration(spellData, casterLevel, 0);
            short u2 = (d - buffSlotPtr->Ticks) * 2;
            effectValue = baseEffectValue < 0 ? u2 : -u2;
        }
        break;
    case 0x7b: {
        t = abs((int)spellData->Base[effectIndex]);  // 0x005c7180
        short mx = spellData->Max[effectIndex];
        t = mx - t;
        if (t <= 1) r = 1;
        else r = RandNbr() % t + 1;
        effectValue = r;
        break;
    }
    case 0x7c: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v;
        break;
    }
    case 0x7d: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v * 2;
        break;
    }
    case 0x7e: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v * 3;
        break;
    }
    case 0x7f: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v * 4;
        break;
    }
    case -0x7f: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v * 5 * 2;
        break;
    }
    case -0x7d: {
        short v = casterLevel -0x32;
        if (v > 0) effectValue = v * 5 * 4;
        break;
    }
    default:
        effectValue = (unsigned short)(short)(signed char)spellData->Calc[effectIndex] * casterLevel;
        break;
    }
    if (spellData->Attrib[effectIndex] == 0xb && baseEffectValue < 100) {
        baseEffectValue -= effectValue;
        short m = spellData->Max[effectIndex];
        if (m != 0 && baseEffectValue < m) baseEffectValue = m;
    } else {
        baseEffectValue += effectValue;
    }
    if (spellData->Max[effectIndex] != 0) {
        int am = abs((int)spellData->Max[effectIndex]);  // 0x005c7180
        if (baseEffectValue > am) baseEffectValue = (short)am;
    }
    if (spellData->Base[effectIndex] < 0) {
        baseEffectValue = -baseEffectValue;
    } else {
        signed char c = (signed char)spellData->Calc[effectIndex];
        if (c < 0 && c > -124) baseEffectValue = -baseEffectValue;
    }
    return baseEffectValue;
}
