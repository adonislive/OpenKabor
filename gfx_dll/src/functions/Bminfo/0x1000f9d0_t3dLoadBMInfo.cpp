/* 0x1000f9d0 _t3dLoadBMInfo: loads a bitmap's picture; gives 0, -49858 when its file isn't there or Direct3D can't make a texture of it,
   or the error of _t3dFastFileReadMipData 0x10072a40. With bDataOnly it only reads the picture into memory, for the map of a detail
   palette, and makes no texture. Else it puts it on the card: the texture is taken from a bitmap of the same file that is already on the
   card, else, for a file in a pack, from the texture cache, else made from the pack or a file of its own, and the picture's kind (BMP,
   DDS, other) chooses the format of the texture; a file outside a pack counts as another kind.
   With bMipMapped a BMP or DDS from a pack that is more than 32 wide or high gets smaller levels, if the device's bAutoMipMap is on; a BMP
   goes to the card upside down (biHeight), and its see-through color is color 0 of its palette or none; and the new texture goes into
   the list where other bitmaps of the same file find it (one from the texture cache always goes in). Without it the see-through color of a
   BMP is 0xFFFF00FF, and a 16-bit one too big for the card is cut into six textures of 256 by 256. TextureQuality 2 halves a compressed
   DDS from a pack that is more than 8 wide and high, 3 quarters one that is more than 16.
   The DLL's own mistake: a DDS from a pack that is not compressed gets no depth here, and how it is loaded then goes by image.Format, which
   nothing has set.
   Only one file is ever opened: of a list of names (extraLevels) it would take the first, but nothing makes such a list. The name is the
   one its own messages give; the file is named without the leading underscore. */
#include "Bminfo.h"
#include "texcache.h"
#include "ddraw.h"
#include <stdio.h>
#include <stdlib.h>

extern "C" {
extern int g_iTextureQuality;                                                                                       /* 0x100da1a8 */
int t3dFastFileGetEOF(FastFile* file);                                                                              /* 0x1002a580 */
int _t3dFastFileReadMipData(int count, char** names, T3D_tagBMINFO* texture, FastFilePack* pack, int bMipMapped);   /* 0x10072a40 */
DWORD _t3dGetDibInfoHeaderSize(BYTE* dib);                                                                          /* 0x10072580 */
void __cdecl _t3dAddToLoadedArray(T3D_tagBMINFO* info);                                                             /* 0x100105b0 */
int __cdecl ftxtdebug(const char* format, ...);                                                                     /* 0x10010d70 */
}

