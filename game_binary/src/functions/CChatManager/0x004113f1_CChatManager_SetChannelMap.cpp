
// 0x004113f1 CChatManager_SetChannelMap
#include "CChatManager.h"
void CChatManager::SetChannelMap(int idx, int val)   // 0x004113f1
{ if (idx >= 0 && idx < 0x29) { ChannelMapWnd[idx] = (CChatWindow*)val; } }
