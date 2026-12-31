// 0x10085580 __verify: ends the program if `condition` is false. It calls _exitFunc if there is one, puts together the place noted last on the
// check stack (a line and a source file) and the text (made as by printf; without a format a fixed one), hands that to fdebug and
// _outputTrace, and leaves with the exit code 0xbaca at once, without the C library's cleaning up. If `condition` is true, it takes that
// place off the stack again. Nothing in the DLL sets _exitFunc.
// The DLL's own mistakes, both seen only after a check has failed: a checked `new` (validateNonNullPointer in Verify.h) comes here only without
// memory, so its place stays on the stack; after 64 of them the stack is full, and the place named can be an older one. And the finished text
// goes to fdebug as its format, so a % in a file's name would be read as one.
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "Verify.h"

void __cdecl __verify(bool condition, const char* format, ...)   // 0x10085580
{
    char message[1024];

    if (!condition) {
        if (_exitFunc)
            _exitFunc();
        sprintf(message, "<verify> Line %d, %s:\n\n", __vflStack[__vflStackTop - 1].line, __vflStack[__vflStackTop - 1].str);   // 0x10a4fac8; 0x10a4fecc
        char* end = message + strlen(message);
        if (format) {
            va_list args;
            va_start(args, format);
            vsprintf(end, format, args);
        } else
            strcpy(end, "An error occured.  The program is exiting");
        fdebug(message);
        _outputTrace(message);
        _exit(0xbaca);
    }
    --__vflStackTop;   // 0x10a4fecc
}
