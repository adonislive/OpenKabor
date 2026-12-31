
// 0x005749f0 CXWnd::OnClickStick (Zeal's vtable slot 30, MMOBUGS, Mac OnClickStick(CClickStickInfo*, unsigned int, bool)): passes it
// up to the parent (slot 30); 0 without a parent

#pragma optimize("t", on)



#include "CXWnd.h"
// 0x005749f0
int CXWnd::OnClickStick(CClickStickInfo* info, unsigned int flags, bool b)   // CXWnd vtable 0x005eaa94 slot 30 (0x005749f0)
{
    if (ParentWnd) {
        return ParentWnd->OnClickStick(info, flags, b);
    }
    return 0;
}
