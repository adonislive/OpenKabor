/* Bminfo.h -- bitmaps (BMInfo): the pictures a texture is made from, read from a pack file or a file of their own and put on the
   card with Direct3D, and the two lists that share them: the loaded textures by file name and the detail palettes. "Bminfo" is a
   hint from the Mac client's file list (SRC/database/Bminfo.cpp); nothing in this DLL names the file. The meanings come from the
   functions that use a field. */
#ifndef BMINFO_H
#define BMINFO_H

#include "T3ddevi.h"
#include "d3dx8.h"

extern "C" {
#include "Diction.h"
#include "Dib.h"
}

extern "C" {
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */
}

typedef struct LoadedD3DT8 {                /* a texture that is on the card, by the name of its file; 0x40 */
    char fileName[0x20];                    /* 0x00 */
    IDirect3DTexture8* texture;             /* 0x20 */
    unsigned int imageDataSize;             /* 0x24 this and the next five as in the bitmap */
    unsigned int width, height;             /* 0x28 */
    unsigned int textureWidth, textureHeight;   /* 0x30 */
    int depth;                              /* 0x38 */
    unsigned int useCount;                  /* 0x3C how many bitmaps use it; 0: the place is free */
} LoadedD3DT8;

extern "C" {
extern T3DDetailPalette g_DetailPaletteInfo[16];    /* 0x10203808 */
extern int g_iDetailPaletteInfo;                    /* 0x10208948: how many of g_DetailPaletteInfo are used */
extern int s_iMaxLoadedD3DT8s;                      /* 0x1020894c: how many of s_aLoadedD3DT8 are used, free places among them */
extern LoadedD3DT8 s_aLoadedD3DT8[0x4000];          /* 0x10103808: the textures on the card */
}

/* the place of the texture of that file name in s_aLoadedD3DT8, -1 without one */
static __inline int findLoadedTexture(const char* name)
{
    int first = *(int*)name;                /* the first four letters, before the whole name */
    int i;

    for (i = 0; i < s_iMaxLoadedD3DT8s; i++)
        if (s_aLoadedD3DT8[i].useCount > 0 && *(int*)s_aLoadedD3DT8[i].fileName == first
            && strcmp(s_aLoadedD3DT8[i].fileName, name) == 0)
            return i;
    return -1;
}

/* one bitmap less uses the texture of its file name; the last lets it go */
static __inline void releaseLoadedTexture(T3D_tagBMINFO* info)
{
    int i = findLoadedTexture(info->extraLevels ? *(char**)info->fileName : info->fileName);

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
    }
}

#endif
