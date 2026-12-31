extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c

// 0x0049b88e EQ_TextIO::ResetChatBufferToTop

#include <string.h>  // strcmp (the real C runtime header)
#include "EQMisc.h"   // g_ChatBufferLineCount
#include "EQ_TextIO.h"
extern "C" char g_0x00799d90[];   // 0x00799d90
extern "C" char g_0x00799b90[];   // 0x00799b90 (the block; uses below at offsets into it)
extern "C" __declspec(dllimport) int __stdcall CopyRect(int*, int*); // 0x005e32ac CopyRect
extern int g_0x007b9640; // best guess: g_chatHistoryIndex

void EQ_TextIO::ResetChatBufferToTop()   // 0x0049b88e
{
    int idx = 0;
    int line = (int)(g_0x00799b90 + 509);   // 0x00799d8d
    while (1) {
        if (!strcmp((const char*)line, "@")) break;  // 0x005c6940; 0x005fc4e8
        line += 0x100;
        idx++;
        if (line >= (int)(g_0x00799d90 + 127997)) break;   // 0x007b918d
    }
    g_0x007b9640 = idx - 1;
    up_display(); // 0x0049b7c6
    int numLines = (int)g_ChatBufferLineCount - 1;   // 0x007cd64e
    short pos;
    if (numLines) {
        pos = (short)((int)ThumbTravel * g_0x007b9640 / numLines);
    } else {
        pos = 0;
    }
    int* r = ThumbRect;
    r[1] = (int)ThumbMaxY - (int)pos;
    r = ThumbRect;
    r[3] = (int)ThumbHeight + r[1];
    CopyRect(ThumbDestRect, ThumbRect); // 0x005e32ac
    draw(0); // 0x0049a6e7
}
