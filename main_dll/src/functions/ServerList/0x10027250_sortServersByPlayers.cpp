#include <wchar.h>
#include "ServerList.h"

// 0x10027250 -- sorts the servers by number of players, the fewest first, so those that are down (-1) or locked (-2) come before the others.
// SERVERFLAG_FIRST and preferred ones stand in front of all, because 4000 and 3000 are taken off their numbers meanwhile. Selects the row of
// chosenServer again
void __cdecl sortServersByPlayers()
{
    short i;

    for (i = 0; i < serverCount; i++) {   // 0x101e859e
        if (serverList[i].preferred == 1)   // 0x101de610
            serverList[i].players -= 3000;   // 0x101de610
        if (serverList[i].flags & SERVERFLAG_FIRST)   // 0x101de610
            serverList[i].players -= 4000;   // 0x101de610
    }
    for (i = 0; i < serverCount; i++) {   // 0x101e859e
        for (short j = 0; j < serverCount - 1; j++) {   // 0x101e859e
            if (serverList[j].players > serverList[j + 1].players) {   // 0x101de610
                ServerInfo server = serverList[j];   // 0x101de610
                serverList[j] = serverList[j + 1];   // 0x101de610
                serverList[j + 1] = server;   // 0x101de610
            }
        }
    }
    for (i = 0; i < serverCount; i++) {   // 0x101e859e
        if (wcsicmp(chosenServer, serverList[i].name) == 0) {   // 0x101e85b0, 0x101de610
            serverNameList->selected = i;   // 0x101e6d18
            break;
        }
    }
    for (i = 0; i < serverCount; i++) {   // 0x101e859e
        if (serverList[i].preferred == 1)   // 0x101de610
            serverList[i].players += 3000;   // 0x101de610
        if (serverList[i].flags & SERVERFLAG_FIRST)   // 0x101de610
            serverList[i].players += 4000;   // 0x101de610
    }
}
