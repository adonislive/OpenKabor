// 0x00575690 CXWnd_SetZLayer
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CXWnd::SetZLayer(int z) {   // 0x00575690
    ZLayer = z;
    BringToFront(0); // 0x00573a80
}
