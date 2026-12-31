#include <string.h>
#include <wchar.h>
#include "ServerList.h"

// 0x100289a0 -- reads the servers for the character transfer screen 0x10028230 from the server's message. A count below 0 means that only new numbers
// of players come, for that many servers. Mistakes of the DLL: more than 64 servers in the message run over serverList; and a server's text of 0x80
// characters or more runs over its room
void __cdecl processTransferServerList(void *message)
{
    if (!transferScreenOpen)   // 0x101e859c
        return;
    expansionsKnown = 0;   // 0x101e85ac
    if (wcsstr(wcslwr(exeName), L"test") != 0)   // 0x1007fd28
        testServer = true;   // 0x101e8598
    unpack_begin(message);
    short count = unpack_long();
    showPlayerCounts = unpack_byte();   // 0x101e85a0
    if (count < 0) {
        short total = -count;
        for (short number = 0; number < total; number++) {
            int players = unpack_long();
            for (short j = 0; j < total; j++) {
                if (serverList[j].number == number) {   // 0x101de610
                    serverList[j].players = players;   // 0x101de610
                    break;
                }
            }
        }
    } else {
        int i;   // with a short, or without the cast in the test, the bytes differ
        for (i = 0; (short)i < count; i++) {
            short number = i;
            wchar_t name[0x80];   // a copy in small letters, which nothing uses
            memset(&serverList[number], 0, sizeof(ServerInfo));   // 0x101de610
            wcscpy(serverList[number].name, IncommingConvert(unpack_string()));   // 0x101de610
            wcscpy(serverList[number].address, IncommingConvert(unpack_string()));   // 0x101de610
            serverList[number].preferred = unpack_byte();   // 0x101de610
            serverList[number].flags = unpack_long();   // 0x101de610
            serverList[number].id = unpack_long();   // 0x101de610
            serverList[number].players = unpack_long();   // 0x101de610
            serverList[number].number = number;   // 0x101de610
            wcscpy(name, serverList[number].name);   // 0x101de610
            wcslwr(name);
        }
        serverCount = i;   // 0x101e859e
    }
    sortServers();
}
