#include "Chat.h"

// 0x1001b880 -- remembers a line that was typed; of ten the oldest goes
void __cdecl addTypedLine(const wchar_t *text)
{
    int i;

    if (typedLineCount < 10) {   // 0x100633d0
        wcscpy(typedLines[typedLineCount++], text);   // 0x10061c5c, 0x100633d0
    } else {
        for (i = 1; i < 10; i++)
            wcscpy(typedLines[i - 1], typedLines[i]);   // 0x10061c5c
        wcscpy(typedLines[9], text);   // 0x10061c5c
    }
    shownTypedLine = typedLineCount;   // 0x100633d2, 0x100633d0
}
