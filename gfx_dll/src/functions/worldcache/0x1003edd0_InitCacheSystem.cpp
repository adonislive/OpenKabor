/* 0x1003edd0 InitCacheSystem: on its first call, when enable is set, it compares texcache.txc with the settings of today: the
   version number, the three _TC_WriteCacheSettings writes after it, and those of the table, read from eqclient.ini. When one differs
   the cache is emptied and the file written anew. Without enable there is no cache (flag 0x10). Only TryReadFromTextureCache 0x1003f2f0
   calls it, once. Named as in the PPC client, initializeTextureCache here before. The DLL's own mistakes:
   - it closes the open cache file, so the world that is being loaded at that time goes without one;
   - when texcache.txc is not there or its first four numbers don't fit, the table's settings are not read from eqclient.ini: the new file
     gets 0 for all of them, and if eqclient.ini has a 1 among them, the next start empties the cache once more;
   - the files are deleted in the current folder only (clearCache, texcache.h), so with another one as TextureCachePath the old
     texcache.txc stays, _TC_WriteCacheSettings can't make it anew, and there is no cache;
   - `path` has MAX_PATH places for the folder and the file's name together, which is not tested;
   - after a header that does not fit it closes the file and still goes on to read from it. */
#include "T3ddevi.h"
#include "texcache.h"

extern "C" int g_iTextureQuality;   /* 0x100da1a8 */

extern "C" void __cdecl InitCacheSystem(int enable)   /* 0x1003edd0 */
{
    char path[MAX_PATH];
    HANDLE file;
    int version, compressed, mipMapping, quality;
    DWORD read;
    unsigned char value;
    int changed;
    int i;

    closeCache();
    if (!enable) {
        g_iTextureCacheFlags |= 0x10;
        if (g_bTextureCacheFirstTime)
            g_bTextureCacheFirstTime = 0;
        return;
    }
    if (!g_bTextureCacheFirstTime)
        return;
    g_bTextureCacheFirstTime = 0;
    g_iTextureCacheFlags = 9;
    changed = 0;
    strcpy(path, g_szTextureCachePath);
    strcat(path, "texcache.txc");
    file = CreateFileA(path, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file != INVALID_HANDLE_VALUE) {
        if (!ReadFile(file, &version, sizeof(version), &read, NULL)
            || !ReadFile(file, &compressed, sizeof(compressed), &read, NULL)
            || !ReadFile(file, &quality, sizeof(quality), &read, NULL)
            || !ReadFile(file, &mipMapping, sizeof(mipMapping), &read, NULL)
            || version != 4 || compressed != g_bUseD3DCompressedTextures || quality != g_iTextureQuality
            || mipMapping != _t3dgGlobals.device.bAutoMipMap) {
            CloseHandle(file);
            clearCache();
        }
        for (i = 0; i < sizeof(g_TextureCacheSettings) / sizeof(g_TextureCacheSettings[0]); i++) {
            value = 0;
            if (ReadFile(file, &value, 1, &read, NULL)) {
                g_TextureCacheSettings[i].value = value;
            } else {
                changed = 1;
                g_TextureCacheSettings[i].value = g_TextureCacheSettings[i].defaultValue;
            }
        }
        CloseHandle(file);
        if (!changed) {
            for (i = 0; i < sizeof(g_TextureCacheSettings) / sizeof(g_TextureCacheSettings[0]); i++) {
                char text[512];

                value = 0;
                GetPrivateProfileStringA(g_TextureCacheSettings[i].section, g_TextureCacheSettings[i].key, "*NULL*", text, 32,
                                         ".\\eqclient.ini");
                if (text[0] != '*' && (text[0] == 'T' || text[0] == 't' || text[0] == '1'))
                    value = 1;
                if (value != g_TextureCacheSettings[i].value) {
                    changed = 1;
                    g_TextureCacheSettings[i].value = value;
                }
            }
            if (!changed)
                return;
        }
    }
    clearCache();
    _TC_WriteCacheSettings();
}
