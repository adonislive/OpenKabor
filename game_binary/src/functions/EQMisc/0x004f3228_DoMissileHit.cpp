#include "EQ_Equipment.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQPlayer.h"



int __cdecl EQ_Character_CalculateDamageBonus(EQ_PC* CharInfo, int itemId, int* damagePtr);   // CalculateDamageBonus -- the definer's C++ declaration; 0x004c3cef
extern "C" bool IsValidSpellIndex(int idx);                             // 0x004d79ea; IsValidSpellIndex cdecl
int __cdecl GetAnimNum(int skillId, int attackType, int isRangedAttack, float* animationSpeed);   // definer's C++ declaration; 0x004f29e9
extern "C" int send_message(int world, int op, void* buf, int len, int flag); // 0x0054e51a; send_message cdecl

#include "Packets.h"   // msgDoAttack

// Left on purpose (measured): these five locals in one struct, in this order, as the binary's frame has them; as plain
// locals (both orders) the object's first code section is 809 bytes, not 927.
struct AnimLocals {
    msgDoAttack packet;           // -0x20
    unsigned short playerSpawnId;  // -0x14
    int animationId;               // -0x10
    float animationSpeed;          // -0x0c
    int equipmentData;             // -0x08
};

class EQ_Equipment;   // Mac / PPC parameter type of DoMissileHit
// 0x004f3228
int DoMissileHit(EQPlayer* player_, EQPlayer* target_, EQ_Equipment* itemScratch_, unsigned char attackType)   // 0x004f3228 (was g_0x004f3228 taking Entity* x3 and unsigned char, now the Mac / PPC types)
{
    EQPlayer* player = player_;   // local copies of the parameters (the body reads them)
    EQPlayer* target = target_;
    EQ_Equipment* itemScratch = itemScratch_;
    int caseTmp;
    EQ_PC* charInfo;
    EQ_Equipment* item;
    int skillUsed;
    AnimLocals anim;
    int result;
    EQPlayer* pl;
    int fdw;
    EQ_Equipment* it2;

    if (target == 0 || player == 0 ||
        target->Type > 1 || player->Type > 1 ||
        (charInfo = ((EQ_PC*)player->CharInfo)) == 0) {
        result = 0;
    } else {
        item = itemScratch;
        if (attackType == 0xb)
            player->AimAtTarget(target, 0); // 0x00507f3f

        {
        int dmgParam;
        if (item != 0)
            dmgParam = item->Damage;
        else
            dmgParam = 2;

        if (item != 0 && item->Skill != 9 &&
            (attackType == 0xd || attackType == 0xe) &&
            (item->Skill != 0x16 || item->AttackDelay == 0x1c) &&
            charInfo->SpawnInfo != 0 &&
            charInfo->SpawnInfo->Type == 0) {
            ((void (__cdecl*)(EQ_PC*, EQ_Equipment*, int*, int))EQ_Character_CalculateDamageBonus)(charInfo, item, &dmgParam, attackType);   // 0x004c3cef (called in this file's own 4-argument form)
        }
        {
        unsigned char f9v;
        unsigned char fdb;
        EQ_PC* ci;

        pl = player;

        {
        EQ_Equipment* cA;
        if (item->Skill == 0x16 && pl->Class ==CLASS_BARD) {
            {
                if (item->AttackDelay == 0x1c) {
                    EQ_PC* t = ((EQ_PC*)player->CharInfo);
                    if (t != 0)
                        cA = (EQ_Equipment*)((int)t->Inventory[12] + ((int)&cA - (int)&cA));
                }
            }
        }

        if (item->Skill == 0x16 && pl->Class ==CLASS_BEASTLORD) {
            {
                if (item->AttackDelay == 0x1c) {
                    EQ_PC* t = ((EQ_PC*)player->CharInfo);
                    if (t != 0 && player->Level <= 0x1d)
                        cA = (EQ_Equipment*)t->Inventory[12];
                }
            }
        }

        if (item->Skill == 0x16 && pl->Class ==CLASS_MONK) {
            switch (item->AttackDelay) {
            case 0x15:
                caseTmp = 1;
                break;
            case 0x17:
                caseTmp = 2;
                break;
            case 0x1a:
                caseTmp = 3;
                break;
            case 0x26:
                caseTmp =1;
                break;
            case 0x27:
                caseTmp =2;
                break;
            case 0x1c:
                {
                    EQ_PC* t = ((EQ_PC*)player->CharInfo);
                    if (t != 0 && player->Level <= 0x1d)
                        cA = (EQ_Equipment*)t->Inventory[12];
                }
                break;
            }
        }

        if (item->Skill != 0x16)
            goto L342e;
        f9v = ((EQ_Equipment*)((int)item + ((int)cA - (int)cA)))->AttackDelay;
        }

        {
        EQ_Equipment* cB;
        ci = ((EQ_PC*)player->CharInfo);
        if (f9v != 0xa)
            goto L342e;
        {
            unsigned short prace;
            EQ_Equipment* slotItem = (EQ_Equipment*)((int)ci->Inventory[14] + ((int)&cB - (int)&cB));
            if (ci->Inventory[13] != 0) {
                cB = slotItem;
                if (ci->SpawnInfo != 0 &&
                    ci->SpawnInfo->ActorInfo != 0) {
                    if (ci->GetAbility(0x4f)) // 0x004c3fb0
                        anim.equipmentData = (int)ci->Inventory[13];
                }
            } else {
                cB = slotItem;
            }
            anim.equipmentData = (int)ci->Inventory[13];
            prace = player->Race;
            if (!((prace == f9v || prace == RACE_TROLL || prace == RACE_BARBARIAN) &&
                cB == 0 && prace == (unsigned short)ci->Race))
                goto L342e;
        }
        }

        {
        EQ_Equipment* cX;
        cX = (EQ_Equipment*)((int)ci->Inventory[6] + ((int)&cX - (int)&cX));
L342e:
        fdb = ((EQ_Equipment*)((int)item + ((int)cX - (int)cX)))->Skill;
        }

        {
        EQ_Equipment* cCD;
        if (fdb != 9) {
            if (fdb != 0x16) {
                if ((item->Magic & 1) == 0)
                    charInfo->GetPCSpellAffect(0x75, 0); // 0x004c69fe
            } else {
                if (item->AttackDelay != 8 && item->AttackDelay == 0x47)
                    cCD = (EQ_Equipment*)((int)((EQ_PC*)player->CharInfo)->Inventory[19] + ((int)&cCD - (int)&cCD));
            }
        }

        if (item != 0 && item->Skill != 9 && item->EffectBuffType >= 2 && item->EffectType == 2) {
            if (IsValidSpellIndex(item->SpellId)) {   // 0x004d79ea
                int sidx = item->SpellId;
                if (sidx < 0 || sidx >= 0xfa0)
                    cCD = (EQ_Equipment*)g_pSpellManager->DefaultSpell;
                else
                    cCD = (EQ_Equipment*)g_pSpellManager->Spells[sidx];
            }
        }

        it2 = (EQ_Equipment*)((int)item + ((int)cCD - (int)cCD));
        fdw = it2->Skill;
        }
        }
        if (fdw == 9) {
            skillUsed = 0xe7;
        } else {
            if (fdw == 0x16)
                skillUsed = item->AttackDelay;
            else
                skillUsed = player->SkillUsed(it2->Skill); // 0x0050ba7e
            charInfo->offense((unsigned char)skillUsed); // 0x004b9dda
        }
        }
        int animArg = fdw;
        (((EQ_Character*)player->CharInfo)->*(short (EQ_Character::*)(unsigned char))&EQ_Character::compute_tohit)((unsigned char)skillUsed);   // 0x004b9b96 (re-typed: the caller's unsigned char argument kept)

        anim.playerSpawnId = player->SpawnId;
        anim.animationId = GetAnimNum(skillUsed, animArg, 0, &anim.animationSpeed);   // 0x004f29e9
        if (skillUsed == SKILL_INTIMIDATION && pl->Class ==CLASS_MONK)
            anim.animationId = 0xb;
        else if (attackType == 0xe)
            anim.animationId = 6;
        if (player->Race == RACE_IKSAR) {
            if (anim.animationId == 7)
                anim.animationId = 6;
            else if (anim.animationId == 0x2e && skillUsed == SKILL_DRAGON_PUNCH)
                anim.animationId = 7;
        }

        anim.packet.skill = skillUsed;
        anim.packet.id = target->SpawnId;
        anim.packet.slot = attackType;
        if (attackType != 0xd && attackType != 0xe)
            send_message((int)&g_world, OP_CombatAbility, &anim.packet, sizeof(anim.packet), 1);   // 0x0054e51a

        result = 1;
    }
    return result;
}

