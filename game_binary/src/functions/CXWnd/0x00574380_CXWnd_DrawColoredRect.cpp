// 0x00574380 CXWnd::DrawColoredRect -- Mac static DrawColoredRect(CXRect, unsigned long, CXRect): fills rect clipped to clip through
// 0x00435804 and returns its result. Was the C-name stand-in g_0x00574380 returning void.
#include "CXWnd.h"

struct CXRect_drc { int left, top, right, bottom; };
int __cdecl CXWnd_DrawColoredRect(int x, int y, int width, int height, int colorIndex);   // definer's C++ declaration (was extern "C" int __cdecl (CXRect_drc, unsigned long)) // 0x00435804

#pragma optimize("t", on)
int CXWnd::DrawColoredRect(CXRect rect, unsigned long color, CXRect clip)   // 0x00574380
{
    CXRect_drc out;
    out.left = -1;
    out.top = -1;
    out.right = -1;
    out.bottom = -1;
    if (rect.right >= clip.left && rect.left <= clip.right) {
        if (!(rect.top > clip.bottom || rect.bottom < clip.top)) {
            out.left = rect.left; if (rect.left <= clip.left) out.left = clip.left;
            out.top = rect.top; if (rect.top <= clip.top) out.top = clip.top;
            out.right = rect.right; if (rect.right >= clip.right) out.right = clip.right;
            out.bottom = clip.bottom; if (rect.bottom < clip.bottom) out.bottom = rect.bottom;
        }
    }
    return ((int (__cdecl*)(CXRect_drc, unsigned long))CXWnd_DrawColoredRect)(out, color);   // 0x00435804 (called in this file's own by-value rect form)
}
#pragma optimize("", on)
