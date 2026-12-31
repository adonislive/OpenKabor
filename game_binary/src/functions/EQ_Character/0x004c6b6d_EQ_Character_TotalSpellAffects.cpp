#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include <stdlib.h>  // abs (the real C runtime header)
extern int g_0x006ec740; // pk_server flag
// 0x004c6b6d EQ_Character_TotalSpellAffects rebuild v1
// g_0x005e6204: read as 0.1f (data placement: the literal sits at 0x005e6204)

extern "C" bool IsValidSpellIndex(int spellId);   // 0x004d79ea; IsValidSpellIndex (cdecl)

#include "EQ_Character.h"
// 0x004c6b6d

short EQ_Character::TotalSpellAffects(char effectType, char includeItems, short* effectValues)
{
    unsigned int totalEffect;
    unsigned int minPositiveAttackSpeed;
    unsigned int maxAttackSpeedBuff;
    int maxAttackSpeedBonus;
    int attackSpeedModifier;
    unsigned int minNegativeMovementRate;
    unsigned int minNegativeItemMovementRate;
    unsigned int maxPositiveMovementRate;
    unsigned int maxPositiveItemMovementRate;
    unsigned int totalHPRegen;
    unsigned int minAbsoluteValue;
    unsigned int maxItemAttackSpeedBuff;
    unsigned int minPositiveItemAttackSpeed;
    int itemSlotCounter;
    int effVal;
    unsigned char slot;
    EQ_Spell* spellPtr;
    EQ_Character* self = this;

    totalEffect = 0;
    minPositiveAttackSpeed = 999;
    maxAttackSpeedBuff = 0;
    maxAttackSpeedBonus = 0;
    attackSpeedModifier = 0;
    minNegativeMovementRate = 0;
    minNegativeItemMovementRate = 0;
    maxPositiveMovementRate = 0;
    maxPositiveItemMovementRate = 0;
    totalHPRegen = 0;
    minAbsoluteValue = 100;
    maxItemAttackSpeedBuff = 0;
    minPositiveItemAttackSpeed = 999;
    itemSlotCounter = 0;
    if ((short)itemSlotCounter < (short)(unsigned short)((unsigned char)GetMaxBuffs())) {   // 0x004c4637
      do {
        {
            _GAMEBUFFINFO* buffPtr = GetBuff(itemSlotCounter);   // 0x004c465a
            if (buffPtr->BuffType != 0) {
                int spellId = buffPtr->SpellId;
                if (IsValidSpellIndex(spellId)) {   // 0x004d79ea

                    if (spellId < 0 || spellId >= 4000)
                        spellPtr = g_pSpellManager->DefaultSpell;
                    else
                        spellPtr = g_pSpellManager->Spells[spellId];
                    if (spellPtr != 0) {
                        slot = 0;
                        effVal = 0;
                        for (; slot < 0x0c; slot++) {
                            char e0 = spellPtr->Attrib[slot];
                            if (e0 != -2) {
                                if (effectType == 0x0b) {
                                    if (e0 == 0x62) {
                                        effVal = (self->*(int (EQ_Character::*)(EQ_Spell*, unsigned char, unsigned char, int))&EQ_Character::CalcAffectChange)(spellPtr, buffPtr->CasterLevel, slot, (int)buffPtr);   // 0x004c657d (re-typed: the caller's int / void* types kept)
                                        if (maxAttackSpeedBonus < (short)effVal)
                                            maxAttackSpeedBonus = (short)effVal;
                                    }
                                    if ((char)spellPtr->Attrib[slot] == 0x77) {
                                        effVal = (self->*(int (EQ_Character::*)(EQ_Spell*, unsigned char, unsigned char, int))&EQ_Character::CalcAffectChange)(spellPtr, buffPtr->CasterLevel, slot, (int)buffPtr);   // 0x004c657d (re-typed: the caller's int / void* types kept)
                                        if (attackSpeedModifier < (short)effVal)
                                            attackSpeedModifier = (short)effVal;
                                    }
                                }
                                if ((char)spellPtr->Attrib[slot] == effectType) {
                                    effVal = (self->*(int (EQ_Character::*)(EQ_Spell*, unsigned char, unsigned char, int))&EQ_Character::CalcAffectChange)(spellPtr, buffPtr->CasterLevel, slot, (int)buffPtr);   // 0x004c657d (re-typed: the caller's int / void* types kept)
                                    short shortEffectValue = (short)effVal;
                                    if (effectType == 0x78) {
                                        if ((int)minAbsoluteValue <= abs(shortEffectValue))  // 0x005c7180
                                            goto LAB_cc0;
                                        minAbsoluteValue = abs(shortEffectValue);  // 0x005c7180
                                    }
                                    if (effectType == 0x0b) {
                                        int effectAmount = shortEffectValue;
                                        if (shortEffectValue >= 100) {
                                            if (effectAmount > (int)maxAttackSpeedBuff)
                                                maxAttackSpeedBuff = effectAmount;
                                        }
                                        else if (effectAmount < (int)minPositiveAttackSpeed && shortEffectValue > 0)
                                            minPositiveAttackSpeed = effectAmount;
                                    }
LAB_cc0:
                                    if ((unsigned char)buffPtr->Modifier > 10) {
                                        effVal = (int)((short)effVal * ((unsigned char)buffPtr->Modifier * (0.1f)));
                                    }
                                    short value = (short)effVal;
                                    if (effectType == 0x03) {
                                        if (value < 0) {
                                            if ((int)value < (int)minNegativeMovementRate)
                                                minNegativeMovementRate = (int)value;
                                        }
                                        else if (value > 0 && (int)value > (int)maxPositiveMovementRate)
                                            maxPositiveMovementRate = (int)value;
                                    }
                                    if (g_0x006ec740 != 0 && SpawnInfo != 0 &&
                                        SpawnInfo->Type == 0 && value < 0) {
                                        char attrib = (char)spellPtr->Attrib[slot];
                                        if (attrib == 0x32 || attrib == 0x31 || attrib == 0x30 || attrib == 0x2e || attrib == 0x2f)
                                            effVal = effVal + (int)value / 2;
                                    }
                                    if (buffPtr->BuffType == 0x04 && effectType != 0x0b)
                                        totalEffect -= effVal;
                                    else
                                        totalEffect += effVal;
                                }
                                if (SpawnInfo != 0) continue;
                            }
                        }
                        if (effectValues != 0)
                            effectValues[(short)itemSlotCounter] = (short)effVal;
                    }
                }
            }
        }
        itemSlotCounter++;
      } while ((short)itemSlotCounter < (short)(unsigned short)((unsigned char)GetMaxBuffs()));   // 0x004c4637
    }

    EQPlayer* combat = SpawnInfo;
    if (combat != 0 && (((char)(combat)->Type == 0 || (short)(combat)->PetOwnerSpawnId != 0) && includeItems)) {
        int invSlot = 1;
        itemSlotCounter = 0x15;
        do {
            EQ_Equipment* item = (EQ_Equipment*)Inventory[invSlot];
            if (item != 0 && item->Type == 0) {
                short spellIdRaw = item->SpellIdEx;
              if (item->EffectBuffType >= 2 && (char)item->EffectTypeEx == 2) {
                int spellId2 = spellIdRaw;
                if (IsValidSpellIndex(spellIdRaw)) {   // 0x004d79ea

                    EQ_Spell* spellPtr2;
                    if (spellId2 < 0 || spellId2 >= 4000) {
                        spellPtr2 = g_pSpellManager->DefaultSpell;
                        if (spellPtr2 == 0 || spellPtr2->DurationType == 0) goto LAB_noinner;
                        slot = 0;
                    } else {
                        spellPtr2 = g_pSpellManager->Spells[spellId2];
                        if (spellPtr2 == 0 || spellPtr2->DurationType == 0) goto LAB_noinner;
                        slot = 0;
                    }
                    {
                        do {
                            if ((char)spellPtr2->Attrib[slot] != -2 && (char)spellPtr2->Attrib[slot] == effectType) {
                                int itemEffVal = (short)(this->*(int (EQ_Character::*)(EQ_Spell*, unsigned char, unsigned char, int))&EQ_Character::CalcAffectChange)(spellPtr2, item->CastingLevelEx, slot, (int)&item->EffectBuffType);   // the 10-byte buff record (EQ_Equipment.h)   // 0x004c657d (re-typed: the caller's int / void* types kept)
                                if (effectType != 0x0f)
                                    totalEffect += itemEffVal;
                                else
                                    totalHPRegen += itemEffVal;
                                if (effectType == 0x03) {
                                    if (itemEffVal < 0) {
                                        if (itemEffVal < (int)minNegativeItemMovementRate)
                                            minNegativeItemMovementRate = itemEffVal;
                                        goto LAB_ef1;
                                    }
                                    if (itemEffVal <= 0)
                                        goto LAB_ef1;
                                    if (itemEffVal <= (int)maxPositiveItemMovementRate)
                                        goto LAB_ef1;
                                    maxPositiveItemMovementRate = itemEffVal;
                                }
                                if (effectType == 0x0b) {
                                    if (itemEffVal >= 100) {
                                        if (Level < 0x1a && itemEffVal > 0x6e)
                                            itemEffVal = 0x6e;
                                        if (itemEffVal > (int)maxItemAttackSpeedBuff)
                                            maxItemAttackSpeedBuff = itemEffVal;
                                    }
                                    else if (itemEffVal < (int)minPositiveItemAttackSpeed && itemEffVal > 0)
                                        minPositiveItemAttackSpeed = itemEffVal;
                                }
LAB_ef1: ;
                            }
                            slot++;
                        } while (slot < 0x0c);
                    }
LAB_noinner: ;
                }
              }
            }
            invSlot++;
            itemSlotCounter--;
        } while (itemSlotCounter != 0);
    }

    if (effectType == 0x0f) {
        totalEffect += totalHPRegen;
        goto LAB_done;
    }
    if (effectType == 0x78) {
        if ((int)minAbsoluteValue > 0 && (int)minAbsoluteValue < 100)
            return minAbsoluteValue;
        return 0;
    }
    if (effectType == 0x03) {
        if (minNegativeMovementRate != 0 || minNegativeItemMovementRate != 0) {
            if ((int)minNegativeMovementRate < (int)minNegativeItemMovementRate)
                return minNegativeMovementRate;
            return (short)minNegativeItemMovementRate;
        }
        if ((int)maxPositiveMovementRate > 0 || (int)maxPositiveItemMovementRate > 0) {
            if ((int)maxPositiveItemMovementRate <= (int)maxPositiveMovementRate)
                return maxPositiveMovementRate;
            return (short)maxPositiveItemMovementRate;
        }
        return 0;
    }
    if (effectType == 0x0b) {
    if ((int)minPositiveItemAttackSpeed < (int)minPositiveAttackSpeed && minPositiveItemAttackSpeed != 0x3e7)
        minPositiveAttackSpeed = minPositiveItemAttackSpeed;
    if ((int)minPositiveAttackSpeed <= 100)
        return minPositiveAttackSpeed;
    unsigned char level;
    unsigned int result;
    int sumBuff = maxItemAttackSpeedBuff + maxAttackSpeedBuff;
    level = Level;
    result = level + 0x7d;
    if (attackSpeedModifier > 0) {
        if (attackSpeedModifier > 100) attackSpeedModifier -= 100;
        if (level > 0x32) {
            if (attackSpeedModifier > 0x19) attackSpeedModifier = 0x19;
        }
        else if (attackSpeedModifier > 10) attackSpeedModifier = 10;
        result += attackSpeedModifier;
    }
    if ((int)maxAttackSpeedBuff >= 100 && (int)maxItemAttackSpeedBuff >= 100) sumBuff -= 100;
    if (maxAttackSpeedBonus > 100 && level > 0x31) {
        if (maxAttackSpeedBonus > 0x6e) maxAttackSpeedBonus = 0x6e;
        sumBuff = sumBuff - 100 + maxAttackSpeedBonus;
    }
    if (level > 0x32) result = attackSpeedModifier + 0xb9;
    if (level > 0x3b) result = attackSpeedModifier + 200;
    EQPlayer* combat2 = SpawnInfo;
    if (combat2 != 0 && (char)(combat2)->Type == 1) {
        if (combat2->Unknown120 == 0) {
            result = attackSpeedModifier + 0xfa;
        }
        else {
            unsigned short ownerId = combat2->PetOwnerSpawnId;
            result = level + 0x6e + attackSpeedModifier;
            if (ownerId != 0) {
                EQPlayer* idEntry;
                if (ownerId > 0 && ownerId < 5000) idEntry = g_EntityArray[ownerId];
                else idEntry = 0;
                if (idEntry != 0) {
                    int adVal = idEntry->Level;
                    int d1 = adVal - 0x27;
                    if (d1 > 0) result += d1;
                    int d2 = adVal - 0x3c;
                    if (d2 > 0) result += d2;
                }
            }
        }
    }
    if (sumBuff != 0) {
        sumBuff = sumBuff + attackSpeedModifier;
    }
    else if (attackSpeedModifier != 0) {
        sumBuff = attackSpeedModifier + 100;
    }
    if (sumBuff > (int)result) sumBuff = result;
    return sumBuff;
    }
LAB_done:
    return totalEffect;
}