extern "C" int __cdecl _t3dLoadBMInfo(T3D_WORLD* world, T3D_tagBMINFO* info, int bMipMapped, int bDataOnly)   /* 0x1000f9d0 */
{
    int result = 0;
    D3DCOLOR colorKey = 0;
    D3DFORMAT format;
    UINT width = 0;
    UINT height = 0;
    char* name;
    int i;
    HRESULT hr;
    UINT levels;
    char error[256];

    if (info->imageData) {
        t3dFreeMemory(info->imageData);
        info->imageData = 0;
    }
    if (!bDataOnly) {
        i = findLoadedTexture(info->extraLevels ? *(char**)info->fileName : info->fileName);
        if (i > -1 && i < s_iMaxLoadedD3DT8s && s_aLoadedD3DT8[i].useCount > 0) {
            s_aLoadedD3DT8[i].useCount++;
            info->texture = s_aLoadedD3DT8[i].texture;
            info->width = s_aLoadedD3DT8[i].width;
            info->height = s_aLoadedD3DT8[i].height;
            info->textureWidth = s_aLoadedD3DT8[i].textureWidth;
            info->textureHeight = s_aLoadedD3DT8[i].textureHeight;
            info->depth = s_aLoadedD3DT8[i].depth;
            info->imageDataSize = s_aLoadedD3DT8[i].imageDataSize;
            return 0;
        }

        if (info->packFile && TryReadFromTextureCache(info)) {
            D3DSURFACE_DESC desc;

            info->texture->GetLevelDesc(0, &desc);
            info->width = desc.Width;
            info->height = desc.Height;
            info->textureWidth = info->width;
            info->textureHeight = info->height;
            info->extraLevels = 0;
            info->imageDataSize = desc.Size;
            info->imageData = 0;
            if (bMipMapped == 1 && _t3dgGlobals.device.bAutoMipMap == 1)
                info->flags |= 0x80000000;
            g_iMemoryUsedForGlobalTextures += desc.Size;
            g_iMemoryUsedForZoneTextures += desc.Size;
            g_iNumberOfTexturesGlobal++;
            g_iNumberOfTexturesZone++;
            _t3dAddToLoadedArray(info);
            return 0;
        }

        name = info->extraLevels ? *(char**)info->fileName : info->fileName;
        if (info->packFile) {
            FastFile* file = t3dFastFileOpen(info->packFile, name);

            if (!file) {
                ftxtdebug("_t3dLoadBMInfo: unable to load \"%s\" (not found)\n", info->fileName);
                result = -49858;
                goto done;
            }
            info->imageDataSize = t3dFastFileGetEOF(file);
            if (info->imageDataSize == -1) {
                ftxtdebug("_t3dLoadBMInfo: unable to load \"%s\" (invalid size)\n", info->fileName);
                result = -49858;
                goto done;
            }
            info->imageData = t3dAllocateMemory(info->imageDataSize);
            t3dFastFileRead(file, info->imageData, info->imageDataSize);
            t3dFastFileClose(file);
        } else {
            FILE* fp = fopen(name, "rb");

            if (!fp) {
                ftxtdebug("_t3dLoadBMInfo: unable to load \"%s\" (not found)\n", name);
                result = -49858;
                goto done;
            }
            fseek(fp, 0, SEEK_END);
            info->imageDataSize = ftell(fp);
            if (info->imageDataSize == -1) {
                ftxtdebug("_t3dLoadBMInfo: unable to load \"%s\" (invalid size)\n", info->fileName);
                result = -49858;
                goto done;
            }
            fseek(fp, 0, SEEK_SET);
            info->imageData = t3dAllocateMemory(info->imageDataSize);
            fread(info->imageData, info->imageDataSize, 1, fp);
            fclose(fp);
        }

        if (info->packFile) {
            BITMAPFILEHEADER* file = (BITMAPFILEHEADER*)info->imageData;

            if (file->bfType == *(WORD*)"BM") {
                BITMAPINFOHEADER* header = (BITMAPINFOHEADER*)(file + 1);

                colorKey = 0;
                info->depth = header->biBitCount;
                if (info->depth == 8) {
                    RGBQUAD* palette = (RGBQUAD*)((BYTE*)header + _t3dGetDibInfoHeaderSize((BYTE*)header));

                    if (palette->rgbRed >= 0xF0 && palette->rgbGreen <= 0x10 && palette->rgbBlue >= 0xF0)
                        colorKey = *(D3DCOLOR*)palette | 0xFF000000;
                    else {
                        /* color 0 is see-through when both pixels of one of these pairs have it: the first two of the first row, and
                           the last two of the first row, of the last row and of the row next to the last */
                        BYTE firstRowLast = ((BYTE*)info->imageData)[file->bfOffBits + header->biWidth - 1];
                        BYTE firstRowLastButOne = ((BYTE*)info->imageData)[file->bfOffBits + header->biWidth - 2];
                        BYTE lastRowLast = ((BYTE*)info->imageData)[file->bfOffBits + abs(header->biHeight) * header->biWidth - 1];
                        BYTE lastRowLastButOne = ((BYTE*)info->imageData)[file->bfOffBits + abs(header->biHeight) * header->biWidth - 2];
                        BYTE nextToLastRowLast = ((BYTE*)info->imageData)[file->bfOffBits + (abs(header->biHeight) - 1) * header->biWidth - 1];
                        BYTE nextToLastRowLastButOne = ((BYTE*)info->imageData)[file->bfOffBits + (abs(header->biHeight) - 1) * header->biWidth - 2];

                        if (!((((BYTE*)info->imageData)[file->bfOffBits] || ((BYTE*)info->imageData)[file->bfOffBits + 1])
                              && (firstRowLast || firstRowLastButOne) && (lastRowLast || lastRowLastButOne)
                              && (nextToLastRowLast || nextToLastRowLastButOne)))
                            colorKey = *(D3DCOLOR*)palette | 0xFF000000;
                    }
                }
                width = info->width = header->biWidth;
                height = info->height = abs(header->biHeight);
                info->textureWidth = info->width;
                info->textureHeight = info->height;
                if (bMipMapped == 1)
                    header->biHeight = -header->biHeight;
            } else if (!strncmp((char*)file, "DDS", 3)) {
                DDSURFACEDESC2 dds = *(DDSURFACEDESC2*)((char*)info->imageData + 4);

                if ((dds.ddpfPixelFormat.dwFlags & DDPF_FOURCC) == DDPF_FOURCC) {
                    if (dds.ddpfPixelFormat.dwFourCC == MAKEFOURCC('D', 'X', 'T', '1'))
                        info->depth = 0x29;
                    else if (dds.ddpfPixelFormat.dwFourCC == MAKEFOURCC('D', 'X', 'T', '3'))
                        info->depth = 0x2B;
                    else if (dds.ddpfPixelFormat.dwFourCC == MAKEFOURCC('D', 'X', 'T', '5'))
                        info->depth = 0x2D;
                }
                width = info->width = dds.dwWidth;
                height = info->height = dds.dwHeight;
                if (g_iTextureQuality == 2) {
                    if (info->width > 8 && info->height > 8) {
                        info->width >>= 1;
                        info->height >>= 1;
                    }
                } else if (g_iTextureQuality == 3) {
                    if (info->width > 16 && info->height > 16) {
                        info->width >>= 2;
                        info->height >>= 2;
                    }
                }
            } else
                info->depth = 0x28;
        } else {
            info->depth = 99;
            colorKey = 0xFFFF00FF;
        }
    } else {
        result = _t3dFastFileReadMipData(info->extraLevels + 1, info->extraLevels ? (char**)info->fileName : &info->fileName,
                                         info, info->packFile, bMipMapped);
        if (result) {
            ftxtdebug("_t3dLoadBMInfo: unable to load \"%s\" \n", info->fileName);
            goto done;
        }
        info->textureWidth = info->width;
        info->textureHeight = info->height;
        g_iMemoryUsedForZoneTextures += info->imageDataSize;
        g_iNumberOfTexturesZone++;
        g_iMemoryUsedForGlobalTextures += info->imageDataSize;
        g_iNumberOfTexturesGlobal++;
    }
    if (bDataOnly)
        return result;

    {                                   /* a block of its own: with `image` declared at the top the code differs */
        D3DXIMAGE_INFO image;

        if (bMipMapped == 1 && _t3dgGlobals.device.bAutoMipMap == 1 && info->depth != 99)
            info->flags |= 0x80000000;

        format = D3DFMT_A1R5G5B5;
        image.Width = width;
        image.Height = height;
        image.MipLevels = 1;
        if ((unsigned int)info->depth < 0x28) {
            image.Depth = info->depth;
            if (info->depth == 8)
                image.Format = D3DFMT_P8;
            else if (info->depth == 16)
                image.Format = D3DFMT_A1R5G5B5;
            else if (info->depth == 24)
                image.Format = D3DFMT_R8G8B8;
            else if (info->depth == 32)
                image.Format = D3DFMT_A8R8G8B8;
            if (g_bUseD3DCompressedTextures == 1 && info->width >= 4 && info->height >= 4)
                format = D3DFMT_DXT3;
        } else {
            image.Depth = 0;
            switch (info->depth) {
            case 0x29:
                format = image.Format = D3DFMT_DXT1;
                break;
            case 0x2B:
                format = image.Format = D3DFMT_DXT3;
                break;
            case 0x2D:
                format = image.Format = D3DFMT_DXT5;
                break;
            case 99:
                image.Format = (D3DFORMAT)0;
                if (_t3dgGlobals.device.bDXT3 == 1)
                    format = D3DFMT_DXT3;
                else
                    format = _t3dgGlobals.device.bA4R4G4B4 == 1 ? D3DFMT_A4R4G4B4 : D3DFMT_A1R5G5B5;
                break;
            default:
                image.Format = (D3DFORMAT)0;
                format = D3DFMT_A8R8G8B8;
                break;
            }
        }
        if (!(info->flags & 0x80000000) || (info->width <= 32 && info->height <= 32))
            levels = 1;
        else
            levels = D3DX_DEFAULT;

        if (image.Depth == 0) {
            if (image.Format == 0) {
                hr = D3DXCreateTextureFromFileInMemoryEx(_t3dgGlobals.device.pD3DDevice8, info->imageData, info->imageDataSize, D3DX_DEFAULT,
                                                         D3DX_DEFAULT, 1, 0, format, D3DPOOL_MANAGED, D3DX_FILTER_NONE, D3DX_FILTER_BOX,
                                                         colorKey, &image, NULL, &info->texture);
                info->width = 0;
            } else {
                if (g_iTextureQuality == 3)
                    hr = D3DXCreateTextureFromFileInMemoryEx(_t3dgGlobals.device.pD3DDevice8, info->imageData, info->imageDataSize,
                                                             info->width, info->height, levels, 0, format, D3DPOOL_MANAGED,
                                                             D3DX_FILTER_TRIANGLE, D3DX_FILTER_BOX, colorKey, &image, NULL, &info->texture);
                else if (g_iTextureQuality == 2)
                    hr = D3DXCreateTextureFromFileInMemoryEx(_t3dgGlobals.device.pD3DDevice8, info->imageData, info->imageDataSize,
                                                             info->width, info->height, levels, 0, format, D3DPOOL_MANAGED,
                                                             D3DX_FILTER_BOX, D3DX_FILTER_BOX, colorKey, &image, NULL, &info->texture);
                else
                    hr = D3DXCreateTextureFromFileInMemoryEx(_t3dgGlobals.device.pD3DDevice8, info->imageData, info->imageDataSize,
                                                             D3DX_DEFAULT, D3DX_DEFAULT, levels, 0, format, D3DPOOL_MANAGED,
                                                             D3DX_FILTER_NONE, D3DX_FILTER_BOX, colorKey, &image, NULL, &info->texture);
                WriteCachedTexture(info, hr);
            }
        } else if (bMipMapped == 1) {
            hr = D3DXCreateTextureFromFileInMemoryEx(_t3dgGlobals.device.pD3DDevice8, info->imageData, info->imageDataSize, D3DX_DEFAULT,
                                                     D3DX_DEFAULT, levels, 0, format, D3DPOOL_MANAGED, D3DX_FILTER_TRIANGLE,
                                                     D3DX_FILTER_BOX, colorKey, &image, NULL, &info->texture);
            WriteCachedTexture(info, hr);
        } else if (_t3dgGlobals.device.caps.MaxTextureWidth >= info->width && _t3dgGlobals.device.caps.MaxTextureHeight >= info->height
                   && ((info->width <= 256 && info->height <= 256)
                       || !(_t3dgGlobals.device.caps.TextureCaps & D3DPTEXTURECAPS_SQUAREONLY))) {
            hr = D3DXCreateTextureFromFileInMemoryEx(_t3dgGlobals.device.pD3DDevice8, info->imageData, info->imageDataSize, D3DX_DEFAULT,
                                                     D3DX_DEFAULT, 1, 0, format, D3DPOOL_MANAGED, D3DX_FILTER_NONE, D3DX_FILTER_BOX,
                                                     0xFFFF00FF, &image, NULL, &info->texture);
            WriteCachedTexture(info, hr);
        } else if (info->depth != 16) {
            hr = D3DXCreateTextureFromFileInMemoryEx(_t3dgGlobals.device.pD3DDevice8, info->imageData, info->imageDataSize, D3DX_DEFAULT,
                                                     D3DX_DEFAULT, 1, 0, format, D3DPOOL_MANAGED, D3DX_FILTER_TRIANGLE, D3DX_FILTER_BOX,
                                                     0xFFFF00FF, &image, NULL, &info->texture);
            WriteCachedTexture(info, hr);
        } else {
            DWORD offset = ((BITMAPFILEHEADER*)info->imageData)->bfOffBits;
            UINT size = offset + 0x20000;
            BYTE* tile = (BYTE*)t3dAllocateMemory(size);
            int tileWidth = info->width;
            WORD* to = (WORD*)(tile + offset);
            BYTE* from = offset + (BYTE*)info->imageData;
            int tileHeight = info->height;
            int ty, tx, row, y, x;
            int n;

            if (!info->textures)
                info->textures = (IDirect3DTexture8**)t3dAllocateMemory(0x18);
            memcpy(tile, info->imageData, offset);
            ((BITMAPFILEHEADER*)tile)->bfSize = size;
            ((BITMAPINFOHEADER*)(tile + sizeof(BITMAPFILEHEADER)))->biWidth = 256;
            ((BITMAPINFOHEADER*)(tile + sizeof(BITMAPFILEHEADER)))->biHeight = 256;
            for (ty = 0, n = 0; ty < 2; ty++) {
                for (tx = 0; tx < 3; tx++, n++) {
                    for (x = 0; x < 256 * 256; x++)
                        to[x] = 0x7C1F;
                    for (row = 255, y = tileHeight - ty * 256 - 1; row >= 0; row--, y--) {
                        WORD* pixel;
                        int source;

                        if (y < 0)
                            break;
                        pixel = to + row * 256;
                        source = y * tileWidth + tx * 256;
                        for (x = 0; x < 256; x++, source++, pixel++) {
                            if (tx * 256 + x >= tileWidth)
                                break;
                            *pixel = ((WORD*)from)[source];
                        }
                    }
                    hr = D3DXCreateTextureFromFileInMemoryEx(_t3dgGlobals.device.pD3DDevice8, tile, size, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0,
                                                             format, D3DPOOL_MANAGED, D3DX_FILTER_TRIANGLE, D3DX_FILTER_BOX, 0xFFFF00FF,
                                                             NULL, NULL, &info->textures[n]);
                    WriteCachedTexture(NULL, -1);
                    if (hr < 0) {
                        result = -49858;
                        goto done;
                    }
                }
            }
            t3dFreeMemory(tile);
        }

        if (hr < 0) {
            D3DXGetErrorStringA(hr, error, sizeof(error));
            ftxtdebug("_t3dLoadBMInfo: unable to load \"%s\"  D3DX Error:%s \n", info->fileName, error);
            result = -49858;
            goto done;
        }
        if (info->texture) {
            D3DSURFACE_DESC level;

            info->texture->GetLevelDesc(0, &level);
            info->textureWidth = level.Width;
            info->textureHeight = level.Height;
            info->imageDataSize = level.Size;
            if (info->width == 0) {
                memcpy(&info->width, &info->textureWidth, 2 * sizeof(info->width));   /* width and height at once */
                g_iMemoryUsedForUITextures += level.Size;
                g_iNumberOfTexturesUI++;
            } else {
                g_iMemoryUsedForZoneTextures += level.Size;
                g_iNumberOfTexturesZone++;
            }
            g_iMemoryUsedForGlobalTextures += level.Size;
            g_iNumberOfTexturesGlobal++;
            if (bMipMapped == 1)
                _t3dAddToLoadedArray(info);
        } else if (info->textures) {
            info->width = 0x300;
            info->height = 0x200;
        }
    }

done:
    if (info->imageData) {
        t3dFreeMemory(info->imageData);
        info->imageData = 0;
    }
    return result;
}
