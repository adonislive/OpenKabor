// 0x004cb0d4 EQ_Character_RemovePCAffect
#include "EQ_Character.h"
// 0x004cb0d4
void EQ_Character::RemovePCAffect(int buffSlot)
{
    RemovePCAffectex((_GAMEBUFFINFO*)buffSlot, 1);
}
