#include "ServerList.h"

// 0x10028fa0 -- counts how many of the expansions 1 to total the account has, in the order Kunark, Velious, Luclin, The Planes of Power. Returns the
// number and puts it into *count as well
int __cdecl countExpansions(int *count, int total)
{
    int flags = getExpansionFlags(accountExpansions);   // 0x101e6e20
    *count = total;
    for (int i = 1; i <= total; i++) {
        if (!((flags >> i) & 1))
            (*count)--;
    }
    return *count;
}
