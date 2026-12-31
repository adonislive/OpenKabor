#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "Errors.h"
#include "Utf8.h"

// 0x100338e0 -- ends the program with a message (a format and its values, like printf's); without one, with the text FAILSTRING_ERROR.
// Mistake of the DLL: that text is copied without its end, so garbage can follow it
void __cdecl showErrorMessageAndExit(const wchar_t *message, ...)
{
    wchar_t text[512];
    va_list values;

    wcsncpy(text, eqText.strings[FAILSTRING_ERROR], wcslen(eqText.strings[FAILSTRING_ERROR]));   // 0x1007ff60
    wcscpy(fatalErrorText, emptyWideText);   // 0x101c0710, 0x1005e12c
    cleanupGameResources(false);
    if (message != 0) {
        va_start(values, message);
        vswprintf(text, message, values);
        va_end(values);
    }
    MessageBoxW(0, text, eqText.strings[FAILSTRING_MAIN_ERROR], MB_TOPMOST | MB_SETFOREGROUND | MB_SYSTEMMODAL | MB_ICONHAND);   // 0x1007ff60
    exit(0);
}
