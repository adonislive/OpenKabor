// 0x004b9450 EQ_Character_Cur_Mana - real C++
// Note: must use default /O1 optimization (no pragma "t") — generates AND [mem],0 and JMP shared exit

extern "C" { void Max_Mana(); }
#include "EQ_Character.h"
short EQ_Character::Cur_Mana() {
    short maxMana = Max_Mana();
    short curMana = Mana;
    if (curMana > maxMana) {
        Mana = maxMana;
    } else if (curMana < 0) {
        Mana = 0;
    }
    return Mana;
}
