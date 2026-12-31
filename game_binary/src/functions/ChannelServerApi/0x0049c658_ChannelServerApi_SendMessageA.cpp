#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <string.h>  // strcpy, strlen (the real C runtime header)
#include "UdpConnection.h"

// 0x0049c658 ChannelServerApi::SendMessageA: packet type 2 with the text, on reliable channel 4
// thiscall, 1 stack param, ESI=this, EBP frame, 8KB stack alloc


#include "ChannelServerApi.h"
void ChannelServerApi::SendMessageA(const char* message)   // 0x0049c658
{
    char buffer[0x2000];   // the chat server message: a type byte (2) and then the text, sent as message 4 on the chat server connection; no record (a text message)

    if (mLoggedIn && mConnection) {
        buffer[0] = 2;
        char* str = &buffer[1];
        strcpy(str, message);  // 0x005c63c0
        char* end = str + strlen(str) + 1;  // 0x005c69d0
        mConnection->Send(UdpLibrary::cUdpChannelReliable1, buffer, (int)(end - buffer)); // 0x0055260a
        mConnection->FlushMultiBuffer();
    }
}
