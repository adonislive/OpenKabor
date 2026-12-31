#include "EQ_Spell.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "SpellManager.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007985ec[];   // container of the data around 0x007985ec
#include <stdlib.h>  // _itoa, abs (the real C runtime header)
extern const float g_0x005e86d4;   // 0x005e86d4 .rdata 0.68f (const: the binary holds it in .rdata; defined in EQ_Character_data.cpp)
extern const float g_0x005e86d8;   // 0x005e86d8 .rdata 0.63f (const; defined in EQ_Character_data.cpp)
extern const float g_0x005e86dc;   // 0x005e86dc .rdata 0.78f (const; defined in EQ_Character_data.cpp)
extern const float g_0x005e86e0;   // 0x005e86e0 .rdata 0.88f (const; defined in EQ_Character_data.cpp)
#include "AltAdvManager.h"
// 0x004c0150 EQ_Character_ApplyDamage  -- monster, fresh derivation from assembly
// member function (ECX=this=EBX), RET 0x14 (5 stack params), returns unsigned short

#include "EQPlayer.h"
typedef unsigned short ushort;
typedef unsigned char  uchar;

extern "C" {
    // the 8 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern char  g_0x00806154;   // numbuffer (CEverQuest_data.cpp)
    extern int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)
#include "CEverQuest.h"
    extern char g_0x00798560;   // passed_solo (EQMisc.h)

    bool  IsValidSpellIndex(int);                                                // 0x004d79ea; IsValidSpellIndex
    void  send_message(int,int,void*,int,int);                             // 0x0054e51a; send_message
    int   IsMeleeDmg(Action_Struct*);                                         // 0x004f30e8 (its old label: isDamageTypeFromMelee)


}
int __cdecl EQ_Character_generateRandomNumberInRange(int maxVal);   // definer's C++ declaration; 0x004b9eeb
#include "EQMisc.h"




struct EQ_Character;

#include "EQ_Character.h"
extern "C" int __stdcall EQ_Character_ResistsStun(int p0);   // the definer's declaration (_EQ_Character_ResistsStun@4, 0x005586f7, a C name)
int __stdcall save_bash(int);   // the definer's declaration (?save_bash@@YGHH@Z, 0x004ba47d)

union CiBuf { EQPlayer* ci; char buf[256]; };

