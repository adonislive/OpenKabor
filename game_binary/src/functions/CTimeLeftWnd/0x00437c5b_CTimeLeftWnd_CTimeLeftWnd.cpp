
#include "CDisplay.h"
#include "CTimeLeftWnd.h"


#include "CXWndManager.h"

#include "CXWnd.h"
// 0x00437c5b
CTimeLeftWnd::CTimeLeftWnd(CXWnd* parent, long seconds)   // 0x00437c5b, CLabel ctor 0x005a80c0
    : CLabel(parent, 0, CXRect(0, 0, 0x280, 0x1e0), 0)   // 0x005a80c0
{
    Active &= 0;

    StartTime = g_pDisplay->GameTimeMs;
    EndTime = seconds * 1000 + g_pDisplay->GameTimeMs;

    FontPointer = g_pCXWndManager->Fonts[6];   // 0x00809db4; the manager's font 6 (as GetFont 0x00538eaa, inlined)

    ((CXWnd*)(this))->SetZLayer(0x3e7); // 0x00575690
}
