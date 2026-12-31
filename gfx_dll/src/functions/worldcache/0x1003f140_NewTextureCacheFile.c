/* 0x1003f140 NewTextureCacheFile: opens the cache file of a world to read it, or makes it to write it when there is none.
   Nothing happens when it is the open one. The DLL's own mistakes: `path` has MAX_PATH places for the folder and the name together, which
   is not tested; a world whose name begins the open one's counts as that; and CloseTexCache 0x1003ea90 leaves the name as it is, so a
   world loaded twice in a row has no cache the second time. With flag 4 or 0x10 the file goes away, and there is none. Named as in the
   PPC client, openCacheFileForWorldData here before. */
#include <string.h>
#include "worldcache.h"

void __cdecl NewTextureCacheFile(const char* name)   /* 0x1003f140 */
{
    char path[MAX_PATH];

    if (strncmp(g_szTextureCacheName, name, strlen(name)) == 0)
        return;
    strcpy(g_szTextureCacheName, name);
    strcat(g_szTextureCacheName, ".txc");
    strcpy(path, g_szTextureCachePath);
    strcat(path, g_szTextureCacheName);
    if (!(g_iTextureCacheFlags & 0x14)) {
        g_iTextureCacheFlags |= 1;
        if (g_hTextureCacheFile != INVALID_HANDLE_VALUE)
            CloseHandle(g_hTextureCacheFile);
        if (g_iTextureCacheFlags & 2)       /* never; and 3 | 4 below is 7, which CreateFileA refuses */
            g_hTextureCacheFile = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING | OPEN_ALWAYS,
                                              FILE_ATTRIBUTE_NORMAL, NULL);
        else
            g_hTextureCacheFile = CreateFileA(path, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (g_hTextureCacheFile == INVALID_HANDLE_VALUE) {
            g_iTextureCacheFlags &= ~1;
            g_hTextureCacheFile = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
        }
    } else {
        if (g_hTextureCacheFile != INVALID_HANDLE_VALUE) {
            CloseHandle(g_hTextureCacheFile);
            g_hTextureCacheFile = INVALID_HANDLE_VALUE;
        }
        DeleteFileA(path);
    }
}
