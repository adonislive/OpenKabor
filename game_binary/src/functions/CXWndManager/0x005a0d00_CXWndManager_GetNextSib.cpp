#include "CXWnd.h"


// 0x005a0d00 CXWndManager::GetNextSib (Mac, MMOBUGS EQClasses.h:5086 CXWnd* GetNextSib(const CXWnd*) const; our earlier name: GetNextSibling):
// the next window after it in the list with the same parent
#pragma optimize("t", on)
#include "CXWndManager.h"
CXWnd* CXWndManager::GetNextSib(const CXWnd* target) const {   // 0x005a0d00
    int parent = (int)(target)->ParentWnd;
    int count = Windows.count;
    char found = 0;
    for (int i = 0; i < count; i++) {
        CXWnd* wnd = Windows[i];
        if (wnd == target) {
            found = 1;
        } else if (found) {
            if ((int)wnd->ParentWnd == parent)
                return wnd;
        }
    }
    return 0;
}
#pragma optimize("", on)
