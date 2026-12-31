extern "C" unsigned char g_0x00799b90[];   // container of the data around 0x00799b90
#include "EQMisc.h"   // g_ChatBuffer
extern int g_0x007986b0; // best guess: g_maxHotbarButtons
extern int g_0x007b9190; // best guess: null_00000000h_007b9190
extern int g_0x007b91f4;
extern short g_0x007b9258;
extern int g_0x007b9640; // best guess: g_chatHistoryIndex

// 0x0049b7c6 EQ_TextIO_up_display
#include "EQ_TextIO.h"
void EQ_TextIO::up_display()   // 0x0049b7c6
{
    int base = (int)g_ChatBuffer[0];   // 0x00799D8D
    NeedsRedraw = 1;
    int idx = g_0x007b9640;
    g_0x007b9190 = idx * 256 + base;
    g_0x007b91f4 = idx * 2 + (int)&g_0x007b9258;
    for(int i = 1; i < g_0x007986b0; i++) {
        char* p = (char*)&g_0x007b91f4 + i * 4;
        int sum = g_0x007b9640 + i;
        if(sum < 499) {
            *(int*)(p - 100) = sum * 256 + base;
            *(int*)p = (g_0x007b9640 + i) * 2 + (int)&g_0x007b9258;
        } else {
            *(int*)(p - 100) = 0;
            *(int*)p = 0;
        }
    }
}
