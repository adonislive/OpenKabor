// 0x0049bd27 EQ_TextIO_AddNewRawTextLine
// Mac (__ZN9EQ_TextIO17AddNewRawTextLineEPci) and PPC (AddNewRawTextLine__9EQ_TextIOFPci) name it; ours was
// ProcessTextForChatBuffer. It appends a line and its colour to the raw text buffer, the one ClearRawTextBuffer 0x0049bc70
// clears and GetRawTextLine 0x0049be12 reads. Caller: 0x0049ba35.
// thiscall member, this=EBX, RET 8 (textBuffer, textColor)


#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" unsigned int g_0x007cf274;   // base
extern "C" unsigned int g_0x007cf27c;   // end
extern "C" unsigned int g_0x007cf280;   // start
extern "C" unsigned int g_0x007cf284;   // current
extern "C" unsigned int g_0x007cf288;   // ptr

#include "EQ_TextIO.h"

int EQ_TextIO::AddNewRawTextLine(char* textBuffer, int textColor)   // 0x0049bd27
{
    int cursor;
    int entryLength;

    if (g_0x007cf274 == 0)
        return 0;

    int len = strlen(textBuffer);  // 0x005c69d0
    unsigned int* pp = &g_0x007cf288;

    unsigned int v = g_0x007cf288 + len + 6;
    if (g_0x007cf284 < g_0x007cf280 || v >= g_0x007cf27c) {
        if (v >= g_0x007cf27c) {
            g_0x007cf288 = g_0x007cf274;
        }
        cursor = g_0x007cf280;
        if (g_0x007cf288 + len + 6 >= (unsigned int)(cursor - 4)) {
            do {
                if (GetRawTextLine((char*)(cursor), (char** )(&cursor), &entryLength) == 0) // 0x0049be12
                    return 0;
            } while (*pp + len + 6 >= (unsigned int)(cursor - 4)
                     && (g_0x007cf280 <= (unsigned int)cursor
                         || (unsigned int)(cursor - 4) != g_0x007cf274));
            g_0x007cf280 = cursor;
        }
    }

    *(int*)g_0x007cf288 = textColor;
    g_0x007cf288 = g_0x007cf288 + 4;
    g_0x007cf284 = g_0x007cf288;
    strcpy((char*)g_0x007cf288, textBuffer);  // 0x005c63c0
    g_0x007cf288 = g_0x007cf288 + len;
    *(char*)g_0x007cf288 = 0;
    *(char*)(g_0x007cf288 + 1) = 0x7e;
    g_0x007cf288 = g_0x007cf288 + 1;
    return 1;
}
