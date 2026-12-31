#include "EQPlayer.h"

// 0x0040f4b0 CCharacterSelect_IsValidCharacterSelected
#include "CCharacterSelect.h"
int CCharacterSelect::IsValidCharacterSelected()   // 0x0040f4b0
{
    if (SelectIndex >= 0 && SelectIndex < 8)
        return 1;
    return 0;
}
