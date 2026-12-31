#include "CGaugeWnd.h"

extern const float g_0x005e5ba4;   // 0.001f at 0x005e5ba4 (data placement: eqgame reads this one; the literal is 0x005e3c94)
// 0x005c1f70 CGaugeWnd::CalcFillRect (MMOBUGS EQClasses.h:1955): the rect, or for a gauge with EQType > 0 its left part (right = left
// + width * 0.001 * percentage + 1, the fill bar), written to the result rect, which it returns
// Left on purpose (measured): the result rect is a pointer parameter; on MMOBUGS's type (CXRect (CXRect*, int) const), with
// Draw 0x005c2080's calls writing the result into their rects, the build reads 0 of 4




#pragma optimize("t", on)
int* CGaugeWnd::CalcFillRect(int* destRect, int* sourceRect, int percentage)
{
    if (EQType > 0) {
        CXRect r = *(CXRect*)sourceRect;
        int width = r.right - r.left;
        float w = (float)width;
        w *= g_0x005e5ba4;
        w *= percentage;
        r.right = (int)w + r.left + 1;
        *(CXRect*)destRect = r;
        return destRect;
    }
    *(CXRect*)destRect = *(CXRect*)sourceRect;
    return destRect;
}
#pragma optimize("", on)
