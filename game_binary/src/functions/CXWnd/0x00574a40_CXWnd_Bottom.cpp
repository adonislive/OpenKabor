#include "CXWnd.h"
#include "CXPoint.h"

// 0x00574a40 CXWnd::Bottom -- Mac Bottom(): moves the window to x 0, flush with the screen bottom. Was the stand-in stub_cxw7::g_0x00574a40.

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

struct CXPoint_7 { int x, y; };
struct CXRect_7 { int left, top, right, bottom; };

#pragma optimize("ty", on)
void CXWnd::Bottom()   // 0x00574a40
{
    CXPoint_7 pt;
    pt.x = 0;
    int screenBottom = (*g_ppCXWndManager)->ScreenHeight;   // 0x00809c34
    CXRect_7* r = (CXRect_7*)&GetScreenRect(); // 0x005751c0
    pt.y = r->top - r->bottom + screenBottom;
    Move(*(CXPoint*)&pt); // 0x00573560
}
#pragma optimize("", on)
