
#pragma pack(push, 1)

#include "CXWnd.h"


#pragma pack(pop)

// 0x005a0d90 CXWndManager::IsWindowActive (Mac, MMOBUGS EQClasses.h:5076 bool IsWindowActive(const CXWnd*) const): 1 when the modal window
// (ModalWnd) is the window or one of its parents, up to the first with style 0x4000
#pragma optimize("t", on)
#include "CXWndManager.h"
bool CXWndManager::IsWindowActive(const CXWnd* wnd) const {   // 0x005a0d90
    if (!wnd)
        return 0;
    CXWnd* active = ModalWnd;
    while (wnd) {
        if (active == wnd)
            return 1;
        if (wnd->WindowStyleFlags & 0x4000)
            return 0;
        wnd = (CXWnd*)wnd->ParentWnd;
    }
    return 0;
}
#pragma optimize("", on)
