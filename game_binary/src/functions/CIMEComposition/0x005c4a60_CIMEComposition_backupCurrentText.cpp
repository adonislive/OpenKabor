#include "CEditWnd.h"
#include "CIMEComposition.h"

// 0x005c4a60 CIMEComposition::backupCurrentText() (MMOBUGS EQClasses.h:2351; our earlier name: updateEditTextFromIME): saves the
// edit window's caret (Caret_Start) into CursorPos and its text (CEditWnd::GetWindowTextA 0x005a3df0, a virtual) into Text

#pragma optimize("t", on)

#include "CXStr.h"



// Source shape (measured): the caret read into a local (f) before it is stored; without the local the store, the vtable read and
// the text temporary's address come in another order.
void CIMEComposition::backupCurrentText()   // 0x005c4a60
{
    CEditWnd* wnd = EditWnd;
    if (wnd) {
        int f = wnd->Caret_Start;
        CursorPos = f;
        Text = wnd->GetWindowTextA();   // CEditWnd vtable slot 69
    }
}
#pragma optimize("", on)
