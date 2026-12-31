#include "ServerList.h"

// 0x100274b0 -- the bits of the expansions in flags, without bit 0
int __cdecl getExpansionFlags(int flags)
{
    return flags & 0x3e;
}
