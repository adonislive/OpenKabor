
// 0x00524b00 CEverQuest::CshOnPlayerEntering
// Mac __ZN10CEverQuest19CshOnPlayerEnteringEPciS0_, PPC CshOnPlayerEntering__10CEverQuestFPciPc: the ChannelServerHandler callback
// our vtable's slot 3 is, as its other slots are named. Ours was ChatServerNotificationAdd_Join.
#include "CEverQuest.h"

// 0x00524b00
void CEverQuest::CshOnPlayerEntering(char* senderName, int channelId, char* message)   // vtable slot 3; 0x00524b00
{
    this->ChatServerNotificationAdd(1, senderName, message, channelId); // 0x0052498e
}
