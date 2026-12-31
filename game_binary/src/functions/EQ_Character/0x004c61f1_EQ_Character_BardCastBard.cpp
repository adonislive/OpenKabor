// 0x004c61f1 EQ_Character_BardCastBard
#include "EQ_Character.h"
#include "EQ_Spell.h"
int EQ_Character::BardCastBard(EQ_Spell* spell, int effectType)
{
    if (spell && effectType == 8) {
        unsigned char val = spell->ClassLevel[8];
        if (val > 0 && val < 0xff)
            return 1;
    }
    return 0;
}
