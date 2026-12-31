extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c
extern int g_0x007b9640; // best guess: g_chatHistoryIndex
// 0x0049bca4 EQ_TextIO_UpdateBufferFromRawTextLines
// Attempt t3: split first call from loop body. First call uses literal 0; iteration uses text.

extern "C" int g_0x007cf274;

#include "EQ_TextIO.h"
#include "EQMisc.h"   // g_ChatBufferLineCount
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x00799b90[];   // 0x00799b90 (the block; uses below at offsets into it)
extern short g_0x007b9258;   // 0x007b9258

void EQ_TextIO::UpdateBufferFromRawTextLines()   // 0x0049bca4
{
    int text = 0;
    int entryLength;

    if (g_0x007cf274 != 0) {
        short* slot = &g_0x007b9258;   // 0x007b9258
        char* line = (g_0x00799b90 + 510);   // 0x00799d8e
        do {
            line[-1] = 0x40;
            *line = 0;
            *slot = 0;
            line += 0x100;
            slot++;
        } while ((int)line < 0x7b918e);

        g_ChatBufferLineCount = 0;   // 0x007cd64e
        g_0x007b9640 = 0;

        if (GetRawTextLine(0, (char** )(&text), &entryLength) != 0 && text != 0) { // 0x0049be12
            do {
                add_text((char*)(text), entryLength, 0); // 0x0049ba35
            } while (GetRawTextLine((char*)(text), (char** )(&text), &entryLength) != 0 && text != 0); // 0x0049be12
        }
        bottom(); // 0x0049b840
    }
}
