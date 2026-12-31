/* 0x10072590 _t3dReadDib: reads a .bmp file from the disk into memory, without its file header; the caller frees that. Gives 0 when the file
   can't be opened or read, is no BMP, has a header of a size this function doesn't take, or is more than 100 MB by its own number. */
// COMPILE_FLAGS: /O2
#include "Dib.h"

BYTE* _t3dReadDib(char* name)
{
    BITMAPFILEHEADER header;
    BYTE* dib;
    DWORD size, offset, headerSize;
    int file;
    WORD part;

    if (-1 == (file = _lopen(name, OF_READ | OF_SHARE_DENY_WRITE)))
        return NULL;
    if (_lread(file, &header, sizeof(BITMAPFILEHEADER)) != sizeof(BITMAPFILEHEADER)) {
        _lclose(file);
        return NULL;
    }
    if (header.bfType != *(WORD*)"BM") {
        _lclose(file);
        return NULL;
    }
    size = header.bfSize - sizeof(BITMAPFILEHEADER);
    dib = (BYTE*)t3dAllocateMemory(size);
    if (dib == NULL) {
        _lclose(file);
        return NULL;
    }
    offset = 0;
    while (size > 0) {
        part = (WORD)min(32768ul, size);
        if (part != _lread(file, dib + offset, part)) {
            _lclose(file);
            t3dFreeMemory(dib);
            return NULL;
        }
        size -= part;
        offset += part;
    }
    _lclose(file);

    headerSize = GetDibInfoHeaderSize(dib);
    if (headerSize < 12 || (headerSize > 12 && headerSize < 16)) {     /* 12: a BITMAPCOREHEADER; all others have 16 or more */
        t3dFreeMemory(dib);
        return NULL;
    }
    return dib;
}
