#include <stdio.h>
#include "rdplib.h"

// 0x1003baf0 discard_log_append (the Mac client's name) -- writes a line to discard.log, with the time (UTC) before it. The file is opened with the
// first line and stays open
void __cdecl discard_log_append(char* format_string, ...)
{
    if (s_discard_log == 0) {   // 0x102a5ce0
        s_discard_log = fopen(discardLogFileName, "a");   // 0x102a5ce0, 0x1005aaf4
        if (s_discard_log == 0) return;   // 0x102a5ce0
    }
    FILE* log_file = s_discard_log;   // 0x102a5ce0
    SYSTEMTIME now;
    char timestamp_buffer[24];
    GetSystemTime(&now);
    sprintf(timestamp_buffer, discardLogTimeFormat,   // 0x1005aad0
                 now.wMonth, now.wDay, now.wYear % 100,
                 now.wHour, now.wMinute, now.wSecond);
    // Called as a function that takes any pointer: a plain fprintf gives other bytes.
    ((int (__cdecl*)(void*, const char*, ...))fprintf)(log_file, timestamp_buffer);
    vfprintf(s_discard_log, format_string, (char*)&format_string + 4);   // 0x102a5ce0
    fflush(s_discard_log);   // 0x102a5ce0
}
