// 0x00414aa9 CChatWindow::GetInputText -- PPC GetInputText(), returns CXStr by value:
// the input box's text (this+0x138, the window CChatWindow::GetInputWnd 0x00414ce4 returns; CEditWnd::GetWindowTextA
// 0x005a3df0 is its vtable slot 69), else this window's own text (CXWnd::GetWindowTextA 0x004082f6). EBP frame.
// Was CChatWindow_3_t::g_0x00414aa9(void*) with the hidden return pointer written by hand.
#include "CChatWindow.h"
#include "CEditWnd.h"

#pragma optimize("y", off)
CXStr CChatWindow::GetInputText()   // 0x00414aa9
{
    CEditWnd* input = CWChatInput;
    if (input != 0)
        return input->GetWindowTextA();   // slot 69
    return GetWindowTextA(); // 0x004082f6
}
#pragma optimize("", on)
