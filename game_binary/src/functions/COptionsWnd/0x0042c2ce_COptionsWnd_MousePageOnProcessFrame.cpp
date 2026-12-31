#include "COptionsWnd.h"
// 0x0042c2ce COptionsWnd_MousePageOnProcessFrame
// Our descriptive name: InitializeKeyboardTab. On the mouse page, OnProcessFrame 0x0042b2a2 (through 0x0042b3e3) calls it; it calls
// SyncMousePage 0x0042a82e. MousePageOnProcessFrame is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have no such function.
int COptionsWnd::MousePageOnProcessFrame()   // 0x0042c2ce
{
    SyncMousePage();   // 0x0042a82e
    return 0;
}
