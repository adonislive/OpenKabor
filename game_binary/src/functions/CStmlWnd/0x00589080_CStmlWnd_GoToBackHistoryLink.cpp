#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)

// 0x00589080 CStmlWnd::GoToBackHistoryLink (Mac, MMOBUGS GoToBackHistoryLink(); was ours, NavigateBackInBrowserHistory): when there is an
// earlier entry (CanGoBackward 0x00589100), steps HistoryIndex back, shows that entry's text (SetSTMLTextWithoutHistory 0x00589010) and
// drops the pending report (its slot 0, with 1)
#include "Interlocked.h"
#pragma optimize("t", on)
struct HistEntry_0x589080 {
    char pad[0x10];
    CXStr text;
};
struct Callback_0x589080 {   // the object at PendingPage (+0x19C), the pending report (see 0x00586bc0): its slot 0 is called with 1 (a deleting dtor)
    virtual void Release(int) = 0;
};
#include "CStmlWnd.h"
#include "ArrayContainer.h"
void CStmlWnd::GoToBackHistoryLink()   // 0x00589080
{
    if (!CanGoBackward()) // 0x00589100
        return;
    int idx = HistoryIndex - 1;
    HistoryIndex = idx;
    HistEntry_0x589080* entry = (HistEntry_0x589080*)(((ArrayContainer*)(&History))->GetHistoryEntryByIndex(idx)); // 0x00589e30
    SetSTMLTextWithoutHistory(*(CXStr*)&(entry->text)); // 0x00589010
    Callback_0x589080* cb = (Callback_0x589080*)PendingPage;
    if (cb) {
        cb->Release(1);
        PendingPage = 0;
    }
}
#pragma optimize("", on)
