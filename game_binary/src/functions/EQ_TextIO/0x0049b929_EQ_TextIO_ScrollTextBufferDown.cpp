extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c

// 0x0049b929 EQ_TextIO_ScrollTextBufferDown
#include "EQ_TextIO.h"
#include "EQMisc.h"   // g_ChatBufferLineCount
extern "C" __declspec(dllimport) void __stdcall CopyRect(int*, int*); // 0x005e32ac CopyRect
extern int g_0x007b9640; // best guess: g_chatHistoryIndex


void EQ_TextIO::ScrollTextBufferDown()   // 0x0049b929
{
    if(g_0x007b9640 > 0) g_0x007b9640--;
    up_display(); // 0x0049b7c6
    int numLines = (int)g_ChatBufferLineCount - 1;   // 0x007cd64e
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
