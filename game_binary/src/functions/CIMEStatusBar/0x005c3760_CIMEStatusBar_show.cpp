#include "CLabel.h"
#include "CIMEStatusBar.h"
#include "CIMEManager.h"
// 0x005c3760 CIMEStatusBar::show (MMOBUGS EQClasses.h:2391): keeps the composition it is given (+0x0C); the first time, makes the
// status label (new CLabel, CLabel::CLabel 0x005a80c0) with the WDT_Inner template (CSidlManager::FindDrawTemplate 0x0059b360), its
// style, white text, centered (CLabel::SetAlignCenter 0x005a8330); then updates it (update 0x005c3880) and shows it (CXWnd::Show
// 0x00572310); returns 1 when given no composition or the input language has no status bar (not 3, 5 or 6), else 0

#include "CXWnd.h"
#include "CSidlManager.h"

#include "CXStr.h"





// Link-steering item, not recovered source: an unreferenced function ahead of the real one, so the real one is not first in its
// object (first, VC6 does not merge its /Ot SEH tail as eqgame has it).
extern "C" int g_ctx_pad_CIMEStatusBar_show(int a, int b) { return a * b + 1; }   // 0x005c3760; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#pragma optimize("t", on)

// 0x005c3760 CIMEStatusBar::show
int CIMEStatusBar::show(const CIMEComposition* composition)   // 0x005c3760
{
    if (composition == 0) return 1;

    int state = Manager->getInputLanguage(); // 0x005a8d30
    if (state != 6 && state != 5 && state != 3) return 1;

    Composition = composition;

    if (StatusLabel == 0) {
        StatusLabel = new CLabel(0, 0, CXRect(0, 0, 0, 0), 0);   // 0x005a80c0

        CXWndDrawTemplate* tmpl = g_pSidlManager->FindDrawTemplate(CXStr("WDT_Inner"));  // 0x00809dbc; 0x0059b360
        StatusLabel->SetDrawTemplate(tmpl);   // CXWnd::SetDrawTemplate 0x0040236a (virtual)

        StatusLabel->WindowStyleFlags |= 0x40;
        StatusLabel->WindowStyleFlags &= ~0x400;
        StatusLabel->TextColor = -1;
        StatusLabel->SetAlignCenter(1);   // 0x005a8330
    }

    update(); // 0x005c3880
    StatusLabel->Show(1, 1); // 0x00572310
    return 0;
}

#pragma optimize("", on)
