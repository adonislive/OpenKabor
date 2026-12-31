#include <string.h>  // strcpy, strcat, strcmp (the real C runtime header)
#include "UdpMisc.h"

// 0x00524885 CEverQuest::ChatServerGiveTime
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(int, int, int, char*, int, int); // 0x005e3218 GetPrivateProfileStringA

typedef int (__stdcall *GetPrivProfStrFn_GT)(int, int, int, char*, int, int);
#pragma optimize("y", off)
#include "CEverQuest.h"
#include "ChannelServerApi.h"
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4
extern "C" char strings_Join[];   // 0x00611eb8 (the block; uses below at offsets into it)
void CEverQuest::ChatServerGiveTime()   // 0x00524885
{
    if (!ChatServerApi) return;
    ChatServerApi->GiveTime(); // 0x0049ccb0
    if (NotifyCount > 0) {
        __int64 stored = *((__int64*)&NotifyTime);
        __int64 cur = UdpLibrary::UdpMisc::Clock() /* 0x00555184 */;
        __int64 diff = cur - stored;
        if (diff > 0x77359400i64 || (int)diff > 0x3e8) {
            ChatServerNotificationFlush();
        }
    }
    if (ChatServerApi->GetStatus() != 1) return; // 0x0049c632
    if (JoinedChannel) return;
    char buf2[1024];
    char buf1[1000];
    char* defVal = strings_Join + 32;   // 0x00611ed8
    ((GetPrivProfStrFn_GT)(int)GetPrivateProfileStringA)((int)g_0x005fb6b4, (int)"ChannelAutoJoin", (int)defVal, buf1, 0x3e8, (int)".\\eqclient.ini"); // 0x005e3218; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x005fb6b4; 0x0060dd08; 0x005fb6d8
    if (strcmp(buf1, defVal) != 0) {  // 0x005c6940
        dsp_chat(strings_Join + 8, 0x122, 1);   // 0x00611ec0
        strcpy(buf2, strings_Join);  // 0x005c63c0; 0x00611eb8
        strcat(buf2, buf1);  // 0x005c63d0
        ChatServerMessage(buf2);
    }
    JoinedChannel = 1;
}
#pragma optimize("y", on)
