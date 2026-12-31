/* 0x100726f0 _t3dFastFileReadDib: the same as _t3dReadDib from a pack file. The read of the picture is not tested, so a file that
   ends too early goes unnoticed: the DLL's own mistake. */
// COMPILE_FLAGS: /O2
#include "Dib.h"

BYTE* _t3dFastFileReadDib(FastFilePack* pack, char* name)
{
    BITMAPFILEHEADER header;
    BYTE* dib;
    DWORD size, headerSize;
    FastFile* file;

    file = t3dFastFileOpen(pack, name);
    if (file == NULL)
        return NULL;
    if (t3dFastFileRead(file, &header, sizeof(BITMAPFILEHEADER)) != 1) {
        t3dFastFileClose(file);
        return NULL;
    }
    if (header.bfType != *(WORD*)"BM") {
        t3dFastFileClose(file);
        return NULL;
    }
    size = header.bfSize - sizeof(BITMAPFILEHEADER);
    dib = (BYTE*)t3dAllocateMemory(size);
    if (dib == NULL) {
        t3dFastFileClose(file);
        return NULL;
    }
    t3dFastFileRead(file, dib, size);
    t3dFastFileClose(file);

    headerSize = GetDibInfoHeaderSize(dib);
    if (headerSize < 12 || (headerSize > 12 && headerSize < 16)) {     /* 12: a BITMAPCOREHEADER; all others have 16 or more */
        t3dFreeMemory(dib);
        return NULL;
    }
    return dib;
}
