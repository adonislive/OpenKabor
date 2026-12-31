#include "CXWnd.h"


// 0x005a0c70 CXWndManager::CleanupWindows (MMOBUGS EQClasses.h:5124 void CleanupWindows(); our earlier name: ProcessWindowDestructionTimers):
// counts the frames of each window marked for deletion (CXWnd's Unknown070 / Unknown074) and deletes the first that has waited more
// than 5
#pragma optimize("t", on)
#include "CXWndManager.h"
void CXWndManager::CleanupWindows() {   // 0x005a0c70
    int i = 0;
    if (Windows.count <= 0)
        return;
    do {
        CXWnd* wnd = Windows[i];
        if (wnd->Unknown070) {
            if (wnd->Unknown074 > 5) {
                if (wnd)
                    delete wnd;
                return;
            }
            wnd->Unknown074++;
        }
        i++;
    } while (i < Windows.count);
}
#pragma optimize("", on)
