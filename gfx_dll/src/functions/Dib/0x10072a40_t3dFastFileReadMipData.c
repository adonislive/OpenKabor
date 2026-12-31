/* 0x10072a40 _t3dFastFileReadMipData: a picture for a texture from a .dds or a .bmp file, in a pack file or on the disk. Gives 0, or an error:
   -49748: not there; -49747: cannot be read, or of a kind it does not take (a .dds compressed other than as DXT1, DXT3 or DXT5, a BMP
   with other than 8 or 16 bits, a file that begins with "DD" but not with "DDS "); -49746: neither a .dds nor a BMP; -49745: a BMP header
   it does not take; -49855: a picture or a BMP header of more than 100 MB by the file's own numbers (t3dAllocateMemory 0x10081140 refuses
   that; without memory it ends the program).
   Only the first name is read; count and bMipMapped are not used. The function's name stands in its own message, which is made but
   shown nowhere.
   The DLL's own mistakes: after a read error in the picture it frees that but leaves imageData, which _t3dLoadBMInfo frees again (only
   for a file on the disk: t3dFastFileRead 0x1002a320 gives no error when a pack has too little); after -49745 the file stays open and the
   header is not freed; the size of a .dds that is not compressed is never set when it has other than 4, 8, 16, 24 or 32 bits; the depth
   of a BMP with the short header of 12 bytes (BITMAPCOREHEADER) is read behind that header, out of its palette; and a file name of more
   than 435 characters would run over that message. */
// COMPILE_FLAGS: /O2
#include "Dib.h"
#include <ddraw.h>
#include <stdio.h>

