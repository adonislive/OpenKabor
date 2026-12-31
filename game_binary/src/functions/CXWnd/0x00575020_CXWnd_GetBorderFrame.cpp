#include "CXWndDrawTemplate.h"
// 0x00575020 CXWnd_GetBorderFrame -- shared CXWnd.h; the flags test reads one byte (as the original file)
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00575020
const CTAFrameDraw* CXWnd::GetBorderFrame() const {   // 0x00575020 (PPC GetBorderFrame() const; MMOBUGS const CTAFrameDraw*)
    if ((WindowStyleFlags & 0x40) && DrawTemplate)
        return &DrawTemplate->Border;
    return 0;
}
