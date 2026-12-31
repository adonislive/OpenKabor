#include "COptionsWnd.h"
// 0x0042b4e8 COptionsWnd_RedirectHandleKeyboardMsgTo
// Our earlier name: HandleTabPageKeyboardMessage. It passes a key to the given page's handler (the keyboard page's
// KeyboardPageHandleKeyboardMsg 0x0042c4fb). RedirectHandleKeyboardMsgTo is MMOBUGS's name (EQClasses.cpp, which gives (CPageWnd*, unsigned,
// unsigned, bool)); the last argument stays int: HandleKeyboardMsg 0x0042b36d passes the bool's full dword.
int COptionsWnd::RedirectHandleKeyboardMsgTo(CPageWnd* page, unsigned int keyCode, unsigned int keyState, int arg4)   // 0x0042b4e8
{
    if (page == OptionsKeyboardPage) {
        KeyboardPageHandleKeyboardMsg(keyCode, keyState, arg4); // 0x0042c4fb
        return 0;
    }
    return -1;
}
