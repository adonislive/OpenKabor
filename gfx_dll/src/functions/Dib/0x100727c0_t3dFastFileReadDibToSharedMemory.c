/* 0x100727c0 _t3dFastFileReadDibToSharedMemory (the name is ours, after the clients' _t3dFastFileReadDib; loadDibFromFile here before): an
   8-bit picture from a pack file into shared memory named after the texture's tag; memory of that name that is there already is used as it
   is. Its handle is not kept, so it stays until the program ends. Gives 0, or -1: not there, -3: no BMP, -4: more than 100 MB, -6: a
   header it does not take, -7: no shared memory. -2 and -5 would be a file that cannot be read, but t3dFastFileRead 0x1002a320 gives no
   error for that. After -6 and -7 the picture's own memory is not freed: the DLL's own mistake. */
// COMPILE_FLAGS: /O2
#include "Dib.h"

int _t3dFastFileReadDibToSharedMemory(FastFilePack* pack, char* name, T3D_tagBMINFO* texture)
{
    BITMAPFILEHEADER header;
    HANDLE mapping;
    BYTE* dib;
    DWORD size, left, offset, headerSize;
    FastFile* file;
    WORD part;
    int result;

    file = t3dFastFileOpen(pack, name);
    if (file == NULL) {
        result = -1;
        goto out;
    }
    if (t3dFastFileRead(file, &header, sizeof(BITMAPFILEHEADER)) != 1) {
        t3dFastFileClose(file);
        result = -2;
        goto out;
    }
    if (header.bfType != *(WORD*)"BM") {
        t3dFastFileClose(file);
        result = -3;
        goto out;
    }
    left = header.bfSize - sizeof(BITMAPFILEHEADER);
    dib = (BYTE*)t3dAllocateMemory(left);
    size = left;
    if (dib == NULL) {
        t3dFastFileClose(file);
        result = -4;
        goto out;
    }
    offset = 0;
    while (left > 0) {
        part = (WORD)min(32768ul, left);
        if (t3dFastFileRead(file, dib + offset, part) != 1) {
            t3dFastFileClose(file);
            t3dFreeMemory(dib);
            result = -5;
            goto out;
        }
        left -= part;
        offset += part;
    }
    t3dFastFileClose(file);

    headerSize = GetDibInfoHeaderSize(dib);
    if (headerSize < 12 || (headerSize > 12 && headerSize < 16)) {     /* 12: a BITMAPCOREHEADER; all others have 16 or more */
        result = -6;
        goto out;
    }

    result = t3dAttachSharedMemory(&mapping, (void**)&texture->imageData, texture->tag);
    if (result == 0) {
        texture->width = GetDibWidth(dib);
        texture->height = GetDibHeight(dib);
    } else {
        result = t3dCreateSharedMemory(&mapping, (void**)&texture->imageData, size, texture->tag);
        if (result != 0) {
            result = -7;
            goto out;
        }
        texture->width = GetDibWidth(dib);
        texture->height = GetDibHeight(dib);
        memcpy(texture->imageData, GetDibBitsAddr(dib), texture->height * texture->width);
    }
    t3dFreeMemory(dib);
out:
    return result;
}
