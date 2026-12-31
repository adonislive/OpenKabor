// 0x004c469e EQ_Character_GetBuffSourceID
#include "EQ_Character.h"
// 0x004c469e
short EQ_Character::GetBuffSourceID(short buffSlot)
{
    if (buffSlot >= 30)
        return 0;
    return BuffCasterId[buffSlot];
}
