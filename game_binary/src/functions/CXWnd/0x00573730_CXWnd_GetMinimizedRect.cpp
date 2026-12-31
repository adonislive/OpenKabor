
// 0x00573730 CXWnd::GetMinimizedRect (Zeal's vtable slot 10, MMOBUGS, Mac GetMinimizedRect() const): the screen rect's top left
// with the window's minimum size (GetMinSize 0x00573d50, slot 55) as its width and height

#include "CXWnd.h"
#pragma optimize("gty", on)

struct CXRect_ct { int left, top, right, bottom; };
struct CXSize_ct { int cx, cy; };


// 0x00573730
CXRect CXWnd::GetMinimizedRect() const {   // 0x00573730 (was CXRect_ct* CXWnd_ct::g_0x00573730(CXRect_ct* out), the same hidden-pointer return)
    CXRect_ct* p = (CXRect_ct*)&GetScreenRect(); // 0x005751c0
    int left = p->left;
    int top = p->top;

    CXSize_ct size;
    // Source shape: the size is read through a volatile pointer, which keeps the original's order (each load before its add)
    volatile CXSize_ct* s = (volatile CXSize_ct*)(CXSize_ct*)GetMinSize((CXSize*)&size)   /* slot 55, 0x00573d50 */;
    int right = s->cx + left;
    int bottom = s->cy + top;

    return CXRect(left, top, right, bottom);   // into the hidden result
}
#pragma optimize("", on)
