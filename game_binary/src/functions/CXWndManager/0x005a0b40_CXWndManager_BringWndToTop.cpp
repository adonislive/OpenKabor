// 0x005a0b40 CXWndManager::BringWndToTop (Mac, MMOBUGS EQClasses.h:5122 void BringWndToTop(CXWnd*, bool)): invalidates FindWnd 0x005a0530's
// cache, takes the window off the list and adds it back at the top of its layer (AddWnd 0x0059e410) and calls its
// OnBroughtToTop (CXWnd's 0x005a7400); with the flag, does the same for each open, untiled parent


#include "CXWnd.h"

#include "CXWndManager.h"

#pragma optimize("t", on)
void CXWndManager::BringWndToTop(CXWnd* pWnd, bool bShowChildren)   // 0x005a0b40
{
    CheckInvalidateLastFoundWnd();   // 0x0059e6d0
    if (pWnd) {
        for (int i = 0; i < Windows.count; i++) {
            if (Windows[i] == pWnd) {
                if (i >= 0) {
                    int n = Windows.GetCount();
                    if (i < n && Windows.data) {
                        if (i < n - 1) {
                            do {
                                CXWnd** p = Windows.data;
                                i++;
                                p[i - 1] = p[i];
                            } while (i < Windows.count - 1);
                        }
                        Windows.count--;
                    }
                }
                AddWnd(pWnd);   // 0x0059e410
                pWnd->OnBroughtToTop();
                break;
            }
        }
        if (bShowChildren) {
            CXWnd* c = pWnd->ParentWnd;
            while (c) {
                if (!c->IsOpen)
                    break;
                if (c->IsTiled)
                    break;
                BringWndToTop(c, 1);
                c = c->ParentWnd;
            }
        }
    }
}
#pragma optimize("", on)
