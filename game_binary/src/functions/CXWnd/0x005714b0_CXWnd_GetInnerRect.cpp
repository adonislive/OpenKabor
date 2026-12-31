#include "CXWnd.h"

// 0x005714b0 CXWnd::GetInnerRect -- Mac / PPC GetInnerRect() const; out pointer per eqgame.exe.
// The screen rect, shrunk by the border frame if any. Was the stand-in stub_gir::g_0x005714b0.
#include "CTAFrameDraw.h"   // GetInnerRect 0x005a59a0
#pragma optimize("t", on)
CXRect CXWnd::GetInnerRect() const   // 0x005714b0
{
    CXRect screenRect = GetScreenRect(); // 0x005751c0
    const CTAFrameDraw* frame = GetBorderFrame(); // 0x00575020
    if (frame) {
        CXRect* result = &frame->GetInnerRect(screenRect); // 0x005a59a0
        screenRect = *result;
    }
    return screenRect;
}
#pragma optimize("", on)
