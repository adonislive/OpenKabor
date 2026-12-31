#include "CChatWindow.h"
#include "CStmlWnd.h"

// 0x00414b17 CChatWindow_PageDown
// Mac's, PPC's and MMOBUGS's list's name (__ZN11CChatWindow8PageDownEv, PageDown__11CChatWindowFv,
// EQClasses.h:1156); ours: ScrollChatWindowDown. It scrolls the output down by its height less 8, the twin of
// PageUp 0x00414ad9. Caller: ExecuteCmd 0x0054050c.


#include "CXWnd.h"


void CChatWindow::PageDown()   // 0x00414b17
{
    CXWnd* wnd = CWChatOutput;
    if (wnd)
    {
        CXRect* pRect = &wnd->GetRelativeRect();
        CWChatOutput->SetVScrollPos(CWChatOutput->VScrollPos - pRect->top + pRect->bottom - 8);
    }
}
