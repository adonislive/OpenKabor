#include "CConfirmationDialog.h"

// 0x00415b8e CConfirmationDialog_ExpireCurrentDialog
// MMOBUGS's list's name only (EQClasses.h:1313, void ExpireCurrentDialog(void)); ours: CloseDialog. It answers No
// (ProcessNo 0x00416070) unless Category is 0x20, then deactivates the dialog (Deactivate 0x00415b72). Callers:
// Activate 0x00415a80 (a dialog is already up) and Draw 0x00415bad (its Timeout has passed).
// thiscall, callee-saved this=ESI, vtable[0x88]=Deactivate
//
// Assembly:
//   PUSH esi
//   MOV esi, ecx               ; this -> esi
//   CMP [esi + 0x148], 0x20
//   JE  skip
//   PUSH -1
//   CALL CConfirmationDialog::ProcessNo   ; thiscall via ecx still=this
// skip:
//   MOV eax, [esi]
//   MOV ecx, esi
//   CALL [eax + 0x88]          ; virtual Deactivate
//   POP esi
//   RET

void CConfirmationDialog::ExpireCurrentDialog()   // 0x00415b8e
{
    if (Category != 0x20) {
        ProcessNo(-1); // 0x00416070
    }
    Deactivate();   // slot 34
}
