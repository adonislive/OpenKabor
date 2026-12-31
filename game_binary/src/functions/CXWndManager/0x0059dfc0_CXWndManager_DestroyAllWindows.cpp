#include "CXWnd.h"


// 0x0059dfc0 CXWndManager::DestroyAllWindows (Mac, MMOBUGS EQClasses.h:5125 void DestroyAllWindows(); our earlier name: cleanupWindowReferences):
// deletes the window at the front of the list until the list is empty, then clears the count
#pragma optimize("t", on)
#include "CXWndManager.h"
void CXWndManager::DestroyAllWindows() {   // 0x0059dfc0
    while (Windows.count > 0) {
        CXWnd* wnd = Windows[0];
        if (wnd)
            delete wnd;
    }
    if (Windows.data)
        Windows.count = 0;
}
#pragma optimize("", on)
