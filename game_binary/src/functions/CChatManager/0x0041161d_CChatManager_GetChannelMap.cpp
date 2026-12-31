
// 0x0041161d CChatManager_GetChannelMap

#include "CChatManager.h"
CChatWindow* CChatManager::GetChannelMap(int index)   // 0x0041161d (CChatWindow*: MMOBUGS's list and Zeal; ours was int)
{
    if (index >= 0 && index < 0x29)
        return ChannelMapWnd[index];
    return 0;
}
