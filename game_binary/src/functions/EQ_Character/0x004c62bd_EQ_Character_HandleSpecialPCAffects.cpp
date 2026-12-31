#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x004c62bd EQ_Character_HandleSpecialPCAffects

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)



extern "C" bool IsValidSpellIndex(int); // 0x004d79ea; IsValidSpellIndex (cdecl -> AL)

#include "EQ_Character.h"
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004c62bd

void EQ_Character::HandleSpecialPCAffects(int applyEffects)
{
    int buffIndex;
    int canShapeshift = 0;
    EQPlayer* spawn = SpawnInfo;
    if (spawn != 0 && (char)(spawn)->Type == 0 &&
        (int)(spawn)->ActorInfo != 0 && passed_solo == 0) {
        if ((char)Class == CLASS_ENCHANTER && GetAbility(0x37) != 0)
            canShapeshift = 1;
        for (buffIndex = 0; buffIndex < (int)(unsigned char)((unsigned char)GetMaxBuffs()); buffIndex++) {   // 0x004c4637
                _GAMEBUFFINFO* currentBuff = GetBuff(buffIndex);   // 0x004c465a
                if (currentBuff->BuffType != 0) {
                    int spellId = currentBuff->SpellId;
                    if (IsValidSpellIndex(spellId)) {   // 0x004d79ea
                        EQ_Spell* spellData;
                        if (spellId < 0 || spellId >= 4000)
                            spellData = g_pSpellManager->DefaultSpell;
                        else
                            spellData = g_pSpellManager->Spells[spellId];
                        if (spellData != 0) {
                            if (applyEffects != 0) {
                                if (applyEffects == 2) {
                                    if (spellData->SpellAffectIndex(0x43) != 0) goto LAB_6408; // 0x004d79c8
                                    if (spellData->SpellAffectIndex(0x1f) != 0) goto LAB_6408; // 0x004d79c8
                                    if (spellData->SpellAffectIndex(0x3a) != 0) goto LAB_6408; // 0x004d79c8
                                    goto LAB_63ee;
                                } else {
                                    if (spellData->SpellAffectIndex(0x43) != 0) goto LAB_6408; // 0x004d79c8
                                    if (spellData->SpellAffectIndex(0x1f) != 0) goto LAB_6408; // 0x004d79c8
                                    if (spellData->SpellAffectIndex(0x3a) != 0) goto LAB_6408; // 0x004d79c8
                                    if (spellData->SpellAffectIndex(0x16) != 0) goto LAB_6408; // 0x004d79c8
                                    if (spellData->SpellAffectIndex(0x17) != 0) goto LAB_6408; // 0x004d79c8
                                }
                            LAB_63ee:
                                if (spellData->SpellAffectIndex(0x49) != 0) goto LAB_6408; // 0x004d79c8
                                if (spellData->SpellAffectIndex(0x40) != 0) goto LAB_6408; // 0x004d79c8
                                goto LAB_6454;
                            LAB_6408:
                                if (canShapeshift && spellData->IsPermIllusionSpell() != 0) { // 0x004d7a00
                                    char sai = spellData->SpellAffectIndex(0x3a); // 0x004d79c8
                                    short v = CalcAffectChange(spellData, Level, sai - 1, 0);
                                    eqspa_change_form(spellData, spellId, v, currentBuff);
                                } else {
                                    RemovePCAffect((int)(currentBuff));
                                }
                                continue;
                            }
                        LAB_6454:
                            {
                                char sai;
                                sai = spellData->SpellAffectIndex(3); // 0x004d79c8
                                if (sai != 0) {
                                    short v = CalcAffectChange(spellData, currentBuff->CasterLevel, sai - 1, 0);
                                    eqspa_movement_rate(v);
                                }
                                sai = spellData->SpellAffectIndex(0x63); // 0x004d79c8
                                if (sai != 0) {
                                    short v = CalcAffectChange(spellData, currentBuff->CasterLevel, sai - 1, 0);
                                    eqspa_movement_rate(v);
                                }
                                if (spellData->SpellAffectIndex(0x22) != 0 || // 0x004d79c8
                                    spellData->SpellAffectIndex(0x14) != 0) { // 0x004d79c8
                                    SpawnInfo->ActorInfo->IsBlind = 1;
                                }
                                if (spellData->SpellAffectIndex(0x39) != 0) // 0x004d79c8
                                    eqspa_levitation();   // 0x004cac0d
                                sai = spellData->SpellAffectIndex(0x57); // 0x004d79c8
                                if (sai != 0) {
                                    short v = CalcAffectChange(spellData, currentBuff->CasterLevel, sai - 1, 0);
                                    g_pDisplay->SetViewAngle(v); // 0x004acaa6
                                }
                                if (spellData->SpellAffectIndex(0x41) != 0) // 0x004d79c8
                                    Innates[6] = 0;
                                if (spellData->SpellAffectIndex(0x42) != 0) // 0x004d79c8
                                    Innates[13] = 0;
                            }
                        }
                    }
                }
        }
        short total = TotalSpellAffects(0x63, 1, 0);
        if (total >= 0)
            total = TotalSpellAffects(3, 1, 0);
        eqspa_movement_rate(total);
    }
}
