
// 0x00411638 CChatManager_ClearChannelMaps
// Zeal's name at this address (chatfilter.cpp:37, :576, ClearChannelMaps(ChatWnd*)); Mac
// (__ZN12CChatManager16ClearChannelMapsEP11CChatWindow), PPC and MMOBUGS's list too. Ours: UpdateChannelReferences.
// Unless the window is the main one (ChatWindows[0]), every channel mapped to it goes back to the main window.
// Caller: CChatWindow::Deactivate 0x00413b17.
// thiscall, 1 stack param


#include "CChatManager.h"
void CChatManager::ClearChannelMaps(int oldChannelId)   // 0x00411638
{
    if (oldChannelId == (int)ChatWindows[0]) return;
    for (int i = 0; i < 41; i++) {
        if ((int)ChannelMapWnd[i] == oldChannelId) {
            ChannelMapWnd[i] = ChatWindows[0];
        }
    }
}
