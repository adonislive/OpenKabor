#include "EQ_Equipment.h"
// 0x004b9483 EQ_Character_Max_Mana - real C++

#pragma optimize("", on)

#include "EQPlayer.h"

#include "EQ_Character.h"
// 0x004b9483

short EQ_Character::Max_Mana()
{
    EQ_Character* self = this;
    int classId = ((unsigned char)self->Class);
    int level = ((unsigned char)self->Level);
    short result;
    int count;
    EQ_Item** slot;
    short total = 0;

    if (classId <= 9) {
        if (classId == CLASS_ROGUE) goto ret0;
        if (classId == CLASS_WARRIOR) goto ret0;
        if (classId <= 2) goto LAB_loop;
        if (classId <= 5) goto leveladj;
        if (classId == CLASS_MONK) goto ret0;
        goto LAB_loop;
    } else {
        switch (classId) {
        case CLASS_BEASTLORD: goto leveladj;
        case CLASS_BANKER: goto ret0;
        case CLASS_MERCHANT: goto ret0;
        default: goto LAB_loop;
        }
    }

leveladj:
    if ((int)(level - 8) > 0)
        goto LAB_loop;
    level = 0;
    goto LAB_loop;

ret0:
    return 0;

LAB_loop:
    count = 0x14;
    slot = &self->Inventory[1];
    do {
        EQ_Equipment* equip = (EQ_Equipment*)*slot;
        if (equip != 0 && equip->Type == 0) {
            if ((char)equip->RecSkill == 0 && (char)equip->RecLevel == 0) {
                result = equip->Mana;
            } else {
                int entity = ((int)self->SpawnInfo);
                if (entity == 0)
                    goto next;
                unsigned char sk = ((EQPlayer*)entity)->SkillUsed((char)equip->Skill); // 0x0050ba7e
                result = self->AntiTwinkAdj((EQ_Equipment*)((void*)equip), (int)equip->Mana, sk);
            }
            total += result;
        }
    next:
        slot++;
    } while (--count != 0);

    unsigned char levelOverride = (unsigned char)self->Unknown0DF0[0];
    if (levelOverride != 0 && levelOverride > level) {
        int e = ((int)self->SpawnInfo);
        if (e != 0 && ((EQPlayer*)e)->Type == 1)
            level = levelOverride;
    }

    unsigned char cls = ((unsigned char)self->Class);
    short rawCall;
    if (cls < 2 || (cls > 4 && cls != CLASS_DRUID && cls != CLASS_SHAMAN && cls != CLASS_BEASTLORD))
        rawCall = ((short)(self)->Int());
    else
        rawCall = ((short)(self)->Wis());

    int mana = level * 0xf;
    int stat = rawCall;
    if (stat > 200)
        stat = (stat - 200) / 2 + 200;
    if (stat - 100 > 0)
        stat = stat + (stat - 100) * 3 / 2;

    mana = mana + (short)mana * stat / 200;

    int td = *(int*)&total;
    int sa = (self->*(int (EQ_Character::*)(int, int, int))&EQ_Character::TotalSpellAffects)(0x61, 1, 0);   // 0x004c6b6d (definer: short (char, char, short*))
    if ((short)sa > 500)
        sa = 500;

    mana += sa + td;
    int rv;
    if ((short)mana < 0)
        rv = 0;
    else
        rv = mana;
    return rv;
}