int _t3dFastFileReadMipData(int count, char** names, T3D_tagBMINFO* texture, FastFilePack* pack, int bMipMapped)
{
    BITMAPFILEHEADER header;
    DDSURFACEDESC2 surface;
    char message[512];
    DWORD size, offset, headerSize, width, height;
    int result = 0;
    DWORD magic = 0;
    int depth, dds;
    FastFile* file;
    FILE* fp;
    BYTE* dib;
    BYTE* bits;
    BYTE* to;
    BYTE* end;
    BYTE* from;
    DWORD colors;
    WORD part;

    if (pack) {
        file = t3dFastFileOpen(pack, names[0]);
        if (file == NULL) {
            result = -49748;
            goto out;
        }
        if (!t3dFastFileRead(file, &magic, 2)) {
            t3dFastFileClose(file);
            result = -49747;
            goto out;
        }
        if ((WORD)magic == 0x4444) {        /* "DD": a .dds begins with "DDS " */
            dds = TRUE;
        } else {
            dds = FALSE;
            header.bfType = (WORD)magic;
            if (!t3dFastFileRead(file, &header.bfSize, 12)) {
                t3dFastFileClose(file);
                result = -49747;
                goto out;
            }
        }
    } else {
        fp = fopen(names[0], "rb");
        if (fp == NULL) {
            result = -49748;
            goto out;
        }
        if (fread(&magic, 1, 2, fp) != 2) {
            fclose(fp);
            result = -49747;
            goto out;
        }
        if ((WORD)magic == 0x4444) {        /* "DD": a .dds begins with "DDS " */
            dds = TRUE;
        } else {
            dds = FALSE;
            header.bfType = (WORD)magic;
            if (fread(&header.bfSize, 1, 12, fp) != 12) {
                fclose(fp);
                result = -49747;
                goto out;
            }
        }
    }
    if (dds) {
        if (pack) {
            if (!t3dFastFileRead(file, &magic, 2)) {
                t3dFastFileClose(file);
                result = -49747;
                goto out;
            }
            if ((WORD)magic != 0x2053) {    /* "S " */
                t3dFastFileClose(file);
                result = -49747;
                goto out;
            }
        } else {
            if (fread(&magic, 1, 2, fp) != 2) {
                fclose(fp);
                result = -49747;
                goto out;
            }
            if ((WORD)magic != 0x2053) {    /* "S " */
                fclose(fp);
                result = -49747;
                goto out;
            }
        }
        if (pack) {
            if (!t3dFastFileRead(file, &surface, sizeof(DDSURFACEDESC2))) {
                t3dFastFileClose(file);
                result = -49747;
                goto out;
            }
        } else {
            if (fread(&surface, 1, sizeof(DDSURFACEDESC2), fp) != sizeof(DDSURFACEDESC2)) {
                fclose(fp);
                result = -49747;
                goto out;
            }
        }
        texture->width = surface.dwWidth;
        texture->height = surface.dwHeight;
        texture->depth = surface.ddpfPixelFormat.dwRGBBitCount;
        texture->paletteColorCount = 0;
        if ((surface.ddpfPixelFormat.dwFlags & DDPF_FOURCC) == DDPF_FOURCC) {
            if (surface.ddpfPixelFormat.dwFourCC == FOURCC_DXT1) {
                size = surface.dwLinearSize;
                texture->imageDataSize = size;
                texture->depth = 0x29;      /* DXT1, DXT3 and DXT5: T3dbminfo.h */
            } else if (surface.ddpfPixelFormat.dwFourCC == FOURCC_DXT3) {
                size = surface.dwLinearSize;
                texture->imageDataSize = size;
                texture->depth = 0x2b;
            } else if (surface.ddpfPixelFormat.dwFourCC == FOURCC_DXT5) {
                size = surface.dwLinearSize;
                texture->imageDataSize = size;
                texture->depth = 0x2d;
            } else {
                if (pack) {
                    t3dFastFileClose(file);
                    result = -49747;
                    goto out;
                } else {
                    fclose(fp);
                    result = -49747;
                    goto out;
                }
            }
        } else {
            switch (surface.ddpfPixelFormat.dwRGBBitCount) {
            case 4:
                size = surface.dwWidth / 2 * surface.dwHeight;
                break;
            case 8:
                size = surface.dwWidth * surface.dwHeight;
                break;
            case 16:
                size = surface.dwWidth * surface.dwHeight * 2;
                break;
            case 24:
                size = surface.dwWidth * surface.dwHeight * 3;
                break;
            case 32:
                size = surface.dwWidth * surface.dwHeight * 4;
                break;
            }
            texture->imageDataSize = size;
        }
        bits = (BYTE*)t3dAllocateMemory(size);
        texture->imageData = bits;
        if (bits == NULL) {
            if (pack)
                t3dFastFileClose(file);
            else
                fclose(fp);
            result = -49855;
            goto out;
        }
        if (pack) {
            offset = 0;
            while (size > 0) {
                part = (WORD)min(32768ul, size);
                if (!t3dFastFileRead(file, bits + offset, part)) {
                    t3dFastFileClose(file);
                    t3dFreeMemory(bits);
                    result = -49747;
                    goto out;
                }
                size -= part;
                offset += part;
            }
            t3dFastFileClose(file);
        } else {
            offset = 0;
            while (size > 0) {
                part = (WORD)min(32768ul, size);
                if (fread(bits + offset, 1, part, fp) != part) {
                    fclose(fp);
                    t3dFreeMemory(texture->imageData);
                    result = -49747;
                    goto out;
                }
                size -= part;
                offset += part;
            }
            fclose(fp);
        }
        goto out;
    }
    if (header.bfType != *(WORD*)"BM") {
        if (pack)
            t3dFastFileClose(file);
        else
            fclose(fp);
        result = -49746;
        goto out;
    }
    headerSize = header.bfOffBits - sizeof(BITMAPFILEHEADER);
    dib = (BYTE*)t3dAllocateMemory(headerSize);
    if (dib == NULL) {
        if (pack)
            t3dFastFileClose(file);
        else
            fclose(fp);
        result = -49855;
        goto out;
    }
    if (pack) {
        if (t3dFastFileRead(file, dib, headerSize) != 1) {
            t3dFreeMemory(dib);
            t3dFastFileClose(file);
            result = -49747;
            goto out;
        }
    } else {
        if (fread(dib, 1, headerSize, fp) != headerSize) {
            t3dFreeMemory(dib);
            fclose(fp);
            result = -49747;
            goto out;
        }
    }
    headerSize = GetDibInfoHeaderSize(dib);
    if (headerSize < 12 || (headerSize > 12 && headerSize < 16)) {     /* 12: a BITMAPCOREHEADER; all others have 16 or more */
        result = -49745;
        goto out;
    }
    width = GetDibWidth(dib);
    texture->width = width;
    height = GetDibHeight(dib);
    texture->height = height;
    depth = ((BITMAPINFOHEADER*)dib)->biBitCount;
    texture->depth = depth;
    texture->paletteColorCount = 0;
    if (depth != 8 && depth != 16) {
        if (pack)
            t3dFastFileClose(file);
        else
            fclose(fp);
        t3dFreeMemory(dib);
        sprintf(message, "_t3dFastFileReadMipData: Invalid bitmap depth (must be 8 or 16 bit). FILE: %s\n", names[0]);
        result = -49747;
        goto out;
    }
    if (depth == 8) {
        colors = _t3dDIBNumColors(dib);
        if (colors > 256)
            colors = 256;
        texture->paletteColorCount = colors;
        if (colors > 0) {
            texture->palette = (RGBQUAD*)t3dAllocateMemory(colors * sizeof(RGBQUAD));
            if (texture->palette != NULL) {
                to = (BYTE*)texture->palette;
                from = dib + GetDibInfoHeaderSize(dib);
                end = to + colors * sizeof(RGBQUAD);
                while (to < end) {              /* red, green, blue: in the file blue comes first */
                    to[0] = from[2];
                    to[1] = from[1];
                    to[2] = from[0];
                    from += sizeof(RGBQUAD);
                    to += sizeof(RGBQUAD);
                }
            } else {
                if (pack)
                    t3dFastFileClose(file);
                else
                    fclose(fp);
                t3dFreeMemory(dib);
                result = -49747;
                goto out;
            }
        } else {
            texture->palette = NULL;
        }
    }
    t3dFreeMemory(dib);
    switch (depth) {
    case 8:
        size = height * width;
        break;
    case 16:
        size = height * width * 2;
        break;
    }
    texture->imageDataSize = size;
    bits = (BYTE*)t3dAllocateMemory(size);
    texture->imageData = bits;
    if (bits == NULL) {
        if (pack)
            t3dFastFileClose(file);
        else
            fclose(fp);
        result = -49855;
        goto out;
    }
    if (pack) {
        offset = 0;
        while (size > 0) {
            part = (WORD)min(32768ul, size);
            if (!t3dFastFileRead(file, bits + offset, part)) {
                t3dFastFileClose(file);
                t3dFreeMemory(bits);
                result = -49747;
                goto out;
            }
            size -= part;
            offset += part;
        }
        t3dFastFileClose(file);
    } else {
        offset = 0;
        while (size > 0) {
            part = (WORD)min(32768ul, size);
            if (fread(bits + offset, 1, part, fp) != part) {
                fclose(fp);
                t3dFreeMemory(texture->imageData);
                result = -49747;
                goto out;
            }
            size -= part;
            offset += part;
        }
        fclose(fp);
    }
out:
    return result;
}
