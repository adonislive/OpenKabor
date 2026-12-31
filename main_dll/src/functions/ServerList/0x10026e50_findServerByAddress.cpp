#include <wchar.h>
#include "ServerList.h"

// 0x10026e50 -- the server with this address, or 0
ServerInfo * __cdecl findServerByAddress(const wchar_t *address)
{
    for (int i = 0; i < serverCount; i++) {   // 0x101e859e
        if (wcsicmp(serverList[i].address, address) == 0)   // 0x101de610
            return &serverList[i];   // 0x101de610
    }
    return 0;
}
