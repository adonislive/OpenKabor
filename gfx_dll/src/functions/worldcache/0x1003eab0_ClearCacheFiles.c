/* 0x1003eab0 ClearCacheFiles: closes the open cache file and deletes every one in their folder. DeleteFileA gets the name of the
   file without the folder, so it looks for it in the current one, and the search is never closed: the DLL's own mistakes. */
#include "worldcache.h"

void __cdecl ClearCacheFiles(void)   /* 0x1003eab0 */
{
    clearCache();
}
