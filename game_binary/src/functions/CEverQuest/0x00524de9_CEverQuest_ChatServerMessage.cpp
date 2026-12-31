// thiscall: if bJoinedChannel, send message then give time
// ============================================================================
// 0x00524de9 CEverQuest::ChatServerMessage
#include "CEverQuest.h"
#include "ChannelServerApi.h"
void CEverQuest::ChatServerMessage(char* msg)   // 0x00524de9
{
    if (ChatServerApi) {
        ChatServerApi->SendMessageA(msg); // 0x0049c658
        ChatServerApi->GiveTime(); // 0x0049ccb0
    }
}
