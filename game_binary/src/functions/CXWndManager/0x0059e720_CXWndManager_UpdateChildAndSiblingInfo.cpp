
#pragma pack(push, 1)

#include "CXWnd.h"


#pragma pack(pop)

// 0x0059e720 CXWndManager::UpdateChildAndSiblingInfo (Mac, MMOBUGS EQClasses.h:5133 void UpdateChildAndSiblingInfo(), eqgame.h:605 0x59E720;
// our earlier name: UpdateWindowManagerHierarchy): gives each window its first child (GetFirstChildWnd 0x005a0cc0) and next sibling
// (GetNextSib 0x005a0d00)
#pragma optimize("t", on)
#include "CXWndManager.h"
void CXWndManager::UpdateChildAndSiblingInfo() {   // 0x0059e720
    int count = Windows.count;
    for (int i = 0; i < count; i++) {
        CXWnd* wnd = (CXWnd*)Windows[i];
        if (wnd) {
            CXWnd* firstChild = GetFirstChildWnd(wnd);   // 0x005a0cc0
            wnd->SetFirstChildPointer(firstChild); // 0x005756b0
            CXWnd* nextSib = GetNextSib(wnd);   // 0x005a0d00
            wnd->SetNextSibPointer(nextSib); // 0x005756c0
        }
    }
}
#pragma optimize("", on)
