#include "CGaugeWnd.h"

// 0x005c1ff0 CGaugeWnd::CalcLinesFillRect (MMOBUGS EQClasses.h:1956): the rect, or for a gauge with EQType > 0 its left part (right =
// left + width * 0.005 * ((value - 1) % 200), the lines-fill bar, no + 1), written to the result rect, which it returns
// Left on purpose (measured): the result rect is a pointer parameter; on MMOBUGS's type (CXRect (CXRect*, int) const), with
// Draw 0x005c2080's calls writing the result into their rects, the build reads 0 of 4




#pragma optimize("t", on)
int* CGaugeWnd::CalcLinesFillRect(int* destRect, int* sourceRect, int arg3)
{
    if (EQType > 0) {
        CXRect r = *(CXRect*)sourceRect;
        int width = r.right - r.left;
        int rem = (arg3 - 1) % 200;
        float w = (float)width;
        w *= 0.005f;
        w *= rem;
        r.right = (int)w + r.left;
        *(CXRect*)destRect = r;
        return destRect;
    }
    *(CXRect*)destRect = *(CXRect*)sourceRect;
    return destRect;
}
#pragma optimize("", on)
