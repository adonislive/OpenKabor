#include "EQ_Equipment.h"
// 0x004bdc9c EQ_Character::GetSkillBaseDamage  [member fn, ECX=this=EDI, RET 8]
// Fresh derivation from assembly (prior best.cpp/prop were misfiled CheckForUnderFloor)

#pragma optimize("y", off)

#include "SkillManager.h"


#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004bdc9c

unsigned char EQ_Character::GetSkillBaseDamage(int skillId, EQPlayer* targetEntity)   // (targetEntity was int)
{
    unsigned char baseDamage = (unsigned char)((char*)&baseDamage - (char*)&baseDamage);

    if (IHaveSkill(skillId) == 0)   // 0x004bfff5
        goto L_ret;

    baseDamage = (unsigned char)SkillDict[(unsigned char)skillId]->BaseDamage;

    if ((unsigned char)skillId != SKILL_HAND_TO_HAND) {
        if (Skill((unsigned char)skillId) >= 0x19) (baseDamage)++;
        if (Skill((unsigned char)skillId) >= 0x4b) (baseDamage)++;
        if (Skill((unsigned char)skillId) >= 0x7d) (baseDamage)++;
        if (Skill((unsigned char)skillId) >= 0xaf) (baseDamage)++;
    } else {
        if (Class == CLASS_MONK) {
            baseDamage += Level / 5 + 2;
            if (baseDamage > 0x0d) baseDamage = 0x0d;
            if (Level > 0x31) (baseDamage)++;
            if (Level > 0x3e) (baseDamage)++;
            EQ_Equipment* p = (EQ_Equipment*)Inventory[12];
            if (p == 0) goto L_ret;
            if ((unsigned short)p->ID != 0x299c) goto L_ret;
            if (Level <= 0x32) goto L_ret;
            baseDamage = 9;
            goto L_ret;
        }
        if (Class != CLASS_BEASTLORD) goto L_ret;
        baseDamage += Level / 6 + 2;
        if (baseDamage > 0x0c) baseDamage = 0x0c;
        if (Level <= 0x31) goto L_ret;
        (baseDamage)++;
    }

    if ((unsigned char)skillId == SKILL_BASH) {
        EQ_Equipment* p = (EQ_Equipment*)Inventory[14];
        if (p == 0) goto L_ret;
        if (p->Skill != 8) goto L_ret;
        int adj = p->ArmorClass;
        baseDamage += Level / 5 + 2;
        if (p->RecSkill != 0 || p->RecLevel != 0)
            adj = AntiTwinkAdj(p, adj, 8);
        if ((int)baseDamage > adj) baseDamage = (unsigned char)adj;
    }

    if ((unsigned char)skillId == SKILL_BACKSTAB) {
        EQ_Equipment* pdac = (EQ_Equipment*)Inventory[13];
        if (!(pdac != 0 && SpawnInfo != 0 && SpawnInfo->Type == 0)) {
            if (SpawnInfo == 0) goto L_ret;
            if (SpawnInfo->Type != 1) goto L_ret;
        }
        if (pdac != 0) {
            unsigned char fa = pdac->Damage;
            if (pdac->RecSkill != 0) {
                baseDamage = fa;
                baseDamage = (unsigned char)AntiTwinkAdj(pdac, fa, pdac->Skill);
            } else {
                baseDamage = fa;
                if (pdac->RecLevel != 0)
                    baseDamage = (unsigned char)AntiTwinkAdj(pdac, fa, pdac->Skill);
            }
            if (targetEntity != 0) {
                if (pdac->ElemDmgType != 0 && pdac->ElemDmgAmount > 0) {
                    EQ_Character* t88 = targetEntity->CharInfo;
                    if (t88 != 0)
                        baseDamage += (unsigned char)((int)(t88)->ElementResistDmg(pdac, t88->Level));
                }
                if ((unsigned short)pdac->BaneDmgBody != 0 || (unsigned short)pdac->BaneDmgRace != 0) {
                    EQ_Character* t88b = targetEntity->CharInfo;
                    if (t88b != 0)
                        baseDamage += (unsigned char)((char)(t88b)->BaneDamage(pdac));   // 0x004ba356
                }
            }
        } else {
            baseDamage = 3;
        }
        int lvl = Skill(SKILL_BACKSTAB);
        baseDamage = (unsigned char)(long)(((float)lvl * 0.02f + 2.0f) * (int)baseDamage);   // 0x005e84e0, 0x005e8510
    }

L_ret:
    return baseDamage;
}
