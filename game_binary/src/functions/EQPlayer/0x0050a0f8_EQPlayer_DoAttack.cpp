#include "EQ_Item.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Container.h"
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
extern const float g_0x005e8700;   // 0x005e8700 .rdata 39.99f (old comment: placeholder for 39.99f -- verify addr; the binary holds 39.99f there; const; shared with 0x004c483b; defined in EQ_Character_data.cpp)
extern int g_0x007b9648; // ZoneID (dword, read from +0x09e5)
// 0x0050a0f8 EQPlayer_DoAttack
// The second argument stays int (Mac and MMOBUGS unsigned char): the body keeps whole ints in its slot (0x640, the attack
// delay) and takes its address as an int*, so as unsigned char it doesn't compile.
// this = ESI = player (EQPlayer*). RET 12: attackType(+8), skillID(+0xc), target(+0x10).

extern "C" int   g_0x005fba28;   // CombatEQ sentinel object (address used literally)
extern "C" char  g_0x00798780;   // PlayerisHidingBoolean (byte)
extern "C" char  g_0x00798560;   // passed_solo (EQMisc.h)
#include "SkillManager.h"
extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// free callees (cdecl/stdcall)
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (varargs, cdecl) -- own pick-any copy
#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" void __cdecl   send_message(int*, int, void*, int, int); // 0x0054e51a; send_message OpCode
extern "C" bool __cdecl   IsValidSpellIndex(int);                        // 0x004d79ea; IsValidSpellIndex
#include "EQPlayer.h"
#include "EQ_Equipment.h"


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMissile.h"


