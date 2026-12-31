#include <string.h>  // _stricmp (the real C runtime header)
extern const int g_0x005e79cc[];  // .rdata table: the binary keeps it read-only, so const

#include "ChannelServerApi.h"   // BuddyItem

// 0x0049cad3 CompareItemsForSort: SortBuddyList's qsort order -- by the status's rank in g_0x005e79cc, then same-server
// buddies first, then by name
int __cdecl CompareItemsForSort(int* a, int* b)   // 0x0049cad3
{
    BuddyItem* item2 = (BuddyItem*)*b;
    BuddyItem* item1 = (BuddyItem*)*a;

    int result = g_0x005e79cc[item1->mStatus] - g_0x005e79cc[item2->mStatus];
    if (result)
        return result;

    if (item1->mSameServer == item2->mSameServer)
        return _stricmp(item1->mName, item2->mName);  // 0x005ca3d0

    return (unsigned char)item2->mSameServer - (unsigned char)item1->mSameServer;
}
