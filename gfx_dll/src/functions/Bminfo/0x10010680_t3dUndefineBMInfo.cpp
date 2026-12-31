/* 0x10010680 t3dUndefineBMInfo: lets a bitmap go; gives 0, or -49749 while something uses it. -49858 would be for one in the device's
   list of textures on the card, but nothing puts one there (bCached is never set to 1). With it go its texture (one that other bitmaps of
   the same file share stays on the card while they use it), the six textures, the memory it holds and its place in the world and the
   dictionary; the bitmap's record is freed unless it is in memory the caller gave. The texture of `detail` would go too for a detailType
   that is not 2 or 3, but only the finer bitmaps of a detail palette have such a one (1), and they are not in the world. The DLL's own
   mistake: a bitmap that was loaded without bMipMapped is not in the list of loaded textures; when another one of the same file is, that
   one's count goes down, and this texture stays in memory. */
#include "Bminfo.h"

extern "C" int __cdecl t3dReleaseCachedTexture(T3D_tagBMINFO* texture);                  /* 0x10064f30 */

extern "C" int __cdecl t3dUndefineBMInfo(T3D_WORLD* world, T3D_tagBMINFO** handle)   /* 0x10010680 */
{
    T3D_tagBMINFO* info = *handle;
    IDirect3DTexture8* texture;
    int i;
    unsigned int j;
    int result;

    if (info->shareCount) {
        result = -49749;
        goto done;
    }
    if (info->bCached && t3dReleaseCachedTexture(info)) {
        result = -49858;
        goto done;
    }
    texture = info->texture;
    if (texture) {
        if (info->fileName) {
            i = findLoadedTexture(info->extraLevels ? *(char**)info->fileName : info->fileName);
            if (i != -1) {
                if (--s_aLoadedD3DT8[i].useCount == 0) {
                    s_aLoadedD3DT8[i].texture->Release();
                    memset(&s_aLoadedD3DT8[i], 0, sizeof(LoadedD3DT8));
                    while (s_iMaxLoadedD3DT8s > 0) {
                        if (s_aLoadedD3DT8[s_iMaxLoadedD3DT8s - 1].useCount)
                            break;
                        s_iMaxLoadedD3DT8s--;
                    }
                }
            } else
                texture->Release();
        } else
            texture->Release();
        info->texture = 0;
        if (info->detail) {
            if (info->detailType != 2 && info->detailType != 3) {
                if (info->fileName)
                    releaseLoadedTexture(info->detail);
                else
                    info->detail->texture->Release();
                info->detail->texture = 0;
            }
            info->detail = 0;
        }
    }
    if (info->textures) {
        if (info->textures[5])
            info->textures[5]->Release();
        if (info->textures[4])
            info->textures[4]->Release();
        if (info->textures[3])
            info->textures[3]->Release();
        if (info->textures[2])
            info->textures[2]->Release();
        if (info->textures[1])
            info->textures[1]->Release();
        if (info->textures[0])
            info->textures[0]->Release();
        info->textures[5] = 0;
        info->textures[4] = 0;
        info->textures[3] = 0;
        info->textures[2] = 0;
        info->textures[1] = 0;
        info->textures[0] = 0;
        t3dFreeMemory(info->textures);
        info->textures = 0;
    }
    if (info->palette) {
        t3dFreeMemory(info->palette);
        info->palette = 0;
    }
    if (info->imageData) {
        t3dFreeMemory(info->imageData);
        info->imageData = 0;
    }
    if (info->flags & 1)
        t3dRemoveEntryFromDictionary(world, info->tag);
    result = _t3dRemoveItemFromList(world, info);
    if (!(info->flags & 0x20)) {
        if (info->extraLevels && info->fileName && !(info->flags & 0x80000000)) {
            for (j = 0; j <= info->extraLevels; j++)
                if (((char**)info->fileName)[j])
                    t3dFreeMemory(((char**)info->fileName)[j]);
            t3dFreeMemory(info->fileName);
        } else if (info->fileName)
            t3dFreeMemory(info->fileName);
        if (info->tag)
            t3dFreeMemory(info->tag);
        t3dFreeMemory(info);
    }
done:
    return result;
}
