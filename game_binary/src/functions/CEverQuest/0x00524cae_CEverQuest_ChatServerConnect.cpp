
// 0x00524cae CEverQuest::ChatServerConnect
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
// data close-out: the ctor / dtor on the header class ChannelServerApi
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(char*, char*, char*, char*, int, char*); // 0x005e3218 GetPrivateProfileStringA

#include "CEverQuest.h"
#include "ChannelServerApi.h"
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4
extern "C" char g_0x005fba28[];   // 0x005fba28
extern "C" char string_ChatKeepAlive[];   // 0x00611fa4
void CEverQuest::ChatServerConnect(char* server, int portNum, char* user, char* channel)   // 0x00524cae
{
    char keepAlive[0x20];
    if (*server == '\0') goto done;
    if (portNum == 0) goto done;
    if (ChatServerApi != 0) {
        if (_stricmp(server, ChatServerName) == 0  // 0x005ca3d0
            && portNum == ChatServerPort) {
            if (ChatServerApi->GetStatus() == 1) // 0x0049c632
                goto check_existing;
        }
        { ChannelServerApi* old = ChatServerApi; if (old) { old->~ChannelServerApi(); operator delete(old); } }   // 0x0049c593
        ChatServerApi = 0;
    }
check_existing:
    if (ChatServerApi != 0) goto done;
    strcpy(ChatServerName, server);  // 0x005c63c0
    ChatServerPort = portNum;
    strcpy(ChatUserName, user);  // 0x005c63c0
    strcpy(ChatMailKey, channel);  // 0x005c63c0
    GetPrivateProfileStringA(g_0x005fb6b4, string_ChatKeepAlive, g_0x005fba28, keepAlive, 0x20, ".\\eqclient.ini"); // 0x005e3218; 0x005fb6b4; 0x00611fa4; 0x005fba28; 0x005fb6d8
    ChannelServerApi* api;
    api = new ChannelServerApi(ChatServerName, ChatServerPort, ChatUserName, ChatMailKey, this, atoi(keepAlive) != 0, 0);  // 0x0049c3cf; atoi 0x005c67f6
    JoinedChannel = 0;
    ChatServerApi = api;
done: ;
}
