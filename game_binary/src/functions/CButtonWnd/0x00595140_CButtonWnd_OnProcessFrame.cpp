#include "CButtonWnd.h"

// 0x00595140 CButtonWnd::OnProcessFrame: CXWnd::OnProcessFrame 0x00573490, then Highlighted = IsMouseOver; returns 0, or -1 when the base fails


#pragma optimize("t", on)
int CButtonWnd::OnProcessFrame()   // 0x00595140
{
    int ret = -1;
    if (CXWnd::OnProcessFrame() >= 0) {   // 0x00573490 (was the stand-in ((PWF_t_v*)this)->g_0x00573490())
        Highlighted = IsMouseOver;
        ret = 0;
    }
    return ret;
}
#pragma optimize("", on)
