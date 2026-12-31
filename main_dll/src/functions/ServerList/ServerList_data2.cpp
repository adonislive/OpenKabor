// COMPILE_FLAGS: /O2
// ServerList: variables with values.
#include "ServerList.h"
#include "Chat.h"

int voteAnswer = -1;                    // 0x100589c8 (our name): the answer to the vote in voteText, counted from 0; -1 none
short serverSort = SERVERSORT_PLAYERS;  // 0x100589cc (our name): how the servers are sorted, a SERVERSORT_ word; kept in ss.opt
wchar_t kunarkStoreText[0x12c] =        // 0x100589d0 (our name): an offer to buy The Ruins of Kunark in an online store; nothing shows it
    L"The time is finally here! Click on 'YES' to enter our new online store and order the EverQuest: The Ruins of K"
    L"unark Expansion upgrade! A new continent and playable race await! Continue to the online store?"
    ;
