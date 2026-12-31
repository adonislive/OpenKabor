#include "COptionsWnd.h"
// 0x0042b50f COptionsWnd_RedirectDeactivateTo
// Our earlier name: KeyboardPageCancelKeypressAssignment(int), an overload of 0x0042c6a3's name. For the page being left (WndNotification
// 0x0042b2f8) or on Deactivate (0x0042b274) it calls that page's deactivate function: the keyboard page's KeyboardPageDeactivate 0x0042c69b.
// RedirectDeactivateTo(CPageWnd*) is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have no such function.
int COptionsWnd::RedirectDeactivateTo(CPageWnd* page)   // 0x0042b50f
{
    if (page == OptionsKeyboardPage) {
        KeyboardPageDeactivate();   // 0x0042c69b
        return 0;
    }
    return -1;
}
