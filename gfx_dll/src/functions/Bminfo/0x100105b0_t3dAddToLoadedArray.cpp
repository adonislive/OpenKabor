/* 0x100105b0 _t3dAddToLoadedArray: a texture just loaded goes into the first free place of s_aLoadedD3DT8, for other bitmaps of
   the same file. A name of more than 31 characters is cut and never found again: the DLL's own mistake. The texture is let go with its
   bitmap all the same (t3dUndefineBMInfo 0x10010680), but its place here stays taken. Of the game's world files soldunga.wld has such
   names, five of them. */
#include "Bminfo.h"

extern "C" void __cdecl _t3dAddToLoadedArray(T3D_tagBMINFO* info)   /* 0x100105b0 */
{
    int i;
    char* name;

    if (!info->textures && info->texture && info->fileName) {
        for (i = 0; i < s_iMaxLoadedD3DT8s; i++)
            if (!s_aLoadedD3DT8[i].useCount)
                break;
        if (info->extraLevels)
            name = *(char**)info->fileName;
        else
            name = info->fileName;
        strncpy(s_aLoadedD3DT8[i].fileName, name, 31);
        s_aLoadedD3DT8[i].texture = info->texture;
        s_aLoadedD3DT8[i].width = info->width;
        s_aLoadedD3DT8[i].height = info->height;
        s_aLoadedD3DT8[i].textureWidth = info->textureWidth;
        s_aLoadedD3DT8[i].textureHeight = info->textureHeight;
        s_aLoadedD3DT8[i].depth = info->depth;
        s_aLoadedD3DT8[i].imageDataSize = info->imageDataSize;
        s_aLoadedD3DT8[i].useCount = 1;
        if (i == s_iMaxLoadedD3DT8s)
            s_iMaxLoadedD3DT8s++;
    }
}
