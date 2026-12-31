
// 0x00524b16 CEverQuest::CshOnPlayerLeaving
// Mac __ZN10CEverQuest18CshOnPlayerLeavingEPciS0_, PPC CshOnPlayerLeaving__10CEverQuestFPciPc: the ChannelServerHandler callback
// our vtable's slot 4 is. Ours was ChatServerNotificationAdd_Leave.
#include "CEverQuest.h"

// 0x00524b16
void CEverQuest::CshOnPlayerLeaving(char* senderName, int channelId, char* message)   // vtable slot 4; 0x00524b16
{
    this->ChatServerNotificationAdd(0, senderName, message, channelId); // 0x0052498e
}
