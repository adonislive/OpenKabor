// COMPILE_FLAGS: /O2 /GX
// 0x00563000 discard_log_append
// __cdecl, varargs - formats timestamp prefix then vfprintf's the format string
//
// Source shape: function pointer casts on each cdecl call site force c2.dll to defer/merge
// stack cleanup across consecutive cdecl calls. Direct extern "C" __cdecl declarations
// emit per-call ADD ESP, which broke the chain after sprintf's 8 args (32B). Casting
// each call through a __cdecl function pointer lets c2.dll emit a single ADD ESP, 0x38
// at the end of the 4-call chain (sprintf+fprintf+vfprintf+fflush = 56B = 0x38).
// The same form: CEverQuest::GetSingleMessage 0x00548141, where function pointer casts merge the ADD ESP.
#include <stdio.h>  // sprintf, fopen, fprintf, fflush, vfprintf (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)

// label: Win32's SYSTEMTIME, declared here because the build declares its Win32 calls itself (library_names.h) and includes
// no <windows.h>.
struct SystemTime {   // Win32's SYSTEMTIME
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

extern "C" __declspec(dllimport) void __stdcall GetSystemTime(SystemTime*);
extern "C" const char g_0x6275f8;
extern "C" const char g_0x6275d4;

// 0x00563000
void __cdecl discard_log_append(char* format_string, ...)
{
    if (s_discard_log == 0) {
        s_discard_log = fopen(&g_0x6275f8, "a");  // 0x005c7486; 0x0060cbb8
        if (s_discard_log == 0) return;
    }
    void* lf = s_discard_log;
    SystemTime st;
    char timestamp_buffer[24];
    GetSystemTime(&st);
    sprintf(timestamp_buffer, &g_0x6275d4,  // 0x005c5f6c
                 (int)st.wMonth, (int)st.wDay, (int)(st.wYear % 100),
                 (int)st.wHour, (int)st.wMinute, (int)st.wSecond);
    ((int (__cdecl*)(void*, const char*, ...))fprintf)(lf, timestamp_buffer);  // 0x005c7a06; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    ((int (__cdecl*)(void*, const char*, const char*))vfprintf)(s_discard_log, format_string, (const char*)&format_string + 4);  // 0x005ca9ea; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    ((int (__cdecl*)(void*))fflush)(s_discard_log);  // 0x005ca5b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
}
