#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
// 0x004c7a3e EQ_Character_FindAffectSlot
// thiscall (ECX=this), RET 0x10 -> 4 stack args
// Signature: void* FindAffectSlot(short spellId, void* targetEntity, int* outBuffSlotIndex, int preserveExistingSlot)

extern "C" bool IsValidSpellIndex(int);    // 0x004d79ea; IsValidSpellIndex (cdecl)
extern "C" int ReturnZero(short, short);// 0x00413b14; cdecl (defined in CChatWindow/0x00413b14_CChatWindow_Draw.cpp, a fold of CChatWindow::Draw)


struct EQ_Character;

#include "EQ_Character.h"
// 0x004c7a3e

void* EQ_Character::FindAffectSlot(short spellId, void* targetEntity, int* outBuffSlotIndex, int preserveExistingSlot)   // targetEntity: a spawn (HitBySpell passes the caster), read through casts; kept void* (the body also reads the next argument through &targetEntity)
{
    EQ_Spell* sdL;
    EQ_Spell* esdL;
    EQPlayer* charInfoB;
    short currentSlotIndex;
    short slotB;
    short slotN;
    short slotA;
    int slotD;
    int value;
    _GAMEBUFFINFO* bsdL;
    char* bsdM;
    unsigned int aidxL;
    _GAMEBUFFINFO* buffSlot;
    int temp;
    char canStackMultipleTimes;
    char flag;
    int check;
    unsigned char attributeType;
    unsigned char newAttributeType;
    unsigned char ai;
    unsigned char aiCopy;
    short existingSpellValue;
    short newSpellValue;
    short buffSpellId;
    unsigned short uSrc;
    EQ_Character* pcE;
    EQ_Character* pcC;
    int* opC;
    int* outD;
    EQ_Character* pcC2;
    EQ_Spell* esdR;

    short bsdSpell;

    *outBuffSlotIndex = -1;
    if (targetEntity == 0)
        return 0;
    value = (int)spellId;
    if (!IsValidSpellIndex(value))   // 0x004d79ea
        return 0;
    if (value < 0 || value >= 4000)
        sdL = g_pSpellManager->DefaultSpell;
    else
        sdL = g_pSpellManager->Spells[value];
    if (sdL == 0)
        return 0;
    if (((EQPlayer*)targetEntity)->Type == 0 && IsStackBlocked(sdL) != 0)
        return 0;

    if (BardCastBard(sdL, ((EQPlayer*)targetEntity)->Class) != 0) {
        slotA = 0;
        if (slotA < (short)(unsigned short)((unsigned char)GetMaxBuffs())) {   // 0x004c4637
            do {
                bsdL = GetBuff(slotA);   // 0x004c465a
                if (bsdL->BuffType == 0) {
                    slotA++;
                    continue;
                }
                {
                    value = bsdL->SpellId;
                    if (IsValidSpellIndex(value)) {   // 0x004d79ea
                        if (value < 0 || value >= 4000)
                            esdL = g_pSpellManager->DefaultSpell;
                        else
                            esdL = g_pSpellManager->Spells[value];
                        if (esdL != 0
                            && esdL->ClassLevel[(0) + CLASS_BARD] == 0xff
                            && esdL->SpellType == 0
                            && (sdL->SpellType != 0 && sdL->SpellAffectIndex(3) != 0) // 0x004d79c8
                            && (esdL->SpellAffectIndex(3) != 0 || esdL->SpellAffectIndex(99) != 0)) // 0x004d79c8
                            goto FAIL_A;
                    }
                }
                slotA++;
            } while (slotA < (short)(unsigned short)((unsigned char)GetMaxBuffs()));   // 0x004c4637
        }
    }

    canStackMultipleTimes = sdL->IsStackableDot();   // 0x004c82dc
    flag = 0;
    slotB = 0;
    if (slotB < (short)(unsigned short)((unsigned char)GetMaxBuffs())) {   // 0x004c4637
        do {
            bsdL = GetBuff(slotB);   // 0x004c465a
            if (bsdL->BuffType == 0)
                goto CONT2;
            bsdSpell = bsdL->SpellId;
            if (bsdSpell != spellId)
                goto CONT2;
            charInfoB = SpawnInfo;
            if (charInfoB != 0
                && ((EQPlayer*)targetEntity)->Type == 0
                && (char)(charInfoB)->Type == 1) {
                if (bsdSpell == 0xac3)
                    canStackMultipleTimes = 0;
                if (canStackMultipleTimes != 0
                    && (short)((EQPlayer*)targetEntity)->SpawnId != (short)((unsigned short)GetBuffSourceID(slotB))) {
                    flag = 1;
                    goto CONT2;
                }
            }
            break;
CONT2:
            slotN = slotB + 1;
            attributeType = ((unsigned char)GetMaxBuffs());   // 0x004c4637
            if (slotN >= (short)(unsigned short)attributeType)
                goto AFTER_B;
            slotB = slotN;
        } while (1);
        if (((EQPlayer*)targetEntity)->Level < (unsigned char)bsdL->CasterLevel
            || sdL->SpellAffectIndex(0x43) != 0 // 0x004d79c8
            || sdL->SpellAffectIndex(0x65) != 0 // 0x004d79c8
            || sdL->SpellAffectIndex(0x71) != 0) { // 0x004d79c8
FAIL:
            *outBuffSlotIndex = -1;
RET0:
            return 0;
FAIL_A:
            *outBuffSlotIndex = -1;
            goto RET0;
        }
        opC = *(int**)((char*)&targetEntity + 4);
        if (slotB < 0) {
            if (slotB > 0) { *opC = slotB; value = slotB; currentSlotIndex = *(short*)opC; }
            else { *opC = slotB; value = slotB; currentSlotIndex = *(short*)opC; }
        } else {
            if (slotB > 0) { value = slotB; *opC = value; }
            else { value = slotB; *opC = value; } currentSlotIndex = *(short*)opC;
        }
        value = currentSlotIndex;
        if (value != 1) {
            buffSlot = GetBuff(currentSlotIndex);   // 0x004c465a
            return buffSlot;
        }
        goto DONE;
    }
AFTER_B:

    if (canStackMultipleTimes != 0 && flag) {
        pcC = this;
        int firstFreeC = -1;
        short slotC = 0;
        while (slotC < (short)(unsigned short)((unsigned char)(pcC)->GetMaxBuffs())) {   // 0x004c4637
            {
                bsdL = (pcC)->GetBuff(slotC);   // 0x004c465a
                if (bsdL->BuffType == 0) {
                    if (firstFreeC == -1)
                        firstFreeC = slotC;
                } else if (spellId == bsdL->SpellId && pcC->SpawnInfo != 0) {
                    uSrc = ((unsigned short)(pcC)->GetBuffSourceID(slotC));
                    if (uSrc > 0 && uSrc < 5000)
                        temp = (int)g_EntityArray[uSrc];
                    else
                        temp = 0;
                    if (temp == 0 || temp == (int)pcC->SpawnInfo) {
                        opC = outBuffSlotIndex; *opC = slotC;
                        currentSlotIndex = *(short*)opC;
                        buffSlot = (pcC)->GetBuff(currentSlotIndex);   // 0x004c465a
                        return buffSlot;
                    }
                }
                slotC++;
            }
        }
        if (firstFreeC != -1) {
            opC = outBuffSlotIndex; *opC = firstFreeC;
            currentSlotIndex = *(short*)opC;
            buffSlot = (pcC)->GetBuff(currentSlotIndex);   // 0x004c465a
            return buffSlot;
        }
    }

    pcE = this;
    slotD = 0;
    attributeType = ((unsigned char)(pcE)->GetMaxBuffs());   // 0x004c4637; R1-alt: guard GetMax first, outD def after it, while form kept
    outD = outBuffSlotIndex;
    while ((short)slotD < (short)(unsigned short)attributeType) {
        {
            bsdL = GetBuff(slotD);   // 0x004c465a
            if (bsdL->BuffType == 0) {
CLEARED:
                check = 0;
                if (slotD != 0) { if (*outD == -1) check = 1; } else { if (*outD == -1) check = 1; }
SETIDX:
                if (check)
                    *outD = (short)slotD;
                goto CONT3;
            }
            buffSpellId = (short)(bsdL->SpellId + (int)((char*)&buffSpellId - (char*)&buffSpellId));
            value = (int)buffSpellId;
            if (!IsValidSpellIndex(value)) {   // 0x004d79ea
WIPE:
                bsdL->BuffType = 0;
                bsdL->SpellId = -1;
                bsdL->CasterLevel = 0;
                bsdL->Ticks = 0;
                bsdL->Modifier = 0;
                bsdL->Counters = 0;
                goto CLEARED;
            }
            if (value < 0 || value >= 4000) {
                esdR = g_pSpellManager->DefaultSpell;
                esdL = esdR;
            } else {
                esdR = g_pSpellManager->Spells[value];
                esdL = esdR;
            }
            // the parameter's slot holds the spell from here on: using esdR instead changes the bytes (tried)
            outBuffSlotIndex = (int*)((char*)esdR + (int)((char*)&outBuffSlotIndex - (char*)&outBuffSlotIndex));
            if (slotD != 0) { if (esdR == 0) goto WIPE; } else { if (esdR == 0) goto WIPE; }
            if (((EQPlayer*)targetEntity)->Class == CLASS_BARD && esdR->ClassLevel[(0) + CLASS_BARD] == 0xff) {
                if ((sdL->SpellType != 0 && sdL->SpellAffectIndex(3) != 0 && esdR->SpellAffectIndex(3) != 0) // 0x004d79c8
                    || (sdL->SpellType != 0 && sdL->SpellAffectIndex(3) != 0 && esdR->SpellAffectIndex(99) != 0)) // 0x004d79c8
                    goto FAIL2;
                if (BardCastBard(sdL, ((EQPlayer*)targetEntity)->Class) == 0)
                    goto BODY;
            } else {
BODY:
                if (sdL->SpellType != 0
                    && esdR->SpellType != 0
                    && sdL->SpellAffectIndex(3) != 0 // 0x004d79c8
                    && esdR->SpellAffectIndex(3) != 0 // 0x004d79c8
                    && esdR->ClassLevel[(0) + CLASS_BARD] > 0
                    && esdR->ClassLevel[(0) + CLASS_BARD] < 0xff
                    && sdL->ClassLevel[(0) + CLASS_BARD] == 0xff)
                    goto FAIL2c;
                if (ReturnZero(buffSpellId, spellId) == 0) {   // 0x00413b14
                    ai = 0;
                    while (ai < 0xc) {
                        attributeType = (esdL = (EQ_Spell*)outBuffSlotIndex, esdL)->Attrib[ai];
                        if (attributeType == 0xfe)
                            break;
                        newAttributeType = sdL->Attrib[ai];
                        if (newAttributeType == 0xfe)
                            break;
                        if (newAttributeType == 0x2c)
                            goto FAIL2d;
                        if (newAttributeType == 0x2d)
                            goto FAIL2h;
                        if (((attributeType != 0xf && attributeType != 0 && attributeType != 100)
                             || (*(EQ_Spell**)((char*)&targetEntity + 4))->ClassLevel[(0) + CLASS_BARD] == 0xff
                             || sdL->ClassLevel[(0) + CLASS_BARD] != 0xff)
                            && (attributeType == newAttributeType && EQ_Spell::IsSPAIgnoredByStacking(newAttributeType) == 0)) {   // 0x004d7201
                            if (sdL->Attrib[ai] > 1) {
                                if (sdL->Attrib[ai] != 10
                                    || ((aiCopy = ai, sdL->Base[aiCopy]) != 0
                                        && (esdL = (EQ_Spell*)outBuffSlotIndex, esdL)->Base[aiCopy] != 0))
                                    goto STACKCHK;
                            } else if (sdL->Base[ai] >= 0) {
STACKCHK:
                                if (sdL->SpellType != 0
                                    && ((*(EQ_Spell**)((char*)&targetEntity + 4))->SpellType == 0
                                        || ((EQ_Spell*)((*(EQ_Spell**)((char*)&targetEntity + 4))))->SpellAffectIndex(0x3a) != 0)) // 0x004d79c8
                                    goto FAIL2e;
                                aidxL = ai + (int)((char*)&aidxL - (char*)&aidxL);
                                if ((*(EQ_Spell**)((char*)&targetEntity + 4))->Attrib[aidxL] == 0x65
                                    || (buffSpellId >= 0x307 && buffSpellId <= 0x311)
                                    || (buffSpellId >= 0x4b0 && buffSpellId <= 0x4e2)
                                    || (buffSpellId >= 0x76c && buffSpellId <= 0x784)
                                    || buffSpellId == 0x81f || buffSpellId == 0xabf
                                    || buffSpellId == 0x2f4 || buffSpellId == 0x2f5 || buffSpellId == 0x344)
                                    goto FAIL2S;
                                existingSpellValue = CalcAffectChange((esdL = (EQ_Spell*)outBuffSlotIndex, esdL), (unsigned char)bsdL->CasterLevel, ai, 0);
                                newSpellValue = CalcAffectChange(sdL, ((EQPlayer*)targetEntity)->Level, ai, 0);
                                if (spellId == 0x654 || spellId == 0x718 || spellId == 0x341 || *(short*)((char*)&aidxL + 8) == 0x716)
                                    newSpellValue = -1;
                                if (buffSpellId == 0x654 || buffSpellId == 0x718 || buffSpellId == 0x341 || buffSpellId == 0x716)
                                    existingSpellValue = -1;
                                if ((existingSpellValue < 0 && newSpellValue > 0)
                                    || (existingSpellValue > 0 && newSpellValue < 0)) {
                                    if (sdL->Attrib[ai] != 3)
                                        goto ELSE3;
                                    if (newSpellValue >= 0)
                                        goto FAIL2f;
A3:
                                    *outD = (short)slotD;
                                    if (preserveExistingSlot != 0)
                                        goto SLOTRET;
                                    if (spellId != bsdL->SpellId) {
                                        RemovePCAffectex(GetBuff(*(short*)outD), 0);   // 0x004c465a
                                    }
                                    if (preserveExistingSlot != 0)
                                        goto ELSE3;
                                    goto SLOTRET;
ELSE3:
                                    if (sdL->Attrib[ai] == 0 && existingSpellValue < 0 && newSpellValue > 0)
                                        goto FAIL2g;
                                    goto A3;
                                } else {
                                    check = 0;
                                    if (spellId == 0x344)
                                        check = 1;
                                    if (sdL->Attrib[aidxL] == 0xb) {
                                        if (newSpellValue >= 100 || newSpellValue > existingSpellValue) {
                                            if (existingSpellValue <= 100)
                                                goto AFTERCMP;
                                            if (newSpellValue >= 100)
                                                goto POS;
                                        }
TRUE1:
                                        check = 1;
                                    } else {
                                        if (existingSpellValue < 0 && newSpellValue <= existingSpellValue)
                                            goto TRUE1;
                                        if (existingSpellValue > 0) {
POS:
                                            if (newSpellValue >= existingSpellValue)
                                                goto TRUE1;
                                        }
                                    }
AFTERCMP:
                                    if (!check)
                                        goto FAIL2b;
                                    if (sdL->SpellType != 0
                                        || (esdL = (EQ_Spell*)outBuffSlotIndex, esdL)->SpellType != 0) {
                                        if (*outD == -1) {
                                            check = 1;
                                            goto SETIDX;
                                        }
                                        bsdL = GetBuff(*(short*)outD);   // 0x004c465a
                                        check = 0;
                                        if (bsdL->BuffType == 0)
                                            check = 1;
                                        goto SETIDX;
                                    }
                                    *outD = (short)slotD;
                                    if (preserveExistingSlot != 0)
                                        goto SLOTRET;
                                    if (preserveExistingSlot != 0)
                                        goto FAIL2g;
                                    // (no reuse)
                                }
                                if (spellId != bsdL->SpellId) {
                                    RemovePCAffectex(GetBuff(*(short*)outD), 0);   // 0x004c465a
                                }
                                goto SLOTRET;
                            }
                        }
                        ai++;
                    }
                }
            }
CONT3:
            slotD++;
            pcE = this;
            attributeType = ((unsigned char)(pcE)->GetMaxBuffs());   // 0x004c4637
        }
    }

    if (*outD != -1) {
        if (preserveExistingSlot == 0
            && (bsdL = (pcE)->GetBuff(*(short*)outD), bsdL->BuffType != 0)   // 0x004c465a
            && (buffSlot = (pcE)->GetBuff(*(short*)outD), spellId != buffSlot->SpellId)) {   // 0x004c465a
            pcE->RemovePCAffectex((pcE)->GetBuff(*(short*)outD), 0);   // 0x004c465a
        }
        currentSlotIndex = *(short*)outD;
        buffSlot = (pcE)->GetBuff(currentSlotIndex);   // 0x004c465a
        return buffSlot;
    }
    {
        if (sdL->SpellType != 0)
            goto RET0;
        if (pcE->SpawnInfo == 0)
            goto RET0;
        if ((char)pcE->SpawnInfo->IsGameMaster != 0)
            goto RET0;
        value = 0;
        for (; value < (int)(unsigned int)((unsigned char)GetMaxBuffs()); value++) {   // 0x004c4637
            buffSlot = GetBuff((short)value);   // 0x004c465a
            temp = buffSlot->SpellId;
            if (IsValidSpellIndex(temp)) {   // 0x004d79ea
                EQ_Spell* buffSpell;
                if (temp < 0 || temp >= 4000)
                    buffSpell = g_pSpellManager->DefaultSpell;
                else
                    buffSpell = g_pSpellManager->Spells[temp];
                if (buffSpell != 0 && (char)buffSpell->SpellType != 0) {
                    if (preserveExistingSlot == 0) {
                        RemovePCAffectex(GetBuff((short)value), 0);   // 0x004c465a
                    }
                    *outD = value;
                    goto SLOTRET;
                }
            }
        }
        goto RET0;
SLOTRET:
        currentSlotIndex = *(short*)outD;
    }

DONE:
    buffSlot = GetBuff(currentSlotIndex);   // 0x004c465a
    return buffSlot;

FAIL2:
    *outD = -1;
    goto RET0;
FAIL2b:
    *outD = -1;
    goto RET0;
FAIL2c:
    *outD = -1;
    goto RET0;
FAIL2d:
    *outD = -1;
    goto RET0;
FAIL2e:
    *outD = -1;
    goto RET0;
FAIL2f:
    *outD = -1;
    goto RET0;
FAIL2g:
    *outD = -1;
    goto RET0;
FAIL2h:
    *outD = -1;
    goto RET0;
FAIL2S:      // I1: private FAIL copy for the buffSpellId range chain (region_kill_placer s9.2), tail-merges into FAIL2
    *outD = -1;
    goto RET0;
}
