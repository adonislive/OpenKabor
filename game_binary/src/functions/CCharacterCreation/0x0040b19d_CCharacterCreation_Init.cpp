// 0x0040b19d CCharacterCreation_Init
// PPC's and MMOBUGS's list's name (EQClasses.h:1064, void Init(void)); ours: InitializeCharacterCreation. It resets
// the screen state (ReturnToCharSelect, CurrentScreen, Rotate and its button, the points, the name approval, the
// name) and points StatPtrs at the new character's base stats.
// Callers: the constructor 0x0040ab77 and Activate 0x0040b240.


#include "EQ_PC.h"


#include "CButtonWnd.h"
#include "CCharacterCreation.h"
void CCharacterCreation::Init()   // 0x0040b19d
{
    int zero = 0;
    ReturnToCharSelect = zero;
    CurrentScreen = zero;
    Rotate = 1;
    if ((void*)RotateButton != (void*)zero) {
        ((CButtonWnd*)(((CButtonWnd*)(void*)RotateButton)))->SetCheck(1); // 0x00595790
    }
    AvailablePoints = zero;
    WaitingForNameApproval = zero;
    NewPC->Name[0] = (char)zero;
    EQ_PC* pc = NewPC;
    Unknown3D0 = (char)zero;
    StatPtrs[0] = &pc->BaseSTR;
    StatPtrs[1] = &pc->BaseSTA;
    StatPtrs[2] = &pc->BaseAGI;
    StatPtrs[3] = &pc->BaseDEX;
    StatPtrs[4] = &pc->BaseWIS;
    StatPtrs[5] = &pc->BaseINT;
    StatPtrs[6] = &pc->BaseCHA;
}
