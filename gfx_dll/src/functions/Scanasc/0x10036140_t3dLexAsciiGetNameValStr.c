/* 0x10036140 _t3dLexAsciiGetNameValStr: a copy of the token's text without its first and last character, the quotes. The NULL for no
   memory never comes: t3dAllocateMemory 0x10081140 ends the program instead. */
#include <string.h>
#include "T3dparse.h"

char* __cdecl _t3dLexAsciiGetNameValStr(T3D_MKSLEXCONTEXT* scan)   /* 0x10036140 */
{
    char* text = scan->text;
    char* copy = (char*)t3dAllocateMemory(strlen(text));

    if (!copy) {
        _t3dParseError(scan->parser, "out of memory");
        return NULL;
    }
    strcpy(copy, text + 1);
    copy[strlen(copy) - 1] = 0;
    return copy;
}
