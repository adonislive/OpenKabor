#include "COptionsWnd.h"
// 0x0042c73f COptionsWnd_ColorPageOnProcessFrame
// Our descriptive name: ProcessUserDefinedColorTab. On the color page, OnProcessFrame 0x0042b2a2 (through 0x0042b3e3) calls it; it calls
// SyncColorPage 0x0042a953. ColorPageOnProcessFrame is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have no such function.
int COptionsWnd::ColorPageOnProcessFrame()   // 0x0042c73f
{
    SyncColorPage();   // 0x0042a953
    return 0;
}
