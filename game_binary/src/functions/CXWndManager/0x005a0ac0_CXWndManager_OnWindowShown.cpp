
#pragma pack(push, 1)

#include "CXWnd.h"


#pragma pack(pop)

// 0x005a0ac0 CXWndManager::OnWindowShown (Mac, MMOBUGS EQClasses.h:5127 void OnWindowShown(CXWnd*, bool)): when a window is hidden (the
// flag 0) clears the focus if it is in the window (ClrFocus 0x005722c0), the hovered window if it is in it (the mouse moves to
// -1000, -1000), and lowers the active count; then invalidates FindWnd 0x005a0530's cache
#pragma optimize("t", on)
#include "CXWndManager.h"
// Left on purpose (measured): the flag is char, not Mac / MMOBUGS's bool: with bool, CXWnd::Show 0x00572310, which passes its own char show, compiles to other bytes (the same 0x80)
void CXWndManager::OnWindowShown(CXWnd* wnd, char param2) {   // 0x005a0ac0
    if (!param2) {
        CXWnd* fc = GetFocusWnd();   // 0x005a07c0
        CXWnd* walk = fc;
        while (walk) {
            if (wnd == walk) {
                fc->ClrFocus(); // 0x005722c0
                break;
            }
            walk = (CXWnd*)walk->ParentWnd;
        }
        CXWnd* last = Hovered;
        while (last) {
            if (wnd == last) {
                Hovered = 0;
                AbsMouse.x = (int)0xFFFFFC18;
                AbsMouse.y = (int)0xFFFFFC18;
                break;
            }
            last = (CXWnd*)last->ParentWnd;
        }
        if (ActiveWnd == wnd) {
            int n = --ActiveWndCount;
            if (n <= 0)
                ActiveWnd = 0;
        }
    }
    CheckInvalidateLastFoundWnd();   // 0x0059e6d0
}
#pragma optimize("", on)
