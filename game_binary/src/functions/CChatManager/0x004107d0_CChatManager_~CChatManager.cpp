#include "CContextMenuManager.h"

// 0x004107d0 CChatManager_~CChatManager
// The destructor: Mac (__ZN12CChatManagerD1Ev), PPC (__dt__12CChatManagerFv) and MMOBUGS's list (EQClasses.h:1119);
// none has CleanupChatWindows. Ours: CleanupChatWindows, which an inline destructor called (the old label said
// CChatWindow). It deletes every chat window (and removes its context menu), then clears the count, the channel
// map and the active window. Caller: CDisplay::CleanGameUI 0x004a6ebc (delete chat).

#include "CChatWindow.h"


#include "CChatManager.h"
CChatManager::~CChatManager()   // 0x004107d0
{
    for (int i = 0; i < ChatWindowCount; i++) {
        if (ChatWindows[i]) {
            int menuId = ChatWindows[i]->ContextMenu;
            if (menuId != -1) g_pContextMenuManager->RemoveMenu(menuId, 1); // 0x00417e1b
            delete ChatWindows[i];
            ChatWindows[i] = 0;
        }
    }
    ChatWindowCount = 0; for(int j=0;j<41;j++) ChannelMapWnd[j]=0; ActiveChatWnd=0;
}
