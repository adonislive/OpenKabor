// 0x005749a0 CXWnd::OnDragDrop (Zeal's vtable slot 27, MMOBUGS, Mac OnDragDrop(SDragDropInfo*)): passes it up to the parent
// (slot 27); 0 without a parent
#pragma optimize("gty", on)
#include "CXWnd.h"
// 0x005749a0
int CXWnd::OnDragDrop(SDragDropInfo* info) {   // CXWnd vtable 0x005eaa94 slot 27 (0x005749a0)
    if (ParentWnd) return ParentWnd->OnDragDrop(info);   // slot 27
    return 0;
}
#pragma optimize("s", on)
