#include <string.h>  // strcpy (the real C runtime header)
extern "C" char g_0x0062ffe0;

#include "EQ_Main.h"



#include "EQ_Requestor.h"
// 0x0049724b
void EQ_Requestor::Deactivate(int bExpire)   // 0x0049724b (Mac EQ_Requestor::Deactivate(int))
{
    if (bExpire)
        ExpireRequestor(); // 0x00496611
    Active = 0;
    g_pEQMain->NeedsRedraw = 1;
    GuildRank = 0;
    GuildId = 0;
    RequestType = 0;
    ExpireTime = 0;
    strcpy(Message, &g_0x0062ffe0);  // 0x005c63c0
}