#include "CDisplay.h"
#include "EQ_Character.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"
#include "Packets.h"   // moveItem, messages 0x412C / 0x4147 out
int EQPlayer::DoAttack(unsigned char attackType, int skillID, EQPlayer* target)   // 0x0050a0f8
{
    int self = (int)this;
#define SELF  ((EQPlayer*)self)   // this, through the local self (the bytes need self as the base)
#define SI(m) ((int)SELF->m)        // a pointer field as an int: the body keeps CharInfo / ActorInfo in int variables (actor, ...)
#define SC(m) ((char)SELF->m)       // a byte field as a signed char: the body compares and keeps them as char (spawnType, ps)
    int zero = 0;                 // EDI zero-cache
    int result10;                 // [EBP-0x10]
    int* timer14;                 // [EBP-0x14]
    int local1c;
    EQ_PC* ci;                       // [EBP-0x1c] char_info_ptr
    float local20;                // [EBP-0x20]
    moveItem opmsg;               // [EBP-0x2c..-0x24] messages 0x412C / 0x4147: the ammo moved or used up
    int local18;                  // [EBP-0x18]
    int nmd;                      // networkMessageData
    int aff;
    int actor;
    int item;
    int n;
    unsigned int uv;
    int tgt;
    char ps;

    local20 = 0.0f;
    timer14 = 0;
    ci = (EQ_PC*)SI(CharInfo);
    if (ci == 0) goto ret;
    actor = SI(ActorInfo);
    if (actor == 0) goto ret;
    if (((EQPMInfo*)actor)->CastingSpellId != -1 && SC(Class) != CLASS_BARD) goto ret;

    {
        char spawnType = SC(Type);
        unsigned char* s9p = &ci->StunnedState;
        if (spawnType == 0) {
            if (*s9p == 1) {
                token_string_to_client(ci, (int)(STR_YOU_CANT_ATTACK_WHILE_STUNNED), (int)(0xd), (short)(0));
                goto ret;
            }
            spawnType = SC(Type);
        }
        if (spawnType == 0) {
            char st = (char)(ci)->StunnedState;
            if (st == 2 || st == 3 || st == 4) goto ret;
        }
        if ((unsigned char)spawnType > 1) goto ret;
        if (spawnType == 0 && SI(CharInfo) != 0) {
            char st2 = (char)ci->StunnedState;
            if (st2 == 7 || st2 == 4) goto ret;
            if (ci->Unknown0D00 != 0) goto ret;
        }
    }

    aff = (int)(ci->GetPCSpellAffect(0x0c, 0)); // 0x004c69fe
    SELF->CharInfo->RemovePCAffect(aff); // 0x004cb0d4
    aff = (int)(SELF->CharInfo->GetPCSpellAffect(0x1c, 0)); // 0x004c69fe
    SELF->CharInfo->RemovePCAffect(aff); // 0x004cb0d4
    aff = (int)(SELF->CharInfo->GetPCSpellAffect(0x1d, 0)); // 0x004c69fe
    SELF->CharInfo->RemovePCAffect(aff); // 0x004cb0d4
    aff = (int)(SELF->CharInfo->GetPCSpellAffect(0x5e, 0)); // 0x004c69fe
    SELF->CharInfo->RemovePCAffect(aff); // 0x004cb0d4

    if (g_0x00798780 != 0 || g_SkillInUse == SKILL_HIDE) {   // 0x007989e2
        if (g_SkillInUse == SKILL_HIDE) g_SkillInUse = -1;   // 0x007989e2
        g_0x00798780 = 0;
        SELF->CharInfo->UpdateMyVisibleStatus(); // 0x004c0b2b
        int s = (int)g_pStringTable->getString(STR_YOU_HAVE_MOVED_AND_ARE_NO, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat((char*)(s)); // 0x005380fd
    }

    if (attackType == 0x64) goto handle64;


skill_ok:
    {
        EQ_PC* charInfo = (EQ_PC*)SI(CharInfo);
        if (charInfo == 0) {
            EQTRACE((int)"** Unable to DoAttack() because My_Char is NULL for %s!!!\n", (int)SELF->Name); // 0x00402314; EQTRACE; 0x00610200
            goto ret;
        }
        if (g_Harmless != 0 || attackType == 0) goto ret;   // 0x007985f0
        uv = attackType;
        local1c = (int)uv;
        switch (uv) {
        case 0x0b: {
            actor = SI(ActorInfo);
            timer14 = (int*)&((EQPMInfo*)actor)->PrimaryAttackTimer;
            if (actor != 0) {
                if ((char)((EQPMInfo*)actor)->LastAttack != 0x0b) {
                    g_pDisplay->UpdateItemSlot(this, 7, (int)(&g_0x005fba28)); // 0x004a9e55
                    g_pDisplay->UpdateItemSlot(this, 8, (int)(&g_0x005fba28)); // 0x004a9e55
                    EQ_Equipment* p2d = (EQ_Equipment*)(charInfo->Inventory[11]);
                    if (p2d != 0)
                        g_pDisplay->UpdateItemSlot(this, 8, (int)p2d->IDFile); // 0x004a9e55
                }
                SELF->ActorInfo->LastAttack = 0x0b;
            }
            break; }
        case 0x0d: {
            actor = SI(ActorInfo);
            timer14 = (int*)&((EQPMInfo*)actor)->PrimaryAttackTimer;
            if (actor != 0) {
                if ((char)((EQPMInfo*)actor)->LastAttack == 0x0b) {
                    EQ_Equipment* p2f = (EQ_Equipment*)(charInfo->Inventory[13]);
                    if (p2f != 0) g_pDisplay->UpdateItemSlot(this, 7, (int)p2f->IDFile); // 0x004a9e55
                    else g_pDisplay->UpdateItemSlot(this, 7, (int)((void*)&g_0x005fba28)); // 0x004a9e55
                    EQ_Equipment* p30 = (EQ_Equipment*)(charInfo->Inventory[14]);
                    if (p30 != 0) g_pDisplay->UpdateItemSlot(this, 8, (int)p30->IDFile); // 0x004a9e55
                    else g_pDisplay->UpdateItemSlot(this, 8, (int)((void*)&g_0x005fba28)); // 0x004a9e55
                }
                SELF->ActorInfo->LastAttack = 0x0d;
            }
            break; }
        case 0x0e: {
            actor = SI(ActorInfo);
            timer14 = (int*)&((EQPMInfo*)actor)->SecondaryAttackTimer;
            if (actor != 0) {
                if ((char)((EQPMInfo*)actor)->LastAttack == 0x0b) {
                    EQ_Equipment* p2f = (EQ_Equipment*)(charInfo->Inventory[13]);
                    if (p2f != 0) g_pDisplay->UpdateItemSlot(this, 7, (int)p2f->IDFile); // 0x004a9e55
                    else g_pDisplay->UpdateItemSlot(this, 7, (int)((void*)&g_0x005fba28)); // 0x004a9e55
                    EQ_Equipment* p30 = (EQ_Equipment*)(charInfo->Inventory[14]);
                    if (p30 != 0) g_pDisplay->UpdateItemSlot(this, 8, (int)p30->IDFile); // 0x004a9e55
                    else g_pDisplay->UpdateItemSlot(this, 8, (int)((void*)&g_0x005fba28)); // 0x004a9e55
                }
                SELF->ActorInfo->LastAttack = 0x0e;
            }
            break; }
        }

        char cv = (char)attackType;
        if (cv == 0x0d || cv == 0x0e || cv == 0x0b) {

        // cv == 0xb/0xd/0xe path
        {
            result10 = (int)charInfo->Inventory[local1c];
            EQ_Equipment* pv = (EQ_Equipment*)result10;
            if (pv != 0) {
                item = pv->IsWeapon();   // IsWeapon 0x004cd9c2
                if (item != 0) goto item_ok;
                goto ret;
            } else {
                if ((char)attackType == 0x0b) goto ret;
                result10 = (int)g_pUnarmedWeapon;
                pv = (EQ_Equipment*)result10;
                pv->Damage = (char)(charInfo->*(int (EQ_Character::*)(unsigned char, int))&EQ_Character::GetSkillBaseDamage)(0x1c, (int)target);   // 0x004bdc9c (re-typed: the caller's types kept)
                pv->Skill = 0x16;
                pv->AttackDelay = 0x1c;
                item = (int)pv;
                if (item == 0) goto ret;
            }
        item_ok:
            if (pv->IsWeapon() == 0 /* IsWeapon 0x004cd9c2 */ && pv->Skill != 0x0d
                    && pv->Skill != 0x16) goto ret;
            int pvf9 = pv->AttackDelay;
            if (pv->Skill == 0x16) {
                skillID = SkillDict[pvf9]->ReuseTimer;
                if (SC(Class) == CLASS_MONK && (unsigned char)SC(Level) > 0x1a) {
                    EQ_PC* selfPc = (EQ_PC*)SI(CharInfo);
                    int iv = ((SELF->Level - 0x18) / 4) * 100;
                    if (selfPc != 0 && selfPc->Race == RACE_IKSAR && SC(Type) == 0)
                        iv = ((SELF->Level - 0x18) / 6) * 100;
                    if (iv > 1000) iv = 1000;
                    int* accp = &skillID;
                    *accp -= iv;
                    unsigned char plv = SELF->Level;
                    if (plv > 0x3c) {
                        *accp = 0x960;
                        if (plv > 0x3d) *accp = 0x898;
                        if (plv > 0x3e) *accp = 2000;
                        if (selfPc->Race == RACE_IKSAR && SC(Type) == 0) *accp += 100;
                    }
                    if (selfPc != 0 && selfPc->Inventory[12] != 0
                        && selfPc->Inventory[12]->ID == 0x299c && plv > 0x32)
                        skillID = 0x640;
                    pv = (EQ_Equipment*)result10;
                }
                if (SC(Class) == CLASS_BEASTLORD && (unsigned char)SC(Level) > 0x1a) {
                    int iv = ((SELF->Level - 0x18) / 5) * 100;
                    if (iv > 1000) iv = 1000;
                    skillID -= iv;
                }
            } else {
                skillID = pv->AttackDelay * 100;
            }
            unsigned int aspd;
            if (pv->Skill == 5) aspd = ModifyAttackSpeed((unsigned int)skillID, 1); // 0x0050a039
            else                          aspd = ModifyAttackSpeed((unsigned int)skillID, 0); // 0x0050a039
            skillID = (int)aspd;
            int now = EqGetTime();
            int prev = *timer14;
            local18 = prev;
            int dt = now - prev;
            if ((unsigned int)dt < (unsigned int)skillID
                && ((SC(Type) != 1 || (actor = SI(ActorInfo)) == 0
                        || ((EQPMInfo*)actor)->Unknown41C <= 1)
                    && ((actor = SI(ActorInfo)) == 0 || ((EQPMInfo*)actor)->Unknown330 == 0))) {
                if (SC(Type) == 1 && actor != 0 && ((EQPMInfo*)actor)->Unknown41C < 2) {
                    ((EQPMInfo*)actor)->Unknown41C = 0;
                }
                goto ret;
            }
            *timer14 = now;
            if (SC(Type) == 0) {
                ps = SC(StandingState);
                if (ps != 100) {
                    if (ps == 0x66) {
                        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_NOT_IN_CONTROL, (bool*)(zero))), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        goto ret;
                    }
                    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_MUST_BE_STANDING_TO_ATTACK, (bool*)(zero))), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    goto ret;
                }
                skillID = 0;
                if (attackType == 0x0b) {
                    float hgt;
                    float hdiff;
                    if (target == 0) {
                        hgt = 0.0f;
                        goto height_check;
                    }
                    if (g_pDisplay->PlayerDistance(this, target, 0.0f) < 30.0f) { // 0x004b1f80; 0x005e86d0
                        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOUR_TARGET_IS_TOO_CLOSE_TO, 0)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        *timer14 = local18;
                        return 1;
                    }
                    hdiff = (target->Z - target->ModelHeightOffset)
                         - (SELF->Z - SELF->ModelHeightOffset);
                    hgt = (hdiff < 0.0f) ? -hdiff : hdiff;   // 0x005e6f4c
                height_check:
                    if (hgt > g_0x005e8700 && StartWorldDisplayZoneIndex != 0x47) {   // 0x007b9648
                        int s = (int)g_pStringTable->getString(STR_YOUR_TARGET_IS_TOO_FAR_ABOVE, 0); // 0x007f9490; 0x00550efe
                        g_pEverQuest->dsp_chat((char*)(s)); // 0x005380fd
                        skillID = 1;
                        *timer14 = local18;
                    }
                    if (pv->Skill == 5) {
                        local20 = (float)pv->Range;
                        EQ_Item* p37 = charInfo->Inventory[21];
                        local20 = local20;
                        if (p37 != 0 && ((EQ_Equipment*)p37)->Skill == 0x1b) {
                            local20 = local20 + (float)((EQ_Equipment*)p37)->Range;
                        }
                    } else {
                        EQ_Equipment* p37b = (EQ_Equipment*)(charInfo->Inventory[21]);
                        if (p37b != 0) {
                            local20 = (float)p37b->Range;
                        } else {
                            EQ_Equipment* p2d = (EQ_Equipment*)(charInfo->Inventory[11]);
                            if (p2d == 0) goto lab_ab61;
                            local20 = (float)p2d->Range;
                        }
                    }
                    goto lab_ab64;
                } else {
                lab_ab61:
                    local20 = local20;
                lab_ab64:
                    char hit = CanIHitTarget((EQPlayer*)((void*)target), local20); // 0x00509e09
                    if ((hit == 0 || skillID != SKILL_1H_BLUNT) && passed_solo == 0) {
                        if (target != 0) EQTRACE((int)"I CAN'T HIT %s.\n", (int)target->Name);   // 0x00402314; 0x006101ec
                        if (attackType != 0x0b) goto ret;
                        *timer14 = local18;
                        goto ret;
                    }
                    {
                        char it_ae = 0;
                        if ((int)pv == 0 || (int)pv == (int)g_pUnarmedWeapon
                            || (unsigned char)(it_ae = (char)pv->Weight) < 0x1a) {
                            skillID = 2;
                        rand_check:
                            if (RandNbr() % (skillID + 1) != 0) goto after_fatigue;
                        set_fat1:
                            local18 = (char)(charInfo)->Fatigue + 1;
                            charInfo->SetFatigue(local18); // 0x004d06c8
                            goto after_fatigue;
                        }
                        if ((unsigned char)it_ae < 0x33) { skillID = 1; goto rand_check; }
                        if ((unsigned char)it_ae < 0x65) goto set_fat1;
                        local18 = (char)(charInfo)->Fatigue + 2;
                    do_fat:
                        charInfo->SetFatigue(local18); // 0x004d06c8
                        goto after_fatigue;
                    }
                }
            }
            if (SC(Type) == 1 && (actor = SI(ActorInfo)) != 0
                && ((EQPMInfo*)actor)->Unknown41C < 2) {
                ((EQPMInfo*)actor)->Unknown41C = 1;
            }
        after_fatigue:
            if ((int)pv != 0 && (int)pv != (int)g_pUnarmedWeapon && pv->EffectBuffType >= 2
                && IsValidSpellIndex((int)pv->SpellId) && pv->EffectType == 0) {   // 0x004d79ea
                charInfo->Dex(); // 0x004bb34e
                RandNbr();
            }
            {
                int iv = local1c;
                switch (iv) {
                case 0x0d: {
                        if (target == 0) {
                            new EQMissile((EQ_Equipment*)result10, (EQPlayer*)self, 0, "PLAYER_1", attackType, 0);   // 0x006050ac
                        } else {
                            DoMissileHit((EQPlayer*)(self), target, (EQ_Equipment*)(result10), attackType);
                        }
                        char ok2 = (charInfo->*(char (EQ_Character::*)(unsigned char, unsigned char))&EQ_Character::CanDoubleAttack)((unsigned char)target, attackType);   // 0x004bdb36 (re-typed: the caller's types kept)
                        if (ok2 != 1) goto ret;
                        if (target == 0) {
                            *(int*)&target = (int)(new EQMissile((EQ_Equipment*)result10, (EQPlayer*)self, 0, "PLAYER_1", attackType, 0));   // 0x006050ac
                            goto ret;
                        }
                        DoMissileHit((EQPlayer*)(self), target, (EQ_Equipment*)(result10), attackType);
                        return 1;
                    }
                case 0x0e: {
                        if (charInfo->CanSecondaryAttack(target) != 1) goto ret; // 0x004bdaaa
                        if (target == 0) {
                            new EQMissile((EQ_Equipment*)result10, (EQPlayer*)self, 0, "PLAYER_1", attackType, 0);   // 0x006050ac
                        } else {
                            DoMissileHit((EQPlayer*)(self), target, (EQ_Equipment*)(result10), attackType);
                        }
                        if ((short)(charInfo)->Skills[SKILL_DOUBLE_ATTACK] <= 0x95) goto ret;
                        char ok = (charInfo->*(char (EQ_Character::*)(unsigned char, unsigned char))&EQ_Character::CanDoubleAttack)((unsigned char)target, attackType);   // 0x004bdb36 (re-typed: the caller's types kept)
                        if (ok != 1) goto ret;
                        if (target == 0) {
                            *(int*)&target = (int)(new EQMissile((EQ_Equipment*)result10, (EQPlayer*)self, 0, "PLAYER_1", attackType, 0));   // 0x006050ac
                            goto ret;
                        }
                        DoMissileHit((EQPlayer*)(self), target, (EQ_Equipment*)(result10), attackType);
                        goto ret;
                    }
                case 0x0b: {
                // iv == 0x0b : ammo handling
                if (charInfo->Inventory[11] == 0) goto ret;
                char amr = HandleAmmo(); // 0x0050b0fe
                if (amr == 0) {
                    if (charInfo->Inventory[11] == 0 || target == 0) goto ret;
                    int mk = 0x0b;
                    DoMissileHit((EQPlayer*)(self), target, (EQ_Equipment*)(charInfo->Inventory[11]), (unsigned char)mk);
                    ::operator delete((void*)(charInfo)->Inventory[11]);  // 0x005c63b3
                    charInfo->Inventory[11] = 0;
                    opmsg.to = 0xffffffff; opmsg.qty = 0; opmsg.from = mk;
                    send_message(&g_world, OP_MoveItem, &opmsg, sizeof(opmsg), 1);   // 0x0054e51a
                    g_pDisplay->UpdateItemSlot(this, 8, (int)((void*)&g_0x005fba28)); // 0x004a9e55
                    goto ret;
                }
                if (amr == 1) {
                    EQ_Item* p37 = charInfo->Inventory[21];
                    if (p37 != 0 && target != 0) {
                        DoMissileHit((EQPlayer*)(self), target, (EQ_Equipment*)(p37), 0x0b);
                        int ab = charInfo->GetAbility(0x54); // 0x004c3fb0
                        EQPlayer* p21 = charInfo->SpawnInfo;
                        if (p21 == 0 || (int)(p21)->ActorInfo == 0 || ab == 0) {
                            char idxByte = (char)0xff;
                            attackType = 0x15;
                            char found;
                            int j;
                            int& it = item;
                            if (((EQ_Equipment*)p37)->StackCount <= 1) {
                                found = 0;
                                int loopI = 0x16;
                                EQ_Item** ip = &charInfo->Inventory[22];
                                do {
                                    if (found == 0) {
                                        it = (int)*ip;
                                        if (it != 0 && ((EQ_Item*)it)->ID == p37->ID) {
                                            found = 1; attackType = (unsigned char)loopI; p37 = (EQ_Item*)it;
                                        } else if ((int)*ip != 0 && ((EQ_Item*)it)->Type == 1 && (j = 0, 1)) {
                                            int cnt = ((EQ_Container*)it)->Capacity;
                                            int lim = cnt;
                                            if (cnt > 0) {
                                                do {
                                                    cnt = (int)((EQ_Container*)it)->items[j];
                                                    if (cnt != 0 && ((EQ_Item*)cnt)->ID == p37->ID) {
                                                        found = 1; attackType = (unsigned char)loopI;
                                                        idxByte = (char)j; p37 = (EQ_Item*)cnt;
                                                    }
                                                    j++;
                                                } while (j < lim);
                                            }
                                        }
                                    }
                                    loopI++; ip++;
                                } while (loopI <= 0x1d);
                            }
                            ((EQ_Equipment*)p37)->StackCount = ((EQ_Equipment*)p37)->StackCount - 1;
                            uv = attackType;
                            unsigned int& uv7 = uv;
                            if (uv7 < 0x40) {
    if (idxByte >= 0) opmsg.from = (int)idxByte + (uv7 * 5 + 0xf) * 2;
    else opmsg.from = uv7;
                            } else {
    if (idxByte >= 0) opmsg.from = (int)idxByte + (uv7 * 5 + 0xf) * 2;
    else opmsg.from = uv7;
                            }
                            opmsg.to = 0xffffffff; opmsg.qty = 0xffffffff;
                            send_message(&g_world, OP_DeleteCharge, &opmsg, sizeof(opmsg), 1);   // 0x0054e51a
                            if (((EQ_Equipment*)p37)->StackCount > 0) goto ret;
                            {
                                EQ_Item** slot;
                                if (idxByte >= 0) {
                                    EQ_Container* bagv = (EQ_Container*)(charInfo->Inventory[uv7]);
                                    if (idxByte >= 0) goto L_bag;
                                L_bag:
                                    slot = &bagv->items[idxByte];
                                } else
                                    slot = &charInfo->Inventory[uv7];
                                ::operator delete((void*)*slot);  // 0x005c63b3
                                *slot = 0;
                            }
                        }
                    }
                    goto ret;
                }
                {
                    if (amr != 2) goto ret;
                    EQ_Equipment* p2d = (EQ_Equipment*)(charInfo->Inventory[11]);
                    if (p2d == 0 || p2d->Skill != 0x13 || target == 0) goto ret;
                    DoMissileHit((EQPlayer*)(self), target, p2d, 0x0b);
                    int stackable = IsStackable(charInfo->Inventory[11]);   // 0x004f0bd4
                    if (stackable != 0) {
                        unsigned char amr2 = p2d->StackCount;
                        if (!(amr2 > 0)) goto lab_b06f;
                        amr2 = (unsigned char)(amr2 - 1);
                        p2d->StackCount = amr2;
                        if (amr2 == 0) {
                            ::operator delete((void*)(charInfo)->Inventory[11]);  // 0x005c63b3
                            charInfo->Inventory[11] = 0;
                        }
                        opmsg.to = 0xffffffff; opmsg.qty = 0xffffffff; opmsg.from = 0x0b;
                        send_message(&g_world, OP_DeleteCharge, &opmsg, sizeof(opmsg), 1);   // 0x0054e51a
                    } else {
                    lab_b06f:
                        ::operator delete((void*)(charInfo)->Inventory[11]);  // 0x005c63b3
                        charInfo->Inventory[11] = 0;
                        opmsg.to = 0xffffffff; opmsg.qty = 0; opmsg.from = 0x0b;
                        send_message(&g_world, OP_MoveItem, &opmsg, sizeof(opmsg), 1);   // 0x0054e51a
                    }
                    EQ_Equipment* p2f = (EQ_Equipment*)(charInfo->Inventory[13]);
                    if (p2f != 0) g_pDisplay->UpdateItemSlot(this, 7, (int)p2f->IDFile); // 0x004a9e55
                    else g_pDisplay->UpdateItemSlot(this, 7, (int)((void*)&g_0x005fba28)); // 0x004a9e55
                    {
                        EQ_Equipment* p2d = (EQ_Equipment*)(charInfo->Inventory[11]);
                        if (p2d != 0) g_pDisplay->UpdateItemSlot(this, 8, (int)p2d->IDFile); // 0x004a9e55
                        else {
                            EQ_Equipment* p30 = (EQ_Equipment*)(charInfo->Inventory[14]);
                            if (p30 != 0) g_pDisplay->UpdateItemSlot(this, 8, (int)p30->IDFile); // 0x004a9e55
                            else g_pDisplay->UpdateItemSlot(this, 8, (int)((void*)&g_0x005fba28)); // 0x004a9e55
                        }
                    }
                    goto ret;
                }
                }
                default: goto ret;
                }
            }
        }
        } else {

            switch (local1c) {
            case 100: {
                result10 = (int)g_pUnarmedWeapon;
                int p13 = result10;
                if (p13 == zero) goto ret;
                ((EQ_Equipment*)p13)->Damage = (char)(charInfo->*(int (EQ_Character::*)(unsigned char, int))&EQ_Character::GetSkillBaseDamage)((unsigned char)skillID, (int)target);   // 0x004bdc9c (re-typed: the caller's types kept)
                char sk = (char)skillID;
                ((EQ_Equipment*)p13)->Skill = 0x16;
                ((EQ_Equipment*)p13)->AttackDelay = sk;
                if (sk == 8 && (charInfo->Inventory[13] == 0
                        || (char)((EQ_Equipment*)charInfo->Inventory[13])->Skill != 2)
                    && SC(Type) == 0) {
                    int s = (int)g_pStringTable->getString(STR_BACKSTAB_WEAPON, 0); // 0x007f9490; 0x00550efe
                    g_pEverQuest->dsp_chat((char*)(s)); // 0x005380fd
                    goto ret;
                }
                unsigned int bd = SELF->ActorInfo->AbilityDelay;
                unsigned int attackDelay = ModifyAttackSpeed(bd, 0); // 0x0050a039
                unsigned int* tp = &SELF->ActorInfo->LastAbilityTime;
                int now = EqGetTime();
                if ((unsigned int)(now - *tp) < attackDelay
                    && (SC(Type) != 0 || SELF->ActorInfo->Unknown448 == 0)
                    && (SC(Type) != 1 || SELF->ActorInfo->Unknown41C <= 1))
                    goto ret;
                int scp = (int)&SELF->ActorInfo->Unknown448;
                if (*(int*)scp == zero) {
                    *tp = now;
                    SELF->ActorInfo->AbilityDelay = (unsigned int)SkillDict[(unsigned char)skillID]->ReuseTimer;
                } else {
                    *(int*)scp = zero;
                }
                ps = SC(StandingState);  // StandingState
                if (ps != 100) {
                    if (ps == 0x66) {
                        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_NOT_IN_CONTROL, (bool*)(zero))), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        goto ret;
                    }
                    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_MUST_BE_STANDING_TO_ATTACK, (bool*)(zero))), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    goto ret;
                }
                {
                    char hit = CanIHitTarget((EQPlayer*)((void*)target), 0.0f); // 0x00509e09
                    if (hit != 0 || passed_solo != 0) {
                        if (target == (EQPlayer*)zero) {
                            *(int*)&target = (int)(new EQMissile((EQ_Equipment*)result10, (EQPlayer*)self, 0, "PLAYER_1", attackType, 0));   // 0x006050ac
                            goto ret;
                        }
                        DoMissileHit((EQPlayer*)(self), target, (EQ_Equipment*)(result10), attackType);
                        goto ret;
                    }
                    tgt = (int)target;
                    if (tgt == zero) return 1;
                    EQTRACE((int)"I CAN'T HIT %s.\n", (int)((EQPlayer*)tgt)->Name); goto ret;   // 0x00402314; 0x006101ec
                }
            }
            case 0x65: {
            item = (int)charInfo->Inventory[13];
            if (item == 0) {
                int p13 = (int)g_pUnarmedWeapon;
                ((EQ_Equipment*)p13)->Damage = (char)(charInfo->*(int (EQ_Character::*)(unsigned char, int))&EQ_Character::GetSkillBaseDamage)(0x1c, (int)target);   // 0x004bdc9c (re-typed: the caller's types kept)
                ((EQ_Equipment*)p13)->Skill = 0x16;
                ((EQ_Equipment*)p13)->AttackDelay = 0x1c;
                item = p13;
            }
            {
                ps = SC(StandingState);
                if (ps != 100) {
                    if (ps == 0x66) {
                        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_NOT_IN_CONTROL, (bool*)(zero))), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        goto ret;
                    }
                    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_MUST_BE_STANDING_TO_ATTACK, (bool*)(zero))), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    return 1;
                }
                tgt = (int)target;
                char hit = CanIHitTarget((EQPlayer*)((void*)tgt), 0.0f); // 0x00509e09
                if (hit == 0 && passed_solo == 0) {
                    if (tgt == 0) goto ret;
                    EQTRACE((int)"I CAN'T HIT %s.\n", (int)((EQPlayer*)tgt)->Name); goto ret;   // 0x00402314; 0x006101ec
                }
                if (tgt != 0) {
                    DoMissileHit((EQPlayer*)(self), (EQPlayer*)(tgt), (EQ_Equipment*)(item), 0x0d);
                    goto ret;
                }
                *(int*)&target = (int)(new EQMissile((EQ_Equipment*)item, (EQPlayer*)self, 0, "PLAYER_1", 0x0d, 0));   // 0x006050ac
                goto ret;
            }
            }
            default: goto ret;
            }
        }
    }

