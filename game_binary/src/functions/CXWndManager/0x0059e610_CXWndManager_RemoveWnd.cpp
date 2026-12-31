// 0x0059e610 CXWndManager::RemoveWnd (Mac, MMOBUGS EQClasses.h:5109 int RemoveWnd(CXWnd*), eqgame.h:259 0x59E610): clears every manager
// pointer to the window (the focus, with its OnKillFocus, CXWnd's 0x00402317; the hovered, last-click, active and modal windows),
// invalidates FindWnd 0x005a0530's cache and takes it off the list; 0
#pragma pack(push, 1)

#include "CXWnd.h"



#pragma pack(pop)

#pragma optimize("t", on)
#include "CXWndManager.h"
int CXWndManager::RemoveWnd(CXWnd* pWnd) {   // 0x0059e610
    if (FocusWnd == pWnd) {
        FocusWnd->OnKillFocus(0);
        FocusWnd = 0;
    }
    if ((*(CXWnd**)&Hovered) == pWnd) (*(CXWnd**)&Hovered) = 0;
    if ((*(CXWnd**)&LastClickWnd) == pWnd) (*(CXWnd**)&LastClickWnd) = 0;
    if ((*(CXWnd**)&Unknown02C) == pWnd) (*(CXWnd**)&Unknown02C) = 0;
    if (ActiveWnd == pWnd) ActiveWnd = 0;
    if ((*(CXWnd**)&ModalWnd) == pWnd) (*(CXWnd**)&ModalWnd) = 0;
    CheckInvalidateLastFoundWnd();   // 0x0059e6d0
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
            break;
        }
    }
    return 0;
}
#pragma optimize("", on)
