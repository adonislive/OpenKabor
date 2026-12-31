#include "CStmlWnd.h"


// 0x00586a20 CStmlWnd::CalculateHSBRange (MMOBUGS CalculateHSBRange(int); was ours, UpdateHorizontalScrollPosition): the horizontal scroll range from the content width: when it fits the client clip rect, HScrollPos
// and HScrollMax are 0; else HScrollMax is the overflow and HScrollPos is held to it
#pragma optimize("gty", on)
void CStmlWnd::CalculateHSBRange(int contentWidth)   // 0x00586a20
{
    CXRect rect = GetClientClipRect(); // 0x00574c10
    int right = rect.right;
    int left = rect.left;
    if (contentWidth < right - left) {
        HScrollPos = 0;
        HScrollMax = 0;
        return;
    }
    int sr = left - right + contentWidth;
    HScrollMax = sr;
    if (HScrollPos > sr) {
        HScrollPos = sr;
    }
}
#pragma optimize("", on)
