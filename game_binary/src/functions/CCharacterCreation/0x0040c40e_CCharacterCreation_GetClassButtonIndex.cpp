
// 0x0040c40e CCharacterCreation_GetClassButtonIndex
// MMOBUGS's list's name only (EQClasses.h:1060, int GetClassButtonIndex(int)); ours: GetClassIndexByID. The index
// of a class id among the 15 class buttons (ClassIds), 0 if none. Caller: UpdateScreenZeroButtons 0x0040c21a.

#include "CCharacterCreation.h"
int CCharacterCreation::GetClassButtonIndex(int classID)   // 0x0040c40e
{
    for (int i = 0; i < 15; i++) {
        if (ClassIds[i] == classID)
            return i;
    }
    return 0;
}
