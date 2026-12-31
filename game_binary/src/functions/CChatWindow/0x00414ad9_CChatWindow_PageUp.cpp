#include "CChatWindow.h"
#include "CStmlWnd.h"

// 0x00414ad9 CChatWindow_PageUp
// Mac's, PPC's and MMOBUGS's list's name (__ZN11CChatWindow6PageUpEv, PageUp__11CChatWindowFv, EQClasses.h:1157);
// ours: ScrollChatWindowUp. It scrolls the output up by its height less 8. Caller: ExecuteCmd 0x0054050c.
#include "CXWnd.h"


void CChatWindow::PageUp()   // 0x00414ad9
{
    if (CWChatOutput != 0)
    {
        CXRect* r = &CWChatOutput->GetRelativeRect();
        CWChatOutput->SetVScrollPos(CWChatOutput->VScrollPos - r->bottom + 8 + r->top);
    }
}
