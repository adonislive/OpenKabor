// 0x0049be12 EQ_TextIO_GetRawTextLine
// Our binary's own name: its message "raw text buffer is NULL in GetRawTextLine!" (0x006022d8, below); PPC has it too
// (GetRawTextLine__9EQ_TextIOFPcPPcPi). Ours was ProcessTextBufferEntry. It reads one line and its colour out of the raw
// text buffer. Callers: UpdateBufferFromRawTextLines 0x0049bca4 (twice) and 0x0049bd27. (RET 12, callee-saved ESI)

extern "C" char* g_0x007cf274;  // g_memoryBuffer
extern "C" char* g_0x007cf27c;  // g_memoryBufferEnd
extern "C" char* g_0x007cf280;  // g_memoryBufferStart
extern "C" char* g_0x007cf284;  // g_memoryBufferCurrent
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

#include "EQ_TextIO.h"
int EQ_TextIO::GetRawTextLine(char* textBufferPosition, char** textBufferOut, int* colorOut)   // 0x0049be12
{
    char* p;

    if (g_0x007cf274 == 0) {
        fdebug("raw text buffer is NULL in GetRawTextLine!\n");   // 0x00564b10; 0x006022d8
    }
    else if (textBufferPosition == 0) {
        p = g_0x007cf280;
        if (p < g_0x007cf274 + 4 || p > g_0x007cf27c - 2) {
            EQTRACE("\nInvalid address for raw_start_line.\n");   // 0x00402314; 0x006022b0
            p = g_0x007cf274 + 4;
        }
        if (*p != 0 || g_0x007cf280 != g_0x007cf284) {
            p = p - 4;
            goto LAB_bebd;
        }
    }
    else if (textBufferPosition >= g_0x007cf274 && textBufferPosition <= g_0x007cf27c - 2) {
        char* q = textBufferPosition;
LAB_loop:
        if (q + 2 >= g_0x007cf27c) {
            goto LAB_setbuf;
        }
        if (*q != 0) {
            q = q + 1;
            goto LAB_loop;
        }
        p = q + 1;
        if (q[1] != 0x7e) {
            goto LAB_bebd;
        }
        if (g_0x007cf284 >= g_0x007cf280) {
            return 0;
        }
        if (q <= g_0x007cf280) {
            return 0;
        }
LAB_setbuf:
        p = g_0x007cf274;
        goto LAB_bebd;
    }
    return 0;
LAB_bebd:
    *colorOut = *(int*)p;
    *textBufferOut = p + 4;
    return 1;
}
