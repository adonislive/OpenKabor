// 0x005a7210 CSliderWnd::HandleKeyboardMsg (Mac, MMOBUGS EQClasses.h:4071; CSliderWnd vtable 0x005eb670 slot 26): returns 0.
// CXWnd::RequestDockInfo 0x005a7210 (CXWnd vtable 0x005eaa94 slot 49) is the same code, folded here (compiler_generated.txt), and is
// defined first
#pragma optimize("t", on)

#include "CXWnd.h"
int CXWnd::RequestDockInfo(int mode, CXWnd* wnd, CXRect* rect)   // CXWnd vtable 0x005eaa94 slot 49 (0x005a7210)
{
    return 0;
}

#include "CSliderWnd.h"
int CSliderWnd::HandleKeyboardMsg(unsigned int k, unsigned int f, bool d)   // 0x005a7210; CSliderWnd vtable 0x005eb670 slot 26: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}
