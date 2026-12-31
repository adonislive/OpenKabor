#include "CCharacterCreation.h"
#include "EQ_PC.h"

// 0x0040c654 CCharacterCreation_SelectedClassButton
// MMOBUGS's list's name only (EQClasses.h:1070, void SelectedClassButton(int)); ours: SetClassAndUpdateUI. It
// sets the class from class button n (ClassIds), then calls InitNewPC 0x0040bc96, UpdatePlayerFromNewPC 0x0040c19f
// and IsLackingExpansion 0x0040c42c (0, 1). Caller: WndNotification 0x0040b46f.



void CCharacterCreation::SelectedClassButton(int classIndex)
{
    ((EQ_PC*)(void*)NewPC)->Class = (char)ClassIds[classIndex];
    InitNewPC(); // 0x0040bc96
    UpdatePlayerFromNewPC(); // 0x0040c19f
    IsLackingExpansion(0, 1); // 0x0040c42c
}
