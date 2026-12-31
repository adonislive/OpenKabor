
// 0x0041165e CChatManager_SetActiveChatWindow
// Mac's, PPC's and MMOBUGS's list's name (__ZN12CChatManager19SetActiveChatWindowEP11CChatWindow,
// SetActiveChatWindow__12CChatManagerFP11CChatWindow, EQClasses.h:1137); ours: SetActiveChatChannel. It stores the
// window's index in ActiveChatWnd. Callers: CChatWindow::OnSetFocus 0x004147d3 and CChatWindow::OnProcessFrame
// 0x004147f5.
// thiscall, 1 stack param


#include "CChatManager.h"
void CChatManager::SetActiveChatWindow(int channelId)   // 0x0041165e
{
    for (int i = 0; i < ChatWindowCount; i++) {
        if (ChatWindows[i] == (CChatWindow*)channelId) {
            ActiveChatWnd = i;
            return;
        }
    }
}
