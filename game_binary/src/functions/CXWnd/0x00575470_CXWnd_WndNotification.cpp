
#include "CSidlScreenWnd.h"
#pragma optimize("t", on)
// 0x00575470 CXWnd::WndNotification (vtable slot 33; Mac / MMOBUGS (CXWnd*, unsigned int, void*)): the parent's, else 0.
int CXWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data) {   // 0x00575470 (virtual slot 33; CXWnd vtable 0x005eaa94)
    if (ParentWnd) return ParentWnd->WndNotification(sender, msg, data);
    return 0;
}
