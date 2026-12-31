/* 0x100360e0 count: moves the column past the token's text; a tab goes to the next multiple of 8. Named as in the PPC client,
   processTextFormatting here before. The text is written as in _t3dScanAsciiGetToken (0x10030500), which has it built in 201 times:
   how often depends on how it is written. */
#include "T3dparse.h"

__inline void __cdecl count(T3D_MKSLEXCONTEXT* scan)   /* 0x100360e0 */
{
    char* text = scan->text;
    int i;
    char c;

    for (i = 0; text[i]; i++) {
        c = text[i];
        if (c == '\n') {
            scan->column = 0;
            continue;
        }
        if (c == '\t') {
            scan->column += 8 - scan->column % 8;
            continue;
        }
        scan->column++;
    }
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) void (__cdecl* g_writeOut_count)(T3D_MKSLEXCONTEXT*) = count;
