/* texcache.h -- the textures kept in cache files (.txc): one file for each world, and texcache.txc, which says with what settings they
   were made. The name is ours, after that file. For C and C++. */
#ifndef TEXCACHE_H
#define TEXCACHE_H

#include <windows.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct TextureCacheSetting {        /* a setting of eqclient.ini that decides what is in the cache */
    char* section;                          /* 0x00 its section in the file */
    char* key;                              /* 0x04 */
    int value;                              /* its value when the cache was made; after the comparison today's (InitCacheSystem) */
    int defaultValue;                       /* 0x0C its value when texcache.txc ends before it */
} TextureCacheSetting;

extern HANDLE g_hTextureCacheFile;                          /* 0x100f59d0: the open cache file, INVALID_HANDLE_VALUE without one */
extern unsigned int g_iTextureCacheFlags;                   /* 0x100f59d4: flags; 1: the cache file is there to be read, 2: it is opened to be
                                                               written too, 4: it is deleted instead (both in NewTextureCacheFile,
                                                               nothing sets them), 8: no textures more than twice the size of their picture, 0x10: no
                                                               cache */
extern int g_bTextureCacheFirstTime;                        /* 0x100f59d8: 1 until the settings have been compared */
extern TextureCacheSetting g_TextureCacheSettings[37];      /* 0x100f59e0: the settings; the last one is empty */
extern char g_szTextureCachePath[];                         /* 0x10a510e0: the folder of the cache files */
extern char g_szTextureCacheName[];                         /* 0x10a51200: the name of the open one */

/* The two below stand in the DLL as functions of their own too, and other functions have their code in them; the names of the copies
   are ours. */

/* CloseTexCache 0x1003ea90 */
static __inline void closeCache(void)
{
    if (g_hTextureCacheFile != INVALID_HANDLE_VALUE)
        CloseHandle(g_hTextureCacheFile);
    g_hTextureCacheFile = INVALID_HANDLE_VALUE;
}

/* ClearCacheFiles 0x1003eab0: closes the open cache file and deletes every one in their folder. DeleteFileA gets the name of the file
   without the folder, so it looks for it in the current one, and the search is never closed: the DLL's own mistakes. */
static __inline void clearCache(void)
{
    char path[MAX_PATH];
    WIN32_FIND_DATAA found;
    HANDLE search;

    wsprintfA(path, "%s%s", g_szTextureCachePath, "*.txc");
    closeCache();
    search = FindFirstFileA(path, &found);
    if (search != INVALID_HANDLE_VALUE) {
        DeleteFileA(found.cFileName);
        while (FindNextFileA(search, &found))
            DeleteFileA(found.cFileName);
    }
}

struct T3D_tagBMINFO;
void __cdecl _TC_WriteCacheSettings(void);                                              /* 0x1003eb50 */
void __cdecl InitCacheSystem(int enable);                                               /* 0x1003edd0 */
int __cdecl TryReadFromTextureCache(struct T3D_tagBMINFO* info);                        /* 0x1003f2f0 */
void __cdecl WriteCachedTexture(struct T3D_tagBMINFO* info, HRESULT hr);                /* 0x1003f730 */

#ifdef __cplusplus
}
#endif

#endif
