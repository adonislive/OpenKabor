
// 0x00524e0e CEverQuest::ChatServerDisconnect
// Mac __ZN10CEverQuest20ChatServerDisconnectEv, PPC ChatServerDisconnect__10CEverQuestFv. Ours was Deactivate. Its writes are
// duplicated in both branches.


#include "CEverQuest.h"
#include "ChannelServerApi.h"   // data close-out: the dtor on the header class (0x0049c593)
void CEverQuest::ChatServerDisconnect()   // 0x00524e0e
{
    ChannelServerApi* cs = ChatServerApi;
    if (cs) {
        cs->~ChannelServerApi();   // 0x0049c593
        ::operator delete(cs);  // 0x005c63b3
        ChatServerApi = 0;
        ChatServerName[0] = 0;
    } else {
        ChatServerApi = 0;
        ChatServerName[0] = 0;
    }
    ChatMailKey[0] = 0;
    ChatServerPort = 0;
    ChatUserName[0] = 0;
}
