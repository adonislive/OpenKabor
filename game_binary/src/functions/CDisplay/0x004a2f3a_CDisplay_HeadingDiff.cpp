#include "CDisplay.h"
// 0x004a2f3a CDisplay_HeadingDiff
#pragma optimize("y", off)
// 0x004a2f3a
float CDisplay::HeadingDiff(float heading1, float heading2, float* pDifference) {
    float maxH, minH;
    if (heading1 > heading2) {
        maxH = heading1;
        minH = heading2;
    } else {
        maxH = heading2;
        minH = heading1;
    }
    float diff = maxH - minH;
    if (diff > 256.0f) {   // 0x005e84dc
        diff -= 512.0f;   // 0x005e84f8
        if (pDifference) *pDifference = diff;
        diff = -diff;
    } else {
        if (pDifference) *pDifference = diff;
    }
    return diff;
}
#pragma optimize("y", on)

