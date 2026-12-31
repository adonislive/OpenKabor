// 0x005c3d30 CIMECandidateList::UpdateListWindowSelection (our name): gets the IME's candidate list (GetIMECandidateList 0x005c3da0),
// fills the window from it (PopulateListWindow 0x005c3df0), sizes and places the window for one page (repositionImeCandidateList
// 0x005c4000), selects the candidate within the page (CListWnd::SetCurSel 0x00579af0) and frees the list (operator delete 0x005c63b3);
// returns 1 when there is no candidate list, else 0

#include "CListWnd.h"
#pragma optimize("t", on)
#include "CIMECandidateList.h"
#include <windows.h>
#include <imm.h>   // CANDIDATELIST, the list ImmGetCandidateListW fills
int CIMECandidateList::UpdateListWindowSelection()   // 0x005c3d30
{
    CANDIDATELIST* data = (CANDIDATELIST*)GetIMECandidateList();   // 0x005c3da0
    if (data) {
        unsigned int sel = data->dwSelection % data->dwPageSize;
        PopulateListWindow(data); // 0x005c3df0
        repositionImeCandidateList(data->dwPageSize); // 0x005c4000
        ListWnd->SetCurSel(sel); // 0x00579af0
        ::operator delete(data);  // 0x005c63b3
        return 0;
    }
    return 1;
}
#pragma optimize("", on)
