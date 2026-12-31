#include "EQGfx_Dx8.h"   // t3dFloatSqrt
#include "CDisplay.h"
// 0x004b1ed3 CDisplay_TrueDistance
#pragma optimize("y", off)
// 0x004b1ed3
float CDisplay::TrueDistance(float y1, float x1, float z1, float y2, float x2, float z2, float zScale) {
    float yDiff = y1 - y2;
    float xDiff = x1 - x2;
    if (zScale == 0.0f) {
        return t3dFloatSqrt(xDiff * xDiff + yDiff * yDiff);   // 0x007f999c
    } else {
        float zDiffScaled = (z1 - z2) / zScale;
        return t3dFloatSqrt(xDiff * xDiff + yDiff * yDiff + zDiffScaled * zDiffScaled);   // 0x007f999c
    }
}
#pragma optimize("y", on)
