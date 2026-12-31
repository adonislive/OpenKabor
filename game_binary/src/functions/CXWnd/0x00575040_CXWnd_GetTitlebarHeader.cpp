#include "CXWndDrawTemplate.h"
// 0x00575040 CXWnd::GetTitlebarHeader -- shared CXWnd.h; the flags test reads one byte (as the original file)
#include "CXWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00575040
const CTAFrameDraw* CXWnd::GetTitlebarHeader() const {   // 0x00575040 (MMOBUGS const CTAFrameDraw* GetTitlebarHeader() const)
    if ((WindowStyleFlags & 4) && DrawTemplate)
        return &DrawTemplate->Titlebar;
    return 0;
}
