
// 0x0041168b CChatManager_SetLockedActiveChatWindow
// thiscall, 1 stack param


#include "CChatManager.h"
void CChatManager::SetLockedActiveChatWindow(int param)   // 0x0041168b
{
    for (int i = 0; i < ChatWindowCount; i++) {
        if (ChatWindows[i] == (CChatWindow*)param) {
            AlwaysChatHereIndex = i;
            return;
        }
    }
}
