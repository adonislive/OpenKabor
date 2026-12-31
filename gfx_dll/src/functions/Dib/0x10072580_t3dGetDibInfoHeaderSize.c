/* 0x10072580 _t3dGetDibInfoHeaderSize: the size of the picture's header, as the header itself says. */
// COMPILE_FLAGS: /O2
#include "Dib.h"

DWORD _t3dGetDibInfoHeaderSize(BYTE* dib)
{
    return ((BITMAPINFOHEADER*)dib)->biSize;
}
