/* 0x1003eb50 _TC_WriteCacheSettings: writes texcache.txc, which says with what settings the cache was made: a version number, whether
   textures are compressed, TextureQuality, whether the card makes the smaller levels, and the first byte of each setting in the table.
   When a write fails the cache is emptied. When the file cannot be made, also because one is there already, there is no cache (flag
   0x10). As in InitCacheSystem 0x1003edd0, the length of the folder is not tested. Named as in the PPC client, saveTextureCacheFile here
   before. */
#include "T3ddevi.h"
#include "texcache.h"

extern "C" int g_iTextureQuality;   /* 0x100da1a8 */

extern "C" void __cdecl _TC_WriteCacheSettings(void)   /* 0x1003eb50 */
{
    char path[MAX_PATH];
    HANDLE file;
    DWORD written;
    int version;
    int i;

    strcpy(path, g_szTextureCachePath);
    strcat(path, "texcache.txc");
    file = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        g_iTextureCacheFlags |= 0x10;
        return;
    }
    version = 4;
    if (WriteFile(file, &version, sizeof(version), &written, NULL)
        && WriteFile(file, &g_bUseD3DCompressedTextures, sizeof(int), &written, NULL)
        && WriteFile(file, &g_iTextureQuality, sizeof(int), &written, NULL)
        && WriteFile(file, &_t3dgGlobals.device.bAutoMipMap, sizeof(int), &written, NULL)) {
        for (i = 0; i < sizeof(g_TextureCacheSettings) / sizeof(g_TextureCacheSettings[0]); i++) {
            if (!WriteFile(file, &g_TextureCacheSettings[i].value, 1, &written, NULL)) {
                CloseHandle(file);
                clearCache();
                return;
            }
        }
        g_iTextureCacheFlags = 9;
        CloseHandle(file);
    } else {
        CloseHandle(file);
        clearCache();
    }
}
