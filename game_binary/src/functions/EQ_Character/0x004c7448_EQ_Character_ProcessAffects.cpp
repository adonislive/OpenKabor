#include "EQ_Equipment.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // abs (the real C runtime header)
// 0x004c7448 EQ_Character_ProcessAffects
// member function, ECX=this (held in EDI), EBP frame. Two loops: buff scan (attribute switch) + 29-entry array.

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (object; take address)

extern "C" bool IsValidSpellIndex(int);                       // 0x004d79ea; IsValidSpellIndex (cdecl)
int __cdecl IsSpellCausingDeath(short spellId);   // definer's C++ declaration; 0x004c46d7
extern "C" EQPlayer* GetPlayerFromPartialName(char*);                     // 0x0050820e (cdecl)
extern "C" int  send_message(void*, int, void*, int, int); // 0x0054e51a; send_message OpCode (cdecl)



#include "StringTable.h"
#include "CEverQuest.h"

#include "EQ_PC.h"
#include "CDisplay.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
#include "EQPMInfo.h"
#include "Packets.h"   // moveItem, message 0x4147 out
// 0x004c7448

void EQ_Character::ProcessAffects()
{
    char eyeOfNameBuffer[64];       // -0x11c
    char characterNameBuffer[64];   // -0xdc
    char playerNameBuffer[64];      // -0x9c
    char mountNameBuffer[64];       // -0x5c
    moveItem deleteChargeParams;    // -0x1c message 0x4147: a charge used on this item

    int   i;
    int   attributeIndex;
    EQ_Spell* spellData;
    int   spellId;
    int   currentMana;
    int   effectValue[2];

    for (i = 0; i < (int)((unsigned char)GetMaxBuffs()); i++) {   // 0x004c4637
        _GAMEBUFFINFO* buffSlot = GetBuff(i);   // 0x004c465a
        if (buffSlot->BuffType < 2)
            continue;
        attributeIndex = 0;
        if (buffSlot->Ticks == 0) {
            RemovePCAffect((int)(buffSlot));
            continue;
        }
        if (!IsValidSpellIndex(buffSlot->SpellId)) {   // 0x004d79ea
            spellData = 0;
            goto have_spell;
        }
        if (buffSlot->SpellId > 3999) {
            spellId = 3999;
        } else {
            spellId = buffSlot->SpellId;
            if (spellId < 0 || spellId >= 4000)
                goto out_of_range;
        }
        spellData = g_pSpellManager->Spells[spellId];
        goto have_spell;
out_of_range:
        spellData = g_pSpellManager->DefaultSpell;
have_spell:
        short dur = buffSlot->Ticks;
        effectValue[1] = (int)spellData;
        if (dur != -1) {
            buffSlot->Ticks = dur - 1;
            if (spellData == 0)
                continue;
        } else {
            if (spellData == 0)
                continue;
        }
        {
        for (attributeIndex = 0; attributeIndex < 0xc; attributeIndex++) {
            unsigned char attrib = spellData->Attrib[attributeIndex];
            switch (attrib) {
            case 3:
LAB_7731:
                if (SpawnInfo->ActorInfo->MovementSpeedModifier <= 0.0f)
                    IsSpellCausingDeath(buffSlot->SpellId);
 // g_0x004c46d7
                break;
            case 0xf:
                if ((char)Class != CLASS_BARD) {
                    effectValue[0] = (this->*(int (EQ_Character::*)(struct EQ_Spell*, unsigned char, int, int))&EQ_Character::CalcAffectChange)(spellData, (unsigned char)buffSlot->CasterLevel, attributeIndex, (int)buffSlot)   // 0x004c657d (re-typed: the caller's EQ_Spell* / int arguments and int result kept)
                                     + (int)((char*)&effectValue[0] - (char*)&effectValue[0]);
                    if ((short)effectValue[0] < 0 && (char)spellData->SpellType == 1) {
                        currentMana = Cur_Mana();
                        if (currentMana < abs((short)effectValue[0])) {  // 0x005c7180
                            RemovePCAffect((int)(buffSlot));
                        }
                        spellData = (EQ_Spell*)effectValue[1];
                    }
                    if (buffSlot->BuffType == 4)
                        effectValue[0] = 0 - effectValue[0];
                    Mana += *(short*)effectValue;
                    Cur_Mana();
                }
                break;
            case 0x39:
                if (buffSlot->Ticks != -1 && buffSlot->Ticks < 2) {
                    if (IsValidSpellIndex((int)buffSlot->SpellId) != 0) {   // 0x004d79ea
                        int idx = buffSlot->SpellId;
                        EQ_Spell* spell;
                        if (idx >= 0 && idx < 4000)
                            spell = g_pSpellManager->Spells[idx];
                        else
                            spell = g_pSpellManager->DefaultSpell;
                        if ((signed char)spell->ClassLevel[8] != -1)
                            break;
                    }
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_FEEL_AS_IF_YOU_ARE_ABOUT_TO_FALL, 0), 0x121, 1); // 0x007f9490; 0x00550efe
                }
                break;
            case 0x3a:
                if (buffSlot->Ticks != -1 && buffSlot->Ticks < 2) {
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_FEEL_AS_IF_YOU_ARE_ABOUT_TO_LOOK, 0), 0x121, 1); // 0x007f9490; 0x00550efe
                }
                break;
            case 0x18:
                if (SpawnInfo != 0 &&
                    SpawnInfo->Type == 0) {
                    ((EQ_PC*)(this))->SetFatigue((short)(this->*(int (EQ_Character::*)(struct EQ_Spell*, unsigned char, int, int))&EQ_Character::CalcAffectChange)(spellData, (unsigned char)buffSlot->CasterLevel, attributeIndex, (int)buffSlot)   // 0x004c657d (re-typed: the caller's EQ_Spell* / int arguments and int result kept)
                                 + ((EQ_PC*)this)->Fatigue);
                }
                break;
            case 0x43: {
                strncpy_terminated(playerNameBuffer, Name, 0x18);   // 0x004ef43b
                sprintf(eyeOfNameBuffer, "Eye_of_%s", playerNameBuffer);  // 0x005c5f6c; 0x006070f0
                EQPlayer* targetEntity = GetPlayerFromPartialName(eyeOfNameBuffer);   // 0x0050820e
                if (targetEntity != 0) {
                    if (g_pControlledPlayer != 0) {
                        g_pControlledPlayer->MovementSpeed = 0.0f;
                        g_pControlledPlayer->MovementSpeedHeading = 0.0f;
                    }
                    g_pControlledPlayer = targetEntity;
                    g_pDisplay->SetViewActorByName(targetEntity->Name); // 0x004b3527
                }
                break;
            }
            case 0x4d:
                eqspa_locate_corpse();
                break;
            case 0x63:
                goto LAB_7731;
            case 0x71:
                if (SpawnInfo != 0) {
                    EQPMInfo* x = SpawnInfo->ActorInfo;
                    if (x != 0 && (int)(x)->Mount == 0) {
                        strncpy_terminated(characterNameBuffer, Name, 0x18);   // 0x004ef43b
                        sprintf(mountNameBuffer, "%s`s_Mount", characterNameBuffer);  // 0x005c5f6c; 0x006070fc
                        EQPlayer* r = GetPlayerFromPartialName(mountNameBuffer);   // 0x0050820e
                        if (r != 0)
                            SpawnInfo->MountEQPlayer(r); // 0x0051fd83
                    }
                }
                break;
            }
        }
        }
    }

    int entityPtr = 1;
    EQ_Item** p = &Inventory[1];
    do {
        EQ_Equipment* item = (EQ_Equipment*)*p;
        if (item != 0 && item->Type == 0 && item->EffectBuffType == 2) {
            unsigned short duration = (unsigned short)item->EffectDuration;
            if (duration != 0xfffe && duration != 0xffff) {
                if (duration == 0) {
                    if (item->StackCount == 1) {
                        item->EffectBuffType = 0;
                        item->SpellId = -1;
                        item->CastingLevel = 0;
                        item->EffectDuration = 0;
                        item->EffectType = 0;
                        item->StackCount = 0;
                    } else {
                        item->StackCount = (char)item->StackCount - 1;
                        int idx = item->SpellId;
                        EQ_Spell* spell;
                        if (idx < 0 || idx >= 4000)
                            spell = g_pSpellManager->DefaultSpell;
                        else
                            spell = g_pSpellManager->Spells[idx];
                        item->EffectDuration = CalculateSpellDuration(spell, item->CastingLevel, 1);
                        deleteChargeParams.to = -1;
                        deleteChargeParams.qty = -1;
                        deleteChargeParams.from = entityPtr;
                        send_message(&g_world, OP_DeleteCharge, &deleteChargeParams, sizeof(deleteChargeParams), 1);   // 0x0054e51a
                    }
                } else {
                    item->EffectDuration = duration - 1;
                }
            }
        }
        p++;
        entityPtr++;
    } while (entityPtr <= 0x1d);
}
