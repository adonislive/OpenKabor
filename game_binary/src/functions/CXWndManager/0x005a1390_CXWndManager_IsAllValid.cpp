
#pragma pack(push, 1)

#include "CXWnd.h"

#pragma pack(pop)

// 0x005a1390 CXWndManager::IsAllValid (Mac, MMOBUGS EQClasses.h:5075 bool IsAllValid()): 1 while every window's IsValid (CXWnd's 0x004022fa) is 1 (it stops at the first 0)
#pragma optimize("t", on)
#include "CXWndManager.h"
bool CXWndManager::IsAllValid() {   // 0x005a1390
    int i = 0;
    bool result = true;
    int count = Windows.count;
    while (i < count) {
        if (!result) break;
        CXWnd* wnd = Windows[i];
        result &= wnd->IsValid();
        count = Windows.count;
        i++;
    }
    return result;
}
#pragma optimize("", on)