#include "Packets.h"   // _EQSuccessfulHit, message 0x4058 out
#include "CDisplay.h"
#include "EQPMInfo.h"
// 0x004c0150
// It keeps unsigned short: int, as MMOBUGS's list declares it (its parameters there differ from Mac's and PPC's), makes it 1 byte
// shorter (tried, 0 of 4).
ushort EQ_Character::ApplyDamage(int damageAmount, Action_Struct* damagePacket, uchar sendDamagePacket, int spellId, bool checkDamageShields)
{
    EQPlayer* attackerEntity;
    int minHpThreshold;
    int remainingHp;
    _EQSuccessfulHit outPacket;   // message 0x4058 out, then to ReportSuccessfulHit
    CiBuf cb;

    int tempValue;
    float dmgF;
    float scale;
    float prod;
    _GAMEBUFFINFO* aff;

    minHpThreshold = 0;
    remainingHp = 0;
    EQPlayer* spawn = SpawnInfo;
    if (spawn == 0 || spawn->StandingState == 0x66 || spawn->IsLinkDead != 0 ||
        StunnedState == 4) return 0;
    {
        short race = Race;
        if (race == RACE_BOAT || race == RACE_SHIP || race == RACE_LAUNCH || race == RACE_GHOST_SHIP) return 0;
    }

    // attacker lookup from sourceId
    {
        ushort src = damagePacket->source;
        if (src <= 0 || src >= 0x1388)
            attackerEntity = 0;
        else
            attackerEntity = g_EntityArray[src];
    }

    // spell from packet->spell; set zero if field_8a == 0x91
    int zero = 0;
    tempValue = damagePacket->spell;
    if (tempValue != -1) {
        EQ_Spell* spellData;
        if (tempValue < 0 || tempValue >= 0xfa0) {
            spellData = g_pSpellManager->DefaultSpell;
            if ((char)spellData->Attrib[0] == (char)0x91)
                zero = 1;
        } else {
            spellData = g_pSpellManager->Spells[tempValue];
            if ((char)spellData->Attrib[0] == (char)0x91)
                zero = 1;
        }
    }

    if (TotalSpellAffects(0x28, true, 0) > 0 && tempValue != 0x3d6 && !zero && checkDamageShields != 0)
        damageAmount = -5;

    // minHpThreshold
    spawn = SpawnInfo;
    if (spawn != 0) {
        if (spawn->Type == 1)
            minHpThreshold &= 0;
        else if (spawn->Deity == DEITY_MNPC)
            minHpThreshold = 1;
        else
            minHpThreshold = -10;
        EQPlayer* q = SpawnInfo;
        if (q != 0 &&
            Cur_HP(q->Type) < minHpThreshold)
            return 0;
    }

    if (damageAmount <= 0) goto L_9a6;

    // FP damage-reduction block (rune absorb)
    {
        EQPlayer* c1 = SpawnInfo;
        if (c1 != 0 && c1->Type == 0 && damagePacket->type == 0xe7) {
            Action_Struct* pk = damagePacket;
            EQ_Spell* spell;
            int sel;
            spell = 0;
            if (IsValidSpellIndex(pk->spell)) {   // 0x004d79ea
                int effectSpellId = pk->spell;
                if (effectSpellId < 0 || effectSpellId >= 0xfa0)
                    spell = g_pSpellManager->DefaultSpell;
                else
                    spell = g_pSpellManager->Spells[effectSpellId];
            }
            EQPlayer* attk;
            {
                ushort src = pk->source;
                if (src > 0) {
                    if (src < 0x1388)
                        attk = g_EntityArray[src];
                    else
                        attk = 0;
                } else {
                    attk = 0;
                }
            }
            if (spell != 0 && (char)spell->SpellType == 0 && attk != 0 &&
                attk->Type == 0 && SpawnInfo->Deity != DEITY_MNPC) {
                uchar attackerClass = attk->Class;
                dmgF = (float)damageAmount;
                if (attackerClass == CLASS_PALADIN || attackerClass == CLASS_BARD || attackerClass == CLASS_RANGER || attackerClass == CLASS_SHADOWKNIGHT) {
                    short spellData = pk->spell;
                    scale = 0.8f;   // 0x005e8544
                    if (spellData == 0x58 || spellData == 0xad6)
                        scale = g_0x005e86d4;
                } else {
                    if (attackerClass < 1 || attackerClass > 0xf)
                        sel = 0x27;
                    else
                        sel = spell->ClassLevel[attackerClass];
                    if (sel < 0xe)        scale = g_0x005e86e0;
                    else if (sel < 0x18)  scale = g_0x005e86dc;
                    else if (sel >= 0x27) scale = g_0x005e86d8;
                    else                  scale = g_0x005e86d4;
                }
                prod = dmgF;
                prod *= scale;
                damageAmount = (short)prod;
                if (damageAmount < 1) damageAmount = 1;
            }
        }
    }

    // OP_EnvDamage send for env damage types
    if (SpawnInfo != 0 && this == g_pCharInfo) {
        uchar t = damagePacket->type;
        if (t == 0xf4 || t == 0xf6 || (t > 0xf9 && t <= 0xfd))
            send_message((int)&g_world, OP_EnvDamage, damagePacket, 0x24, 1);   // 0x0054e51a
    }

    // non-melee hit message
    if (IsMeleeDmg(damagePacket) == 0) {   // 0x004f30e8
        build_token_string_PARAM((char*)(cb.buf), (int)(STR_YOU_HIT_NONMELEE), (char*)(_itoa(damageAmount, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(cb.buf, 0x11b, 1); // 0x00537f99
    }
    aff = GetPCSpellAffect(0x1f, (short*)(0));
    if (aff != 0) {
        RemovePCAffect((int)aff);
        UnStunMe(); // 0x004c0102
    }

    // aff 0x40 (charm/mez break by level)
    {
    aff = GetPCSpellAffect(0x40, (short*)(0));
    if (aff != 0) {
        int chance = 0xa;
        if (aff->SpellId == 0x12f) {
            uchar lvl = Level;
            if (lvl > 0x31)
                chance = 1;
            else if (lvl > 0x2c)
                chance = 1;
            else if (lvl > 0x27)
                chance = 1;
            else if (lvl > 0x1e)
                chance = 2;
            else if (lvl > 0x18)
                chance = 0xc;
        } else if (aff->SpellId == 0x26b) {
            chance = 0x14;
        }
        if (EQ_Character_generateRandomNumberInRange(chance) == 0) {   // 0x004b9eeb
            RemovePCAffect((int)aff);
            UnStunMe(); // 0x004c0102
        }
    }
    }

    // aff 0x3b (riposte/reflect on self)
    {
    aff = GetPCSpellAffect(0x3b, (short*)(0));
    if (aff != 0) {
        ushort src = damagePacket->source;
        if (src > 0 && src != SpawnInfo->SpawnId &&
            IsMeleeDmg(damagePacket) != 0 && damagePacket->type != 0x33 &&   // 0x004f30e8
            IsValidSpellIndex(aff->SpellId)) {   // 0x004d79ea
            int effectSpellId = aff->SpellId;
            EQ_Spell* effectSpell;
            if (effectSpellId < 0 || effectSpellId >= 0xfa0)
                effectSpell = g_pSpellManager->DefaultSpell;
            else
                effectSpell = g_pSpellManager->Spells[effectSpellId];
            if (effectSpell != 0) {
                int ta = TotalSpellAffects(0x3b, true, 0);
                if (ta < 0)
                    abs(ta);  // 0x005c7180
            }
        }
    }
    }

    // aAtk 0x79 on attacker
    if (attackerEntity != 0) {
        EQ_Character* attkChar = (EQ_Character*)attackerEntity->CharInfo;
        if (attkChar != 0) {
            _GAMEBUFFINFO* aAtk = attkChar->GetPCSpellAffect(0x79, (short*)(0));
            if (aAtk != 0) {
                ushort src = damagePacket->source;
                if (src > 0 && src != SpawnInfo->SpawnId &&
                    IsMeleeDmg(damagePacket) != 0 && damagePacket->type != 0x33 &&   // 0x004f30e8
                    IsValidSpellIndex(aAtk->SpellId)) {   // 0x004d79ea
                    int effectSpellId = aAtk->SpellId;
                    EQ_Spell* effectSpell;
                    if (effectSpellId < 0 || effectSpellId >= 0xfa0)
                        effectSpell = g_pSpellManager->DefaultSpell;
                    else
                        effectSpell = g_pSpellManager->Spells[effectSpellId];
                    if (effectSpell != 0 && attkChar->TotalSpellAffects(0x79, true, 0) < 0) {
                        short ta = attkChar->TotalSpellAffects(0x79, true, 0);
                        abs(ta);  // 0x005c7180
                    }
                }
            }
        }
    }

    // damage shield absorb loop (aDs 0x37 / 0x4e)
    {
        uchar t = damagePacket->type;
        if (t == 0xfc || t == 0xfb || t == 0xfa || checkDamageShields != 1)
            goto L_723;
        _GAMEBUFFINFO* t37a = GetPCSpellAffect(0x37, (short*)(0));
        _GAMEBUFFINFO* aDs = t37a;
        if (t37a == 0) {
            if (damagePacket->type == 0xe7)
                aDs = GetPCSpellAffect(0x4e, (short*)(0));
            if (aDs == 0) goto L_723;
        }
        for (;;) {
            for (;;) {
                if (damageAmount <= 0) goto L_723;
                int v = aDs->Counters - damageAmount;
                if (v < -0x7fff) v = -0x7fff;
                aDs->Counters = (short)v;
                if (v < 1) {
                    damageAmount = abs((short)v);  // 0x005c7180
                    RemovePCAffect((int)aDs);
                } else {
                    damageAmount = -6;
                }
                _GAMEBUFFINFO* t37 = GetPCSpellAffect(0x37, (short*)(0));
                aDs = t37;
                if (t37 == 0) break;
            }
            if (damagePacket->type == 0xe7)
                aDs = GetPCSpellAffect(0x4e, (short*)(0));
            if (aDs == 0) break;
        }
    }

L_723:
    if (damageAmount != -6) {
        if (damagePacket->type == 0xe7)
            ModifyCurHP(-damageAmount, (int)(attackerEntity));
        else
            ModifyCurHP(-damageAmount, (int)(0));
    }

    {
        EQPlayer* p = SpawnInfo;
        if (p == 0) goto L_7a7;
        remainingHp = Cur_HP(p->Type);
        SpawnInfo->HpCurrent = remainingHp;
        SpawnInfo->HpMax = Max_HP(SpawnInfo->Type);
        if (remainingHp >= 1) goto L_7bf;
    }
L_7a7:
    {
    EQPlayer* c2v = SpawnInfo;
    if (c2v != 0 && (char)StunnedState < 3)   // (char) on purpose (measured): plain StunnedState (unsigned char) changes the code -- a signed compare
        c2v->KnockedOut(); // 0x0050b5a7
    }
L_7bf:
    if (remainingHp > 0) {
        int doStun = 0;
        uchar ty = damagePacket->type;
        if (ty == 0xa)
            doStun = 1;
        if (attackerEntity != 0 && ty == 0x1e &&
            attackerEntity->Level > 0x36 && attackerEntity->Class == CLASS_WARRIOR)
            doStun = 1;
        if (doStun != 0 && Race != RACE_OGRE && attackerEntity != 0 && Race != RACE_OGGOK_CITIZEN) {
            union { int (__stdcall* f)(int); int (EQ_Character::*m)(int); } u;   // 0x004ba47d: the definer's stdcall free function, called with this in ECX as before
            u.f = &::save_bash;   // 0x004ba47d
            union { int (__stdcall* f)(int); int (EQ_Character::*m)(int); } u2;   // 0x005586f7: the definer's stdcall C function, called with this in ECX as before (the reverse union)
            u2.f = &::EQ_Character_ResistsStun;   // 0x005586f7
            int r55 = (this->*u.m)(attackerEntity->Level);
            int roll = RandNbr() % 0x65;
            if (roll < 1) roll = 1;
            if (roll <= 0x62) {
                if (roll <= r55) {
                    if (EQ_Character_generateRandomNumberInRange(0xa) > 1) {   // 0x004b9eeb
                        short v = SpawnInfo->ActorInfo->CastingSpellId;
                        if (v != -1 && (v < 0x35b || v > 0x3ff) &&
                            (this->*u2.m)(0) == 0)
                            StopSpellCast2(1);
                    }
                } else goto L_aa;
            } else {
L_aa:
                if ((this->*u2.m)(attackerEntity->Level) == 0 &&
                    g_pAltAdvManager->CalculateStalwartEnduranceChance(this) == 0) // 0x004b78fd
                    StunMe(0x7d0);
            }
        }
    }

L_8c6:
    if (remainingHp <= minHpThreshold) {
        IAmDead(damagePacket, damageAmount);   // 0x004bfcfc
        goto L_9a6;
    }
    Action_Struct* p;
    {
        p = damagePacket;
        ushort src = p->source;
        if (src == p->target && SpawnInfo != 0 && SpawnInfo->Type == 1) {
            char valid = IsValidSpellIndex(p->spell);   // 0x004d79ea
            if (!valid && damageAmount > 0x1388)
                sendDamagePacket &= valid;
        }
    }
    if (sendDamagePacket != 0) {
        p = *(Action_Struct**)((char*)&damageAmount + 4);   // damagePacket (the parameter after damageAmount), read through damageAmount's address on
                                                            // purpose: read by name (p = damagePacket) the function compiles 22 bytes shorter (measured)
        g_LastDamageSource = p->source;   // 0x007985ee
        outPacket.target = p->target;
        outPacket.source = p->source;
        outPacket.type = p->type;
        outPacket.spellid = (ushort)p->spell;
        outPacket.damage = damageAmount;
        outPacket.force = p->force;
        outPacket.hit_heading = p->hit_heading;
        outPacket.pushup_angle = p->pushup_angle;
        if (passed_solo == 0 && passed_tutorial == 0)
            send_message((int)&g_world, OP_Damage, &outPacket, sizeof(outPacket), 1);   // 0x0054e51a
        g_pEverQuest->ReportSuccessfulHit(&outPacket, 1, 0); // 0x005297d2
    }

L_9a6:
    return (ushort)damageAmount;
}
