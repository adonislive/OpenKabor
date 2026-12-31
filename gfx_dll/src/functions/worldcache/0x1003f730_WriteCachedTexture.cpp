/* 0x1003f730 WriteCachedTexture: puts a texture into the open cache file: a mark, the number of levels, the description of the first
   one and the bits of each. For a texture that could not be made, or one more than twice the size of its picture (flag 8), only the mark
   0xdeadbeef is written. With less than 500 MB free on the disk the file is closed. Named as in the PPC client,
   writeTextureToCacheFile here before. The compiler puts `mark` and `written` into the parameters' stack slots; it does so only when
   they are declared inside a block. */
#include "Bminfo.h"
#include "texcache.h"

extern "C" void __cdecl WriteCachedTexture(T3D_tagBMINFO* info, HRESULT hr)   /* 0x1003f730 */
{
    if (g_iTextureCacheFlags & 0x11)
        return;
    if (g_hTextureCacheFile != INVALID_HANDLE_VALUE) {
        ULARGE_INTEGER available, total, unused;

        if (GetDiskFreeSpaceExA(g_szTextureCachePath, &available, &total, &unused) && available.HighPart == 0
            && available.LowPart < 500 * 1024 * 1024) {
            closeCache();
            return;
        }
    }
    if (g_hTextureCacheFile != INVALID_HANDLE_VALUE) {
        DWORD mark;
        DWORD written;

        if (info && hr == 0) {
            D3DSURFACE_DESC desc;
            DWORD levels;
            DWORD i;

            mark = 0xfeedbeef;
            levels = info->texture->GetLevelCount();
            if (info->texture->GetLevelDesc(0, &desc) == 0) {
                if ((g_iTextureCacheFlags & 8) && desc.Size > info->imageDataSize * 2) {
                    mark = 0xdeadbeef;
                    if (!WriteFile(g_hTextureCacheFile, &mark, sizeof(mark), &written, NULL) || written != sizeof(mark))
                        closeCache();
                    return;
                }
                if (WriteFile(g_hTextureCacheFile, &mark, sizeof(mark), &written, NULL)
                    && WriteFile(g_hTextureCacheFile, &levels, sizeof(levels), &written, NULL)
                    && WriteFile(g_hTextureCacheFile, &desc, sizeof(desc), &written, NULL) && written == sizeof(desc)) {
                    for (i = 0; i < levels; i++) {
                        D3DLOCKED_RECT rect;

                        if (g_hTextureCacheFile == INVALID_HANDLE_VALUE)
                            return;
                        info->texture->GetLevelDesc(i, &desc);
                        if (info->texture->LockRect(i, &rect, NULL, D3DLOCK_READONLY) == 0) {
                            if (!WriteFile(g_hTextureCacheFile, rect.pBits, desc.Size, &written, NULL) || written != desc.Size)
                                closeCache();
                            info->texture->UnlockRect(i);
                        } else {
                            closeCache();
                        }
                    }
                } else {
                    closeCache();
                }
            } else {
                mark = 0xdeadbeef;
                WriteFile(g_hTextureCacheFile, &mark, sizeof(mark), &written, NULL);
            }
        } else {
            mark = 0xdeadbeef;
            if (!WriteFile(g_hTextureCacheFile, &mark, sizeof(mark), &written, NULL))
                closeCache();
        }
    }
}
