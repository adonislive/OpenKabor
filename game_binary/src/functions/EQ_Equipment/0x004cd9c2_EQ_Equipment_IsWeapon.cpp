
// 0x004cd9c2 EQ_Equipment_IsWeapon
#include "EQ_Equipment.h"

int EQ_Equipment::IsWeapon()   // 0x004cd9c2
{
    char itemType = Skill;
    if (itemType == 0x1b || itemType == 0x1c || itemType == 0x2b || itemType == 0x2c)
        return 0;
    return Damage != 0;
}
