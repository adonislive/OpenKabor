/* 0x1003f2f0 TryReadFromTextureCache: makes a bitmap's texture from the next entry of the open cache file, as WriteCachedTexture
   put it there; 1 when it could. Until the settings have been compared it first reads those of the cache itself from eqclient.ini:
   TextureCache (on or off), TextureCacheReset (empties it once and is then taken out of the file) and TextureCachePath. The DLL's own
   mistakes: a TextureCachePath of more than 259 characters, the closing "\" counted, runs over g_szTextureCachePath, and an empty one
   becomes "\", the root of the drive, after a look at the byte in front of the text; and after a read that fails it releases the texture
   and still calls UnlockRect through the pointer, NULL by then. Named as in the PPC client, loadTextureFromCache here before. */
#include "Bminfo.h"
#include "texcache.h"

extern "C" int __cdecl TryReadFromTextureCache(T3D_tagBMINFO* info)   /* 0x1003f2f0 */
{
    int result = 0;

    if (g_bTextureCacheFirstTime) {
        char text[512];
        int enable = 0;

        GetPrivateProfileStringA("Defaults", "TextureCache", "*NULL*", text, 32, ".\\eqclient.ini");
        if (text[0] != '*' && (text[0] == 'T' || text[0] == 't' || text[0] == '1'))
            enable = 1;
        GetPrivateProfileStringA("Defaults", "TextureCacheReset", "*NULL*", text, 32, ".\\eqclient.ini");
        if (text[0] != '*' && (text[0] == 'T' || text[0] == 't' || text[0] == '1')) {
            clearCache();
            WritePrivateProfileStringA("Defaults", "TextureCacheReset", NULL, ".\\eqclient.ini");
        }
        GetPrivateProfileStringA("Defaults", "TextureCachePath", "*NULL*", text, 511, ".\\eqclient.ini");
        if (text[0] != '*') {
            if (text[strlen(text) - 1] != '\\')
                strcat(text, "\\");
            strcpy(g_szTextureCachePath, text);
        } else {
            memcpy(g_szTextureCachePath, ".\\", sizeof(".\\"));
        }
        InitCacheSystem(enable);
    }
    if (!(g_iTextureCacheFlags & 1) || (g_iTextureCacheFlags & 0x10))
        return 0;
    if (g_hTextureCacheFile != INVALID_HANDLE_VALUE) {
        DWORD mark;
        DWORD read;

        if (ReadFile(g_hTextureCacheFile, &mark, sizeof(mark), &read, NULL)) {
            D3DSURFACE_DESC desc;
            DWORD levels;
            DWORD i;

            if (mark == 0xdeadbeef)   /* there is no texture for this one */
                return 0;
            if (mark != 0xfeedbeef) {   /* the mark before a texture */
                closeCache();
                return 0;
            }
            if (ReadFile(g_hTextureCacheFile, &levels, sizeof(levels), &read, NULL)
                && ReadFile(g_hTextureCacheFile, &desc, sizeof(desc), &read, NULL) && read == sizeof(desc)
                && _t3dgGlobals.device.pD3DDevice8
                && _t3dgGlobals.device.pD3DDevice8->CreateTexture(desc.Width, desc.Height, levels, desc.Usage, desc.Format, D3DPOOL_MANAGED,
                                                                  &info->texture) == 0
                && info->texture) {
                for (i = 0; i < levels; i++) {
                    D3DLOCKED_RECT rect;

                    info->texture->GetLevelDesc(i, &desc);
                    if (info->texture->LockRect(i, &rect, NULL, D3DLOCK_NO_DIRTY_UPDATE) == 0) {
                        if (!ReadFile(g_hTextureCacheFile, rect.pBits, desc.Size, &read, NULL)) {
                            info->texture->Release();
                            info->texture = NULL;
                            closeCache();
                        } else {
                            result = 1;
                        }
                        info->texture->UnlockRect(i);
                    } else {
                        closeCache();
                    }
                }
            } else {
                closeCache();
            }
        } else {
            closeCache();
        }
        return result;
    }
    return 0;
}
