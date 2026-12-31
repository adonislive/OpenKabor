// 0x005756c0 CXWnd_SetNextSibPointer -- shared CXWnd.h
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

void CXWnd::SetNextSibPointer(CXWnd* p) {   // 0x005756c0
    HasSiblings = 1;
    NextSiblingWnd = p;
}
