
// 0x005c3d80 CIMECandidateList::hideIMECompositionWindow (our name): hides the list window when there is one (CXWnd::Show 0x00572310)
// and clears the composition it was shown for (+0x0C); returns 0
#include "CListWnd.h"
#include "CLabel.h"

#include "CIMECandidateList.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CIMECandidateList::hideIMECompositionWindow()   // 0x005c3d80
{
    if (ListWnd != 0) {
        ListWnd->Show(0, 1); // 0x00572310
    }
    Composition = 0;
    return 0;
}
// CIMEStatusBar::hide (MMOBUGS EQClasses.h:2390): the same code, which the link folds here; enableIme 0x005a8b80 calls it -- fold line
#include "CIMEStatusBar.h"
int CIMEStatusBar::hide()   // 0x005c3d80
{
    if (StatusLabel != 0) {
        StatusLabel->Show(0, 1); // 0x00572310
    }
    Composition = 0;
    return 0;
}
