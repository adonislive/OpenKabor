#include "CCharacterCreation.h"
#include "CButtonWnd.h"

// 0x0040bc96 CCharacterCreation_InitNewPC
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:1065, void InitNewPC(void)); ours: UpdateDeitySelectionButtons.
// By elimination: the one no-parameter name all three have that no other function of ours takes. It resets the
// new character after a race or class change: InitStats 0x0040bb75; the deity, reset to the first one that
// EQ_Character::CanWorship 0x004bc786 allows (SetNewPCDeityFromBtnIndex 0x0040bf14); InitStartingCities 0x0040bd23;
// UpdateScreenZeroButtons 0x0040c21a. Callers: RandomizeCharacter 0x0040b976, SelectedClassButton 0x0040c654.

#include "EQ_PC.h"


void CCharacterCreation::InitNewPC()   // 0x0040bc96
{
    int zero = 0;
    InitStats(zero); // 0x0040bb75
    int deityIndex = 0;
    NewPC->Deity = (short)zero;
    do {
        CButtonWnd* btn = DeityButton[deityIndex];
        if (btn != (CButtonWnd*)zero) {
            btn->SetCheck(zero); // 0x00595790
            char canWorship = ((EQ_Character*)(NewPC))->CanWorship(-1, -1, deityIndex); // 0x004bc786
            if (canWorship) {
                if (NewPC->Deity == (short)zero) {
                    SetNewPCDeityFromBtnIndex(deityIndex); // 0x0040bf14
                    DeityButton[deityIndex]->SetCheck(1); // 0x00595790
                }
                DeityButton[deityIndex]->IsEnabled = 1;
            } else {
                DeityButton[deityIndex]->IsEnabled = (char)zero;
            }
        }
        deityIndex++;
    } while (deityIndex < 17);
    InitStartingCities(); // 0x0040bd23
    UpdateScreenZeroButtons(zero); // 0x0040c21a
}
