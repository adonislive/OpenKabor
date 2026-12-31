
// 0x005749d0 CXWnd::QueryDropOK (Zeal's vtable slot 29, MMOBUGS, Mac QueryDropOK(SDragDropInfo*) const): the parent's answer
// (slot 29); false without a parent

#pragma optimize("t", on)



#include "CXWnd.h"
// 0x005749d0
bool CXWnd::QueryDropOK(SDragDropInfo* info) const   // CXWnd vtable 0x005eaa94 slot 29 (0x005749d0)
{
    if (ParentWnd) {
        return ParentWnd->QueryDropOK(info);
    }
    return 0;
}
