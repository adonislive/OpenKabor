
// 0x004b7a1a AltAdvManager_CalculateInstrumentMasteryMod
// MMOBUGS's list (the second, one argument), Mac (__ZN13AltAdvManager29CalculateInstrumentMasteryModEP5EQ_PC) and PPC name it;
// ours had the two names swapped (this was CalculateSingingMasteryMod, now 0x004b79ab's). It returns a flat 2, 4 or 6 by AA
// 0x5A's rank. Caller: CalculateBardSongMod 0x004c589a.
// Thiscall with 1 stack arg (character). Calls character->GetAbility(0x5a), returns mod value.
// Uses PUSH imm8/POP for small constants (VC6 /O1 optimization)

#include "EQ_Character.h"

#include "AltAdvManager.h"
int AltAdvManager::CalculateInstrumentMasteryMod(EQ_Character* character)   // 0x004b7a1a
{
    int result = 0;
    int ability = character->GetAbility(0x5a); // 0x004c3fb0
    if (ability != 0) {
        if (ability == 1) result = 2;
        else if (ability == 2) result = 4;
        else if (ability == 3) result = 6;
    }
    return result;
}
