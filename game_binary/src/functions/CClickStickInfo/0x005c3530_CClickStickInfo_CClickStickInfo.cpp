#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005c3530 CClickStickInfo::CClickStickInfo (MMOBUGS EQClasses.h:1205, Mac): builds the click-and-stick record CXWndManager keeps at +0x90 (ClickStickInfo):
// no source or target window, the rect's four points and +0x1C at -1, StickData 0; vtable 0x005ebe24

#include "CXWndManager.h"   // CClickStickInfo (0x005ebe24)

// 0x005c3530
CClickStickInfo::CClickStickInfo()   // the compiler stores the vtable (0x005ebe24) after the rect member
    : Points(0, 0, 0, 0)
{
    SourceWnd = 0;
    TargetWnd = 0;
    Points.left = -1;
    Points.top = -1;
    Points.right = -1;
    Points.bottom = -1;
    Unknown01C = -1;
    StickData = 0;
}
