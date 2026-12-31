#include <wchar.h>
#include "ServerList.h"

// 0x10027110 -- sorts the servers by name, those with SERVERFLAG_FIRST in front in the order they had, and selects the row of chosenServer again
void __cdecl sortServersByName()
{
    short i;

    for (i = 0; i < serverCount; i++) {   // 0x101e859e
        for (short j = 0; j < serverCount - 1; j++) {   // 0x101e859e
            if (((serverList[j + 1].flags & SERVERFLAG_FIRST) && !(serverList[j].flags & SERVERFLAG_FIRST))   // 0x101de610
                || (wcsicmp(serverList[j + 1].name, serverList[j].name) < 0 && !(serverList[j].flags & SERVERFLAG_FIRST))) {   // 0x101de610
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
}
