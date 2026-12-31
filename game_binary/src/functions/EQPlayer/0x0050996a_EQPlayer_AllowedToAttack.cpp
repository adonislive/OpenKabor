#include "SoundManager.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include <stdlib.h>  // abs (the real C runtime header)
extern int g_0x006ec740; // pk_server_ptr
// 0x0050996a EQPlayer_AllowedToAttack

extern "C" bool IsValidSpellIndex(int);   // 0x004d79ea; IsValidSpellIndex

#include "EQPlayer.h"




union ReturnTrueOr1_u { int (SoundManager::*m)(); int (__cdecl* f)(EQPlayer*, EQPlayer*, EQ_Spell*); };   // 0x0054f548: the member, called as before (cdecl, no ECX set)

#pragma optimize("y", off)

#include "EQWorldData.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_DuelTarget
bool EQPlayer::AllowedToAttack(EQPlayer* target, int spellId)   // 0x0050996a
{
    EQPlayer* self = this;
    int selfLevel;
    int targetLevel;
    EQ_Spell* spellInfo;
    EQ_Spell* spell;
    int levelDifference;
    int pk;
    EQ_Spell* s1b;
    EQ_PC* pc;
    bool r;

    if (target == 0) goto L_ret0;
    if (self->ActorInfo == 0) goto L_ret0;
    if (target->ActorInfo == 0) goto L_ret0;

    selfLevel = self->Level;
    targetLevel = target->Level;

    if (self->Type == 0) {
        EQ_PC* ci = (EQ_PC*)self->CharInfo;
        if (ci != 0 && ci->Unknown0D14 != 0) {
            int a = self->ActorInfo->BecomeNpcLevel;
            if (a > 0 && a < targetLevel) return 0;
            goto t1;
        }
    }

    if (target->Type == 0) {
        EQ_PC* ci = (EQ_PC*)target->CharInfo;
        if (ci != 0 && ci->Unknown0D14 != 0) {
            EQPMInfo* q = ci->SpawnInfo->ActorInfo;   // EQ_Character +0xD74: its EQPlayer
            if (q == 0) goto t2;
            int a = q->BecomeNpcLevel;
            if (a > 0 && a < selfLevel) return 0;
            goto t3;
        }
    }

    levelDifference = abs(selfLevel - targetLevel);  // 0x005c7180
    {
        if (target->Race == RACE_SHIP || self->Race == RACE_SHIP ||
            target->Race == (short)RACE_BOAT || self->Race == (short)RACE_BOAT ||
            target->Race == RACE_LAUNCH || self->Race == RACE_LAUNCH ||
            self->Race == RACE_GHOST_SHIP)
            goto L_ret0;

            if (self->Type != 1) {
            if (self->ActorInfo->BodyEnvironment != target->ActorInfo->BodyEnvironment &&
                spellId != 0x6eb && spellId != -1)
                goto L_ret0;
        }
    }

    // L_abd
    if (self->ActorInfo->InPvpRegion != 0 && target->ActorInfo->InPvpRegion != 0) {
        if (!IsValidSpellIndex(spellId)) goto L_true2;   // 0x004d79ea
        EQ_Spell* spellData;
        if (spellId < 0 || spellId >= 0xfa0)
            spellData = g_pSpellManager->DefaultSpell;
        else
            spellData = g_pSpellManager->Spells[spellId];
        if (spellData != 0 && spellData->SpellAffectIndex(0x19) == 0) goto L_true2; // 0x004d79c8
    }

    // L_b1e
    if (target == self) {
        if (IsValidSpellIndex(spellId)) goto L_true;   // 0x004d79ea
    }

    // L_b31 : resolve pet owner for target
    if (target->Type == 1) {
        unsigned short id = target->PetOwnerSpawnId;
        if (id > 0) {
            EQPlayer* pet = (id < 0x1388) ? g_EntityArray[id] : (EQPlayer*)0;
            if (pet != 0 && pet->Type == 0) {
                target = pet;
                targetLevel = pet->Level;
            }
        }
    }

    // L_b73 : resolve pet owner for self
    if (self->Type == 1) {
        unsigned short id = self->PetOwnerSpawnId;
        if (id > 0) {
            EQPlayer* pet = (id < 0x1388) ? g_EntityArray[id] : (EQPlayer*)0;
            if (pet != 0 && pet->Type == 0) {
                self = pet;
                selfLevel = pet->Level;
            }
        }
    }

    // L_bb5
    if (target->Type == 1) goto L_true;
    if (self->Type == 1) goto L_true;

    spellInfo = 0;
    spell = 0;
    if (IsValidSpellIndex(spellId)) {   // 0x004d79ea
        if (spellId < 0 || spellId >= 0xfa0)
            spellInfo = g_pSpellManager->DefaultSpell;
        else
            spellInfo = g_pSpellManager->Spells[spellId];
        spell = spellInfo;
        if (spellInfo == 0) goto L_ret0;
    }

    // L_c10
    if (g_InDuel != 0) {
        if (spellInfo != 0 && spellInfo->SpellType != 0) {
            if (target->IsPlayerKill != self->IsPlayerKill) goto L_ret0;
        }
        // L_c38
        short heading = g_DuelTarget;
        if (heading == (short)target->SpawnId) goto L_true;   // signed compare (the definer's short)
        if (heading == (short)self->SpawnId) goto L_true;
    }

    // L_c54
    if (spellId == -1 && target->Type == 0 && self->Type == 0 &&
        self->GuildId != -1 && target->GuildId != -1)
        goto L_true;

    if (spellInfo != 0) {
        if (spellInfo->SpellType == 0) {
            pk = g_0x006ec740;
            if (pk == 2) {
                ReturnTrueOr1_u rt1;   // 0x0054f548
                rt1.m = &SoundManager::ReturnTrueOr1;
                if (rt1.f(target, self, spellInfo) != 0) {
                    if (levelDifference <= 8 && selfLevel >= 6 && targetLevel >= 6) {
L_true2:
                        r = 1;
                        goto L_ret;
                    }
                    goto L_ret0;
                }
            } else if (pk == 4) {
                if (target->NotOnSameDeity(self, spellInfo) != 0) { // 0x005097d2
                    if ((selfLevel >= 6 && targetLevel >= 6) ||
                        g_pEQWorldData->IsNewbieZone(target->ZoneId) == 0) // 0x00523f15
                        goto L_true;
                    goto L_ret0;
                }
            }
            if (target->IsPlayerKill == 0) goto L_ret0;
            if (self->IsPlayerKill == 0) goto L_ret0;
            if (levelDifference <= 4 && selfLevel >= 6 && targetLevel >= 6) {
L_true3:
                r = 1;
                goto L_ret;
            }
            goto L_ret0;
        }
L_ce3:
            {
                pc = (EQ_PC*)target->CharInfo;
                if (self->IsGameMaster != 0) goto L_true;
                unsigned char bt = spellInfo->SpellType;
                if (bt > 1) {
                    if (target->Type == 1) goto L_ret0;
                    if (self->Type != 0) goto L_ret0;
                    EQ_Spell* s51 = spell;
                    if (s51->SpellAffectIndex(0x51) != 0) goto L_d51; // 0x004d79c8
                    goto L_d3e;
                } else if (bt == 1) {
                    unsigned char attr = spell->Attrib[0];
                    if (attr == 0xc || attr == 0x1c || attr == 0x1d) goto L_d3e;
                    if (spellId != 0x1a8) goto L_d51;
                    goto L_d3e;
                } else {
                    goto L_d51;
                }
            L_d3e:
                if (pc != 0 && pc->IsAGroupMember(self->Name) != 0) { // 0x004ce9d6
L_d51:
                    if (target->IsPlayerKill == self->IsPlayerKill &&
                        g_InDuel == 0) {
                        if (g_0x006ec740 != 4 ||
                            spell->SpellAffectIndex(0x1b) != 0 || // 0x004d79c8
                            target->NotOnSameDeity(self, spell) == 0) // 0x005097d2
                            goto L_true;
                    }
                }
            }
    } else
        goto L_da3;
    r = 0;
L_ret:
    return r;
L_ret0:
    r = 0;
    goto L_ret;
L_true:
    r = 1;
    goto L_ret;
t1:
    r = 1;
    goto L_ret;
t2:
    r = 1;
    goto L_ret;
t3:
    r = 1;
    goto L_ret;
L_da3:
    {
        pk = g_0x006ec740;
        if (pk == 2) {
            ReturnTrueOr1_u rt2;   // 0x0054f548
            rt2.m = &SoundManager::ReturnTrueOr1;
            if (rt2.f(target, self, (EQ_Spell*)0) != 0) {
                if (levelDifference <= 8 && selfLevel >= 6 && targetLevel >= 6) {
L_true5:
                    r = 1;
                    goto L_ret;
                }
                goto L_ret0;
            }
        } else if (pk == 4) {
            if (target->NotOnSameDeity(self, (EQ_Spell*)0) != 0) { // 0x005097d2
                if ((selfLevel >= 6 && targetLevel >= 6) ||
                    g_pEQWorldData->IsNewbieZone(target->ZoneId) == 0) // 0x00523f15
                    goto L_true;
                goto L_ret0;
            }
        }
        if (target->IsPlayerKill == 0) goto L_ret0;
        if (self->IsPlayerKill == 0) goto L_ret0;
        if (levelDifference <= 4 && selfLevel >= 6 && targetLevel >= 6)
            goto L_true3;
        goto L_ret0;
    }
}
