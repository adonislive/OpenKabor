#include "CXWndManager.h"
// 0x00437a4a CTextEntryWnd_Deactivate
// Mac (__ZN13CTextEntryWnd10DeactivateEv), PPC (Deactivate__13CTextEntryWndFv) and MMOBUGS's list (EQClasses.h:4479)
// name it as our code does; the label was ours, HideTextEntryWindow (it hides the window and gives focus back).
#include "CTextEntryWnd.h"

#include "CXWnd.h"
// 0x00437a4a
void CTextEntryWnd::Deactivate()   // 0x00437a4a, vtable slot 34
{
    Activated = 0;
    CXWnd* f = g_pCXWndManager->GetFocusWnd(); // 0x00809db4; 0x005a07c0
    if (f == (CXWnd*)Entry) {
        ((CXWnd*)(((CTextEntryWnd*)NotifyWnd)))->SetFocus(); // 0x00572290
    }
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
}
