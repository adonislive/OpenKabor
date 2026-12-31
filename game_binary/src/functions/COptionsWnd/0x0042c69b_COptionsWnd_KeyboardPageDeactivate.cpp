#include "COptionsWnd.h"
// 0x0042c69b COptionsWnd_KeyboardPageDeactivate
// Our earlier name: CancelKeyboardAssignment. When the keyboard page is left it cancels a key assignment in progress
// (KeyboardPageCancelKeypressAssignment 0x0042c6a3). KeyboardPageDeactivate is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have
// no such function.
int COptionsWnd::KeyboardPageDeactivate()   // 0x0042c69b
{
    KeyboardPageCancelKeypressAssignment();   // 0x0042c6a3
    return 0;
}
