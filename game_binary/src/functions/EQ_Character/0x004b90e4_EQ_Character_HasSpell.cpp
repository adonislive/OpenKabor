// 0x004b90e4 EQ_Character_HasSpell
#include "EQ_Character.h"
int EQ_Character::HasSpell(short spellId)
{
    int i;
    for (i = 0; i < 256; i++) {
        if (SpellBook[i] == spellId)
            return 1;
    }
    return 0;
}
