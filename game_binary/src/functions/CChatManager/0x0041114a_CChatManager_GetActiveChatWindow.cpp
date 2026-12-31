
// 0x0041114a CChatManager_GetActiveChatWindow
#include "CChatManager.h"
int* CChatManager::GetActiveChatWindow()   // 0x0041114a
{
    int idx = AlwaysChatHereIndex;
    if (idx == -1) idx = ActiveChatWnd;
    return (int*)ChatWindows[idx];
}
