#include "CChatManager.h"

// 0x00413b17 CChatWindow_Deactivate



#include "CChatWindow.h"
void CChatWindow::Deactivate()   // 0x00413b17
{
    if (IsMainWindow != 0) return;

    CChatManager* m = ChatMgr;
    if (m != 0) {
        m->ClearChannelMaps((int)(this)); // 0x00411638
        ChatMgr->ActiveChatWnd = 0;
        ChatMgr->FreeChatWindow((int)(this)); // 0x0041110c
    }

    if (this != 0) {
        delete (this);
    }
}