handle64:
    {
        SkillManager* sd = SkillDict[(unsigned char)skillID];
        if (sd->BaseDamage < 1) {
            EQTRACE((int)"Trying to attack with non-combat skill (%s)\n", (int)g_pStringTable->getString(sd->nName, 0)); // 0x00402314; 0x007f9490; 0x00550efe; 0x0061023c
            goto ret;
        }
        if ((unsigned char)skillID == SKILL_BASH) {
            short race = (short)SELF->Race;
            if (race == RACE_TROLL || race == RACE_OGRE || race == RACE_BARBARIAN) goto skill_ok;
        }
        {
            EQ_PC* charInfo = (EQ_PC*)SI(CharInfo);
            result10 = (charInfo != 0) ? (int)(short)charInfo->HasSkill(skillID) : 0; // 0x004b9f08
            if (result10 == 0) goto ret;
            if (charInfo != 0 && (unsigned char)skillID == SKILL_BASH && SC(Type) == 0) {
                EQ_Equipment* p30 = (EQ_Equipment*)(charInfo->Inventory[14]);
                EQ_Equipment* p2f = (EQ_Equipment*)(charInfo->Inventory[13]);
                if (((p30 == 0 || p30->Type != 0) || p30->Skill != 8)
                    && (p2f == 0 || (p2f->ID != 0x2b2a
                        && p2f->ID != 0x2773 && p2f->ID != 0x382f))) {
                    result10 = 0;
                }
                if (p2f != 0 && charInfo->SpawnInfo != 0
                    && (int)(charInfo)->SpawnInfo->ActorInfo != 0
                    && charInfo->GetAbility(0x4f) != 0) { // 0x004c3fb0
                    char t = (char)p2f->Skill;
                    if (t == 1 || t == 4 || t == 0x23) result10 = 1;
                }
            }
            if (result10 == 0) goto ret;
        }
        goto skill_ok;
    }

ret:
    return 1;

}
