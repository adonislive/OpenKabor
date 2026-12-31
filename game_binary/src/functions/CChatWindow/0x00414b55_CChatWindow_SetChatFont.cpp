#include "CChatWindow.h"

// 0x00414b55 CChatWindow_SetChatFont
// SEH __EH_prolog frame, CXStr local initialized via IncrementAndAssignReference,
// passed by value to SetSTMLText. Cache field_e8 in local before vcall to
// force MOV-into-reg vs PUSH-from-memory peephole.

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CStmlWnd.h"

#include "CXStr.h"




void CChatWindow::SetChatFont(int fontSize)   // 0x00414b55
{
    FontSizeMember = fontSize;
    if (CWChatOutput) {
        CXStr scratch = CWChatOutput->GetSTMLText();   // 0x00414cad (the by-value CXStr result, built in scratch)

        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        CTextureFont** fontRes;   // the manager's font fontSize (Fonts[fontSize], inlined: past the ends, the first)
        if (fontSize < mgr->Fonts.count && fontSize >= 0 && mgr->Fonts.data != 0) {
            fontRes = mgr->Fonts.data + fontSize;
        } else {
            fontRes = mgr->Fonts.data;
        }
        CWChatOutput->FontPointer = *fontRes;
        CWChatOutput->SetSTMLText(scratch, 1, 0); // 0x00588e50
        CWChatOutput->ForceParseNow();   // 0x005869b0
        int arg = CWChatOutput->VScrollMax;  // cache in register
        CWChatOutput->SetVScrollPos(arg);
    }
}
