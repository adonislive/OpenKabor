#include "CChatManager.h"
// 0x004147f5 CChatWindow_OnProcessFrame -- CChatWindow vtable slot (.rdata 0x005e4588)
// member function, ECX=this (this=ESI), RET 0 (no stack args), void
//   cmp byte[0x79856c],0 / push esi / mov esi,ecx / jne ELSE
//   THEN: m_chatMgr(0x134) && m_chatMgr->GetActiveChatWindow()==this &&
//         m_chatInput(0x138) && !m_chatInput->HasFocus()  -> InChatMode = 1
//   ELSE: m_chatInput && m_chatInput->HasFocus() ->
//         { if (m_chatMgr) m_chatMgr->SetActiveChatWindow(this); InChatMode = 0; }   (SetActiveChatWindow 0x0041165e)
//   TAIL: if (m_chatOutput(0x13c) && m_chatOutput->HasFocus()) this->SetFocus();
//         this->OnProcessFrame();

extern "C" char g_0x0079856c;   // InChatMode (byte)

#include "CXWnd.h"


#include "CChatWindow.h"
#include "CEditWnd.h"
#include "CStmlWnd.h"
// 0x004147f5 (the real virtual, so the vtable slot reaches it)
int CChatWindow::OnProcessFrame()   // 0x004147f5
{
    CChatWindow* const self = this;
    if (g_0x0079856c == 0) {
        if (self->ChatMgr && self->ChatMgr->GetActiveChatWindow() == (void*)this && // 0x0041114a
            self->CWChatInput && !self->CWChatInput->HasFocus()) {
            g_0x0079856c = 1;
        }
    } else {
        if (self->CWChatInput && self->CWChatInput->HasFocus()) {
            if (self->ChatMgr) {
                self->ChatMgr->SetActiveChatWindow((int)this); // 0x0041165e
            }
            g_0x0079856c = 0;
        }
    }
    if (self->CWChatOutput && self->CWChatOutput->HasFocus()) {
        SetFocus(); // 0x00572290
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CXWnd_f::g_0x00573490())
}
