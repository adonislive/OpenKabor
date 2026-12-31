extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c

// 0x0049b9a1 EQ_TextIO_scrollTextBufferUp
#include <string.h>  // strcmp (the real C runtime header)
#include "EQMisc.h"   // g_ChatBufferLineCount
#include "EQ_TextIO.h"
extern "C" char g_0x00799d90[];   // 0x00799d90
extern "C" char g_0x00799b90[];   // 0x00799b90 (the block; uses below at offsets into it)
extern "C" __declspec(dllimport) void __stdcall CopyRect(int*, int*); // 0x005e32ac CopyRect
extern int g_0x007b9640; // best guess: g_chatHistoryIndex


void EQ_TextIO::scrollTextBufferUp()   // 0x0049b9a1
{
    int idx = g_0x007b9640;
    if(idx < 0x1F3) {
        if(strcmp((const char*)(idx * 256 + (int)(g_0x00799d90 + 253)), "@"))  // 0x005c6940; 0x005fc4e8; 0x00799e8d
            g_0x007b9640++;
    }
    up_display(); // 0x0049b7c6
    int numLines = (int)g_ChatBufferLineCount - 1;  // 0x007cd64e
    int pos;
    if(numLines) {
        pos = (int)ThumbTravel * g_0x007b9640 / numLines;
    } else {
        pos = 0;
    }
    int scrollY = (int)ThumbMaxY - (int)(short)pos;
    int* r = ThumbRect;
    r[1] = scrollY;
    r = ThumbRect;
    r[3] = (int)ThumbHeight + r[1];
    CopyRect(ThumbDestRect, ThumbRect); // 0x005e32ac
    draw(0); // 0x0049a6e7
}
