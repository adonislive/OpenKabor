#include <time.h>  // ctime, time (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fprintf, vsprintf, sprintf (the real C runtime header)
extern char strings_S05uS[]; // sprintf format (.data string, no const -- DC); 0x00611e50
extern int g_0x0080992c; // counter (low 16 bits)
// 0x00564b10 fdebug
// Free function (cdecl), varargs printf-style debug logger.
// The same form as ChatPrintf 0x0052440d (vsprintf + counter + sprintf).
// Notes:
//  - Frame is 0x1024 bytes (>4KB) so the compiler auto-emits __chkstk.
//  - #pragma optimize("t") is required: /Ot drops the EBP frame to an
//    ESP-relative frame (matching the original) where /Os keeps EBP.
//  - The counter at 0x0080992c is an int read masked to 16 bits, with a
//    16-bit (short-pointer) in-memory increment. Reading the value as
//    `g & 0xffff` and incrementing through `*(unsigned short*)&g` keeps the
//    two as independent memory ops (MOV+AND / INC word), which is what the
//    original emits; a plain `unsigned short g++` fuses into a register RMW.


extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" unsigned int __cdecl strlen(const char*);
#pragma intrinsic(strcpy, strlen)

#pragma optimize("t", on)


int __cdecl fdebug(const char* fmt, ...)   // 0x00564b10
{
    char outbuf[2048];
    char msgbuf[2048];
    char timebuf[32];
    int now;

    vsprintf(msgbuf, fmt, (va_list)((char*)&fmt + 4));  // 0x005ca003
    now = time(0);  // 0x005c664d
    strcpy(timebuf, ctime((const time_t *)(&now)));  // 0x005c788d
    int len = strlen(timebuf);
    if (timebuf[len - 1] == '\n')
        timebuf[len - 1] = 0;
    int seq = g_0x0080992c & 0xffff;
    ++*(unsigned short*)&g_0x0080992c;
    sprintf(outbuf, strings_S05uS, timebuf, seq, msgbuf);  // 0x005c5f6c; 0x00611e50
    void* file = ((void*)fopen("dbg.txt", "a"));  // 0x005c7486; 0x0062622c; 0x0060cbb8
    if (file) {
        fprintf((FILE *)(file), "%s\n", outbuf);  // 0x005c7a06; 0x00608c64
        fclose((FILE *)(file));  // 0x005c72c1
    }
    return 0;
}
