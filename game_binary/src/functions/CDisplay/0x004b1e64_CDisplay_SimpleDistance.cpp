#include "CDisplay.h"
// 0x004b1e64 CDisplay_SimpleDistance
#pragma optimize("y", off)
// 0x004b1e64
float CDisplay::SimpleDistance(float x1, float y1, float z1, float x2, float y2, float z2, float zScale) {
    float xDiff = x1 - x2;
    float axDiff = (xDiff < 0.0f) ? -xDiff : xDiff;
    float yDiff = y1 - y2;
    float ayDiff = (yDiff < 0.0f) ? -yDiff : yDiff;
    float azDiff = 0.0f;
    if (zScale != 0.0f) {
        float zDiff = z1 - z2;
        azDiff = (zDiff < 0.0f) ? -zDiff : zDiff;
        if (zScale != 1.0f) {   // 0x005e780c
            azDiff = azDiff / zScale;
        }
    }
    return azDiff + ayDiff + axDiff;
}
#pragma optimize("y", on)
