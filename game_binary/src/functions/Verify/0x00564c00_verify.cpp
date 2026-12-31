#include <stdio.h>  // sprintf, vsprintf (the real C runtime header)
#include <stdlib.h>  // _exit (the real C runtime header)
#include "EQMisc.h"   // g_VerifyFailHook
// 0x00564c00 __verify
// Assertion/verify-failure handler.
//   param_1 != 0  -> verification OK: pop verify stack (DEC index) and return.
//   param_1 == 0  -> failure: sprintf "<verify> Line %d, %s", append message/default
//                    string, fdebug 0x00564b10 + _outputTrace 0x00564cd0, then __exit(0xbaca).
// The same idioms as fdebug 0x00564b10 (sprintf / strlen, /Ot and the intrinsics).

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
void __cdecl _outputTrace(const char* errorMessage);   // definer's C++ declaration; 0x00564cd0
extern "C" __declspec(noreturn) void __cdecl _exit(int);  // 0x005c8e9c; __exit

extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" unsigned int __cdecl strlen(const char*);
#pragma intrinsic(strcpy, strlen)

struct VEntry { char* str; int line; };          // 8-byte verify-stack entry
extern "C" VEntry g_0x00809518[];                // verify-stack table
extern "C" int g_0x00809924;                     // verify-stack top index
extern "C" void (*g_0x00809928)();               // pre-error hook fn ptr

#pragma optimize("t", on)
void __cdecl __verify(bool condition, const char* format, ...)   // 0x00564c00
{
    char message[1024];

    if (condition == 0) {
        if (g_VerifyFailHook != 0)   // 0x00809928
            g_VerifyFailHook();   // 0x00809928

        int idx = g_0x00809924;
        sprintf(message, "<verify> Line %d, %s:\n\n", g_0x00809518[idx].line, g_0x00809518[idx].str);  // 0x005c5f6c; 0x00628c8c

        char* end = message + strlen(message);
        if (format != 0)
            vsprintf(end, format, (char*)&format + 4);  // 0x005ca003
        else
            strcpy(end, "An error occured.  The program is exiting");   // 0x00628c60

        fdebug(message);   // 0x00564b10
        _outputTrace(message);   // 0x00564cd0
        _exit(0xbaca);  // 0x005c8e9c
    }
    --g_0x00809924;
}
