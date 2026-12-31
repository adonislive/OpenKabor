// 0x004b9606 EQ_Character_IsMage
#include "EQ_Character.h"
int EQ_Character::IsMage()
{
    if (Class >= CLASS_NECROMANCER && Class <= CLASS_ENCHANTER)
        return 1;
    return 0;
}
