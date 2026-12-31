#include "CXWnd.h"
#include "CChatManager.h"
// 0x004147d3 CChatWindow_OnSetFocus -- CChatWindow vtable slot (.rdata 0x005e4580)
// member function, ECX=this (this=ESI), RET 4 cleans 1 stack arg (unused), returns 0
//   push esi / mov esi,ecx
//   mov ecx,[esi+0x134] / test ecx,ecx / je L1
//   push esi / call 0x41165e        ; CChatManager::SetActiveChatWindow(this)
// L1:
//   push 1 / mov ecx,esi / call 0x573a80   ; CXWnd::BringToFront(1)
//   xor eax,eax / pop esi / ret 4




#include "CChatWindow.h"
// 0x004147d3 (the real virtual, so the vtable slot reaches it)
int CChatWindow::OnSetFocus(CXWnd* p)   // 0x004147d3
{
    CChatManager* mgr = ChatMgr;
    if (mgr) {
        mgr->SetActiveChatWindow((int)this); // 0x0041165e
    }
    BringToFront(1); // 0x00573a80
    return 0;
}
