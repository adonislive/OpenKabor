
// 0x0040f4ef CCharacterSelect_NumberOfCharacters
// Mac's, PPC's and MMOBUGS's list's name (__ZN16CCharacterSelect18NumberOfCharactersEv,
// NumberOfCharacters__16CCharacterSelectFv, EQClasses.h:1086); ours: CountAvailableCharacters. It counts the 8 slots
// that aren't empty (IsEmptyCharacterSlot 0x0040f4c6). Callers: CEverQuest::DoCharacterSelection 0x0053b9cf and
// CEverQuest::StartNetworkGame 0x0053cad1. The old UI's EQ_CharSelS::CountAvailableCharacters 0x00448b0f is
// another function.
// thiscall, no stack params, plain RET



#include "CCharacterSelect.h"
int CCharacterSelect::NumberOfCharacters()   // 0x0040f4ef
{
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (!IsEmptyCharacterSlot(i))   // 0x0040f4c6
            count++;
    }
    return count;
}
