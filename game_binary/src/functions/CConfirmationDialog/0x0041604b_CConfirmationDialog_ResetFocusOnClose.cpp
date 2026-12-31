// 0x0041604b CConfirmationDialog_ResetFocusOnClose
// MMOBUGS's list's name only (EQClasses.h:1315, void ResetFocusOnClose(void)); ours: SetFocus, which hid
// CXWnd::SetFocus 0x00572290 inside the class. It gives the focus back to FocusWnd, the window that had it when
// Activate 0x00415a80 ran.
// if (this->focusWnd) { if (IsType(focusWnd, 2)) CXWnd::SetFocus(focusWnd); }
// was filed / labelled as CXWnd_SetFocus with a local class CXWnd, which duplicated
// CXWnd::SetFocus's symbol (0x00572290); its callers are ProcessYes 0x00415c27 and ProcessNo 0x00416070.
#include "CXWnd.h"
#include "CConfirmationDialog.h"
void CConfirmationDialog::ResetFocusOnClose()   // 0x0041604b
{   // 0x0041604b
    if (FocusWnd) {
        if (FocusWnd->IsType(2)) { // 0x00571300
            FocusWnd->SetFocus();   // 0x00572290
        }
    }
}
