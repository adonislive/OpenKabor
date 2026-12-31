
// 0x0049b840 EQ_TextIO_bottom
// Mac (__ZN9EQ_TextIO6bottomEv) and PPC (bottom__9EQ_TextIOFv) name it; ours was ResetTextBufferAndUpdateDisplay. It scrolls
// to the bottom: the scroll index to 0, the newest line, and the thumb to the bottom of its track. Callers: ProcessButton
// 0x0049a2c6 and UpdateBufferFromRawTextLines 0x0049bca4.
extern "C" __declspec(dllimport) int __stdcall CopyRect(int*, int*); // 0x005e32ac CopyRect
extern int g_0x007b9640; // best guess: g_chatHistoryIndex
#include "EQ_TextIO.h"
void EQ_TextIO::bottom()   // 0x0049b840
{
    g_0x007b9640 = 0;
    up_display(); // 0x0049b7c6
    int* r = ThumbRect;
    r[1] = (int)ThumbMaxY;
    r = ThumbRect;
    r[3] = (int)ThumbHeight + r[1];
    CopyRect(ThumbDestRect, ThumbRect); // 0x005e32ac
    draw(0); // 0x0049a6e7
}
