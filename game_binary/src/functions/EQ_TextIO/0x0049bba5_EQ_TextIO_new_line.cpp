extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c
extern short g_0x007b9258;
// 0x0049bba5 EQ_TextIO_new_line
// Mac (__ZN9EQ_TextIO8new_lineEPciisi) and PPC (new_line__9EQ_TextIOFPciisi) name it, the same signature; ours was
// AddTextToChatBuffer. It adds one display line to the chat buffer. Caller: add_text 0x0049ba35 (twice).
// t75 - clean extern store BEFORE the inc in source; de-alias may let c2 slot store AND hoist load before inc
extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype)
extern "C" char* __cdecl strncpy(char*, const char*, unsigned int);  // 0x005c6f90 _strncpy (the library_names.h prototype)
#include "EQ_TextIO.h"
#include "EQMisc.h"   // g_ChatBufferLineCount
extern "C" char g_0x00799b90[];   // 0x00799b90 (the block; uses below at offsets into it)
#pragma optimize("y", off)
void EQ_TextIO::new_line(char* text, int textLen, int isNewLine, short textColor, int shouldRedraw)   // 0x0049bba5
{
    NeedsRedraw = 1;
    short* colorPtr = (short*)((char*)&g_0x007b9258 + 998);   // 0x007b963e
    char* dest = (g_0x00799b90 + 128253);   // 0x007b908d; block + offset on purpose (measured): from its containing piece g_0x00799d90 this function's code changes
    char* base = (g_0x00799b90 + 509);   // 0x00799d8d
    do {
        strcpy(dest, dest - 0x100);  // 0x005c63c0
        short* prev = colorPtr - 1;
        *colorPtr = *prev;
        dest -= 0x100;
        colorPtr = prev;
    } while((int)dest > (int)base);
    int tl = textLen;
    int zero = 0;
    if(isNewLine == zero) {
        strncpy(base, text, tl);  // 0x005c6f90
        *(char*)(tl + (int)base) = (char)zero;
    } else {
        strncpy((g_0x00799b90 + 513), text, tl);  // 0x005c6f90; 0x00799d91; block + offset on purpose (measured): from its containing piece g_0x00799d90 this function's code changes
        *(char*)(g_0x00799b90 + 509) = ' ';   // 0x00799d8d
        *(char*)(g_0x00799b90 + 510) = ' ';   // 0x00799d8e
        *(char*)(g_0x00799b90 + 511) = ' ';   // 0x00799d8f
        *(char*)(g_0x00799b90 + 512) = ' ';   // 0x00799d90; block + offset on purpose (measured): as its own symbol (g_0x00799d90) this function's code changes
        *(char*)(tl + (int)(g_0x00799b90 + 513)) = (char)zero;   // 0x00799d91; block + offset on purpose (measured): from its containing piece g_0x00799d90 this function's code changes
    }
    g_0x007b9258 = textColor;
    g_ChatBufferLineCount = g_ChatBufferLineCount + 1;  // 0x007cd64e
    if(498 < g_ChatBufferLineCount) {  // 0x007cd64e
        g_ChatBufferLineCount = 498;  // 0x007cd64e
    }
    if(shouldRedraw != zero)
        draw((char*)(zero)); // 0x0049a6e7
}
#pragma optimize("", on)
