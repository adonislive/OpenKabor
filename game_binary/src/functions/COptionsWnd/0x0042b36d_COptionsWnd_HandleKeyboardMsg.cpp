#include "CTabWnd.h"
// 0x0042b36d COptionsWnd_HandleKeyboardMsg
#include "COptionsWnd.h"
int COptionsWnd::HandleKeyboardMsg(unsigned int keyCode, unsigned int keyState, bool arg3) {   // 0x0042b36d
    if (OptionsSubwindows) {
        CPageWnd* page = OptionsSubwindows->GetCurrentPage(); // 0x00593760
        RedirectHandleKeyboardMsgTo(page, keyCode, keyState, *(int*)&arg3);   // the stand-in passed the full dword
    }
    return 0;
}
