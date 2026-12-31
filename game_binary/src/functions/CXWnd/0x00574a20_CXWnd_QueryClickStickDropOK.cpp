
// 0x00574a20 CXWnd::QueryClickStickDropOK (Zeal's vtable slot 32, MMOBUGS, Mac QueryClickStickDropOK(CClickStickInfo*) const): the
// parent's answer (slot 32); false without a parent

#pragma optimize("t", on)



#include "CXWnd.h"
// 0x00574a20
bool CXWnd::QueryClickStickDropOK(CClickStickInfo* info) const   // CXWnd vtable 0x005eaa94 slot 32 (0x00574a20)
{
    if (ParentWnd) {
        return ParentWnd->QueryClickStickDropOK(info);
    }
    return 0;
}
