/* Dib.h -- pictures from files. "Dib" is a hint from the Mac client's file list (SRC/support/Dib.c); nothing in this DLL names the file.
   The reading functions follow Charles Petzold's ReadDib, GetDibInfoHeaderSize, GetDibWidth, GetDibHeight and GetDibBitsAddr
   ("Programming Windows"). */
#ifndef DIB_H
#define DIB_H
#include <windows.h>
#include "T3dbminfo.h"

typedef struct FastFilePack FastFilePack;                                       /* an open pack file */
typedef struct FastFile FastFile;                                               /* an open file inside it */

FastFile* t3dFastFileOpen(FastFilePack* pack, const char* name);                /* 0x1002a150 */
int t3dFastFileClose(FastFile* file);                                           /* 0x1002a2e0 */
int t3dFastFileRead(FastFile* file, void* to, int size);                        /* 0x1002a320 */
void* t3dAllocateMemory(unsigned int size);                                     /* 0x10081140 */
void t3dFreeMemory(void* memory);                                               /* 0x100813a0 */
int t3dCreateSharedMemory(HANDLE* mapping, void** view, unsigned int size, const char* name); /* 0x10081050 */
int t3dAttachSharedMemory(HANDLE* mapping, void** view, const char* name);      /* 0x100810a0 */

static __inline DWORD GetDibInfoHeaderSize(BYTE* dib)
{
    return ((BITMAPINFOHEADER*)dib)->biSize;
}

static __inline DWORD GetDibWidth(BYTE* dib)
{
    if (GetDibInfoHeaderSize(dib) == sizeof(BITMAPCOREHEADER))
        return ((BITMAPCOREHEADER*)dib)->bcWidth;
    else
        return ((BITMAPINFOHEADER*)dib)->biWidth;
}

static __inline DWORD GetDibHeight(BYTE* dib)
{
    if (GetDibInfoHeaderSize(dib) == sizeof(BITMAPCOREHEADER))
        return ((BITMAPCOREHEADER*)dib)->bcHeight;
    else
        return ((BITMAPINFOHEADER*)dib)->biHeight;
}

static __inline BYTE* GetDibBitsAddr(BYTE* dib)
{
    DWORD dwNumColors, dwColorTableSize;
    WORD wBitCount;

    if (GetDibInfoHeaderSize(dib) == sizeof(BITMAPCOREHEADER)) {
        wBitCount = ((BITMAPCOREHEADER*)dib)->bcBitCount;
        if (wBitCount != 24)
            dwNumColors = 1L << wBitCount;
        else
            dwNumColors = 0;
        dwColorTableSize = dwNumColors * sizeof(RGBTRIPLE);
    } else {
        wBitCount = ((BITMAPINFOHEADER*)dib)->biBitCount;
        if (GetDibInfoHeaderSize(dib) >= 36)
            dwNumColors = ((BITMAPINFOHEADER*)dib)->biClrUsed;
        else
            dwNumColors = 0;
        if (dwNumColors == 0) {
            if (wBitCount != 24)
                dwNumColors = 1L << wBitCount;
            else
                dwNumColors = 0;
        }
        dwColorTableSize = dwNumColors * sizeof(RGBQUAD);
    }
    return dib + GetDibInfoHeaderSize(dib) + dwColorTableSize;
}

/* 0x100726a0: how many colors are in the picture's palette. 0x10072a40 _t3dFastFileReadMipData holds a copy of it, and it has to
   stand in front of that function as in the original file: the compiler joins the ends of the error cases another way in the
   first function of a file. Every file that takes this header makes a copy; the linker keeps one. */
extern __inline WORD _t3dDIBNumColors(BYTE* dib)
{
    WORD bits;

    if (GetDibInfoHeaderSize(dib) == sizeof(BITMAPINFOHEADER)) {
        DWORD used = ((BITMAPINFOHEADER*)dib)->biClrUsed;

        if (used != 0)
            return (WORD)used;
    }
    if (GetDibInfoHeaderSize(dib) == sizeof(BITMAPINFOHEADER))
        bits = ((BITMAPINFOHEADER*)dib)->biBitCount;
    else
        bits = ((BITMAPCOREHEADER*)dib)->bcBitCount;
    switch (bits) {
    case 1:
        return 2;
    case 4:
        return 16;
    case 8:
        return 256;
    default:
        return 0;
    }
}
#endif
