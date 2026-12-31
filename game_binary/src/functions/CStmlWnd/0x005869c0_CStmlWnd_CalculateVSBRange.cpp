#include "CStmlWnd.h"


// 0x005869c0 CStmlWnd::CalculateVSBRange (MMOBUGS CalculateVSBRange(int); was ours, UpdateVerticalScrollPosition): the vertical scroll range from the content height: when it fits the client clip rect, VScrollPos
// and VScrollMax are 0; else VScrollMax is the overflow and VScrollPos is held to it
#pragma optimize("gty", on)
void CStmlWnd::CalculateVSBRange(int contentHeight)   // 0x005869c0
{
    CXRect rect = GetClientClipRect(); // 0x00574c10
    int bottom = rect.bottom;
    int top = rect.top;
    if (contentHeight < bottom - top) {
        VScrollPos = 0;
        VScrollMax = 0;
        return;
    }
    int sr = top - bottom + contentHeight;
    VScrollMax = sr;
    if (VScrollPos > sr) {
        VScrollPos = sr;
    }
}
#pragma optimize("", on)
