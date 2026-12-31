
// 0x0041140c CChatManager_ClearChannelMap
#include "CChatManager.h"
void CChatManager::ClearChannelMap(int idx)   // 0x0041140c
{ if (idx >= 0 && idx < 0x29) { ChannelMapWnd[idx] = ChatWindows[0]; } }
