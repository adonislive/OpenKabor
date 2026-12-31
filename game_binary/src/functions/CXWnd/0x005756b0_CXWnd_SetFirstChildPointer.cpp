// 0x005756b0 CXWnd_SetFirstChildPointer -- shared CXWnd.h
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

void CXWnd::SetFirstChildPointer(CXWnd* p) {   // 0x005756b0
    HasChildren = 1;
    FirstChildWnd = p;
}
