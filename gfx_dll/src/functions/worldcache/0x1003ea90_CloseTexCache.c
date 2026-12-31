/* 0x1003ea90 CloseTexCache: closes the cache file. Named as in the PPC client, closeCacheHandle here before. */
#include "worldcache.h"

void __cdecl CloseTexCache(void)   /* 0x1003ea90 */
{
    closeCache();
}
