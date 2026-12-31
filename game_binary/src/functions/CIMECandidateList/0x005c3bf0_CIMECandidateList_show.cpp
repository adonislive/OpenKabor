#include "CIMECandidateList.h"
// 0x005c3bf0 CIMECandidateList::show (MMOBUGS EQClasses.h:2323): keeps the composition it is given (+0x0C); the first time, makes the
// list window (new CListWnd, CListWnd::CListWnd 0x00578a60, 0xc8 wide) with the WDT_Inner template (CSidlManager::FindDrawTemplate
// 0x0059b360), its style, colors (CListWnd::SetColors 0x0057c7b0) and one column (CListWnd::AddColumn 0x00579ff0), disabled; then
// fills it (UpdateListWindowSelection 0x005c3d30) and shows it (CXWnd::Show 0x00572310); returns 1 when given no composition, else 0

extern "C" int g_0x0062ffe0;       // "" (empty string)

#include "CXStr.h"
#include "CListWnd.h"

#include "CSidlManager.h"


// Link-steering item, not recovered source: an unreferenced function ahead of the real one, so the real one is not first in its
// object (first, VC6 does not merge its /Ot SEH tail as eqgame has it), as in CIMEStatusBar::show 0x005c3760.
extern "C" int g_ctx_pad_CIMECandidateList_show(int a, int b) { return a * b + 1; }   // 0x005c3bf0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#pragma optimize("t", on)

int CIMECandidateList::show(const CIMEComposition* composition)   // 0x005c3bf0
{
    if (composition == 0)
        return 1;

    Composition = composition;

    if (ListWnd == 0) {
        ListWnd = new CListWnd(0, 0, CXRect(0, 0, 0xc8, 0));   // CListWnd::CListWnd 0x00578a60

        ListWnd->SetDrawTemplate(g_pSidlManager->FindDrawTemplate(CXStr("WDT_Inner"))); // CXWnd::SetDrawTemplate 0x0040236a (virtual); 0x00809dbc; 0x0059b360; 0x0062c380

        ListWnd->WindowStyleFlags |= 0x10040;
        ListWnd->WindowStyleFlags &= 0xffdffbff;
        ListWnd->SetColors(-1, 0xffffff00, 0xff808080);   // 0x0057c7b0

        ListWnd->AddColumn(CXStr((const char*)&g_0x0062ffe0), 100, 0, 3);   // CListWnd::AddColumn 0x00579ff0

        ListWnd->IsEnabled = 0;
    }

    UpdateListWindowSelection(); // 0x005c3d30
    ListWnd->Show(1, 1);   // 0x00572310
    return 0;
}

#pragma optimize("", on)
