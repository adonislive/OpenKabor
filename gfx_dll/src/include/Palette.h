/* Palette.h -- palettes of 256 colors. "Palette" is a hint from the Mac client's file list (SRC/database/Palette.c); nothing
   in this DLL names the file. What the fields mean comes from the exported functions that use them; the structs' names are ours. */
#ifndef PALETTE_H
#define PALETTE_H

#include <windows.h>
#include "World.h"

typedef struct LogPalette256 {              /* a LOGPALETTE with all its entries, its fields named as there (t3dSetWindowPalette 0x1001df50) */
    WORD palVersion;                        /* 0x00 0x300 */
    WORD palNumEntries;                     /* 0x02 */
    PALETTEENTRY palPalEntry[256];          /* 0x04 */
} LogPalette256;

typedef struct Palette {                    /* t3dCreatePalette 0x1001dbb0 */
    int type;                               /* 0x00 always 0x23 */
    int number;                             /* 0x04 its place in the world's list; -1: in no world */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    LogPalette256 logPalette;               /* 0x10 */
    int allColors;                          /* 0x414 0: the first and the last ten colors are the system's */
    int changed;                            /* 0x418 1: changed since handle was made */
    HPALETTE handle;                        /* 0x41C */
    unsigned char* reversePalette;          /* 0x420 the closest pen for 5 bits each of blue, green and red */
    void* field_424;                        /* 0x424 t3dDestroyPalette frees this and the next one; no palette function sets them (new
                                               memory is all zero), in the Mac and PPC clients either */
    void* field_428;                        /* 0x428 freed, never set (see field_424) */
} Palette;

void* __cdecl t3dAllocateMemory(unsigned int size);                                     /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                               /* 0x100813a0 */

#endif
