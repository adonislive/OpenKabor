#include "EQ_CharSelS.h"

#include "EQ_Requestor2.h"

// 0x00497685 EQ_Requestor2_ProcessButton
// Mac (__ZN13EQ_Requestor213ProcessButtonEss) and PPC (ProcessButton__13EQ_Requestor2Fss) name it as our code does,
// EQ_Requestor2's slot-0 override; the file was ours, CharacterSelector_handleCharacterSelection, on a class we don't have.
void EQ_Requestor2::ProcessButton(short selectionMode, short characterIndex) {   // 0x00497685
    if (MouseDown) {
        if (selectionMode == 0) {
            PressedButton = characterIndex;
        }
    } else {
        if (characterIndex == 0) {
            g_pCharSelS->DeleteRequested = 1;
            Deactivate();   // slot 2
        }
        if (characterIndex == 1) {
            Deactivate();   // slot 2
        }
    }
}
