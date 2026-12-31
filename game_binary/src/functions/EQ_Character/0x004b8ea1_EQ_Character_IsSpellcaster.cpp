// 0x004b8ea1 EQ_Character_IsSpellcaster - real C++
// Key: explicit if/return 0 for each non-caster class, return 1 at end — avoids SETNZ

#include "EQ_Character.h"
int EQ_Character::IsSpellcaster() {
    char c = Class;
    if (c == CLASS_WARRIOR) return 0;
    if (c == CLASS_MONK) return 0;
    if (c == CLASS_ROGUE) return 0;
    return 1;
}
