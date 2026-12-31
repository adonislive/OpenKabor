#include <stdio.h>  // fclose, fopen, fprintf, setvbuf (the real C runtime header)
extern int g_0x00809724; // filename

// 0x00564cd0 _outputTrace, Mac's name (its verify.o holds fdebug 0x00564b10, _outputTrace(const char*) and __verify 0x00564c00);
// our earlier name was logErrorToFileAndDebug

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char*);



#pragma optimize("t", on)

void __cdecl _outputTrace(const char* errorMessage)   // 0x00564cd0
{
    int logFile = ((int)fopen((const char *)((int)&g_0x00809724), (const char *)((int)"a")));  // 0x005c7486; 0x0060cbb8
    if (logFile != 0) {
        setvbuf((FILE *)(logFile), (char *)(0), 4, (size_t)(0));  // 0x005cabc8
        if (errorMessage != 0) {
            fprintf((FILE *)(logFile), (const char *)((int)errorMessage));  // 0x005c7a06
            OutputDebugStringA(errorMessage);
        }
        fclose((FILE *)(logFile));  // 0x005c72c1
    }
}
