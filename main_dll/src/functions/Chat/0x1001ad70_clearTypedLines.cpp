#include "Chat.h"

// 0x1001ad70 -- forgets the lines that were typed
void __cdecl clearTypedLines()
{
    int i;

    for (i = 0; i < 10; i++)
        wcscpy(typedLines[i], emptyWideText);   // 0x10061c5c, 0x1005e12c
    typedLineCount = 0;   // 0x100633d0
    shownTypedLine = 0;   // 0x100633d2
}
