#include "EQ_Item.h"
#include "EQ_Character.h"
// 0x004f0db4 CanItemEquipInSlot  __cdecl, EBP frame, 1 stack local
// Mac's and PPC's name is CheckLoc(EQ_PC*, long, short, EQ_Item*); ours stays, since CheckLoc is cryptic: it says whether the item may go in inventory slot slotId.

#include "EQ_Equipment.h"
#include "EQ_PC.h"



// 0x004f0db4
int CanItemEquipInSlot(EQ_PC* CharInfo, long itemEquipableSlots, short slotId, EQ_Item* itemPtr)   // 0x004f0db4 (was g_0x004f0db4; Mac's and PPC's CheckLoc is noted at :4)
{
    int canEquip = 0;
    int equipMask;
    EQ_Equipment* db0;
    EQ_Equipment* dac;
    unsigned char itemType;
    char primaryItemType;

    if (CharInfo == 0)
        return 0;
    equipMask = 1 << slotId;
    if (slotId >= 0x16 && slotId <= 0x1d)
        return 1;
    if (itemPtr->Type == 1)
        return 0;
    if (itemPtr->Type == 2)
        return 0;
    if (slotId == 0xb) {
        itemType = ((EQ_Equipment*)itemPtr)->Skill;
        if (itemType != 0x1b && itemType != 0x1c) {
            if (((EQ_Equipment*)itemPtr)->Range <= 0)
                goto slots_test;
            return 1;
        }
        return 0;
    }
    else if (slotId == 0x15) {
        itemType = ((EQ_Equipment*)itemPtr)->Skill;
        if (itemType == 0x13)
            return 1;
        if (itemType == 0x1b)
            return 1;
        if (itemType == 0x1c)
            return 1;
    }

slots_test:
    if ((itemEquipableSlots & equipMask) == 0)
        goto ret_local;
    canEquip = 1;
    if (slotId == 0xd) {
        db0 = (EQ_Equipment*)(CharInfo->Inventory[14]);
        if (db0 == 0)
            goto ret_local;
        itemType = ((EQ_Equipment*)itemPtr)->Skill;
        if (itemType != 1 && itemType != 4 && itemType != 0x23) {
            itemType = db0->Skill;
            if (itemType < 0x17)
                goto ret_local;
            if (itemType > 0x1a)
                goto ret_local;
            goto setz_e;
        }
        canEquip = 0;
    }
    if (slotId != 0xe)
        goto ret_local;
    itemType = ((EQ_Equipment*)itemPtr)->Skill;
    if (itemType != 1 && itemType != 4 && itemType != 0x23 &&
        (((EQ_Equipment*)itemPtr)->IsWeapon() == 0 ||   /* IsWeapon 0x004cd9c2 */ (short)(CharInfo)->HasSkill(SKILL_DUAL_WIELD) != 0)) { // 0x004b9f08
        dac = (EQ_Equipment*)(CharInfo->Inventory[13]);
        if (dac == 0)
            goto ret_local;
        itemType = ((EQ_Equipment*)itemPtr)->Skill;
        if ((itemType < 0x17 || itemType > 0x1a) &&
            (primaryItemType = (char)dac->Skill) != 1 &&
            primaryItemType != 4 && primaryItemType != 0x23)
            goto ret_local;
    }
setz_e:
    canEquip = 0;
ret_local:
    return canEquip;
}
