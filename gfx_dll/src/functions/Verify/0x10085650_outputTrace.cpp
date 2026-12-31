// 0x10085650 _outputTrace: adds a text to the file named by _traceFile and sends it to the debugger. In this DLL neither happens: nothing
// sets _traceFile, so there is no file to open.
// The DLL's own mistake: the text is used as a format, so a % in it would be read as one; not seen, as the file is never open.
#include <windows.h>
#include <stdio.h>
#include "Verify.h"

void __cdecl _outputTrace(const char* errorMessage)   // 0x10085650
{
    FILE* logFile = fopen(_traceFile, "a");   // 0x10a4fccc
    if (logFile) {
        setvbuf(logFile, 0, _IONBF, 0);
        if (errorMessage) {
            fprintf(logFile, errorMessage);
            OutputDebugStringA(errorMessage);
        }
        fclose(logFile);
    }
}
