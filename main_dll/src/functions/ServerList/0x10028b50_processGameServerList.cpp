#include <string.h>
#include <wchar.h>
#include "ServerList.h"

// 0x10028b50 -- reads the servers for the server selection screen 0x100275d0 from the server's message, and after them the chat server's address and
// the account's expansions. A count below 0 is the same as in 0x100289a0. In each name "Server" and what follows it give way to SERVER_LABEL, the
// word in the player's language. Mistakes of the DLL: a name without "Server" in it makes it write to address 0; more than 64 servers in the message
// run over serverList, and a server's text of 0x80 characters or more runs over its room
void __cdecl processGameServerList(void *message)
{
    if (!serverListOpen)   // 0x101e859b
        return;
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
            *wcsstr(serverList[number].name, L"Server") = 0;   // 0x101de610
            wcscat(serverList[number].name, eqText.strings[SERVER_LABEL]);   // 0x101de610, 0x1007ff60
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
    showAdminButton = unpack_long();   // 0x101e85a8
    wcscpy(g_0x101de30c, IncommingConvert(unpack_string()));
    accountExpansions = unpack_long();   // 0x101e6e20
    wcscpy(chatServerAddress, IncommingConvert(unpack_string()));   // 0x101de20c
    expansionsKnown = 1;   // 0x101e85ac
    sortServers();
}
