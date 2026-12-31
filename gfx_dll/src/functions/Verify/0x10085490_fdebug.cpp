// 0x10085490 fdebug: adds a line to dbg.txt in the current folder: the date and time in brackets, a counter of five digits (from 0; after
// 65535 it starts again), and a text made as by printf. Always gives 0. __verify is the only one that calls it.
// The DLL's own mistake: the length is not tested, and a text of more than 2,015 characters would run over the buffer; __verify's are shorter.
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>
#include "Verify.h"

int __cdecl fdebug(const char* fmt, ...)   // 0x10085490
{
    static unsigned short seqnum;   // 0x10a4fed4  the message counter; so called in the Mac client
    char outbuf[2048];
    char msgbuf[2048];
    char timebuf[32];
    time_t now;
    va_list args;

    va_start(args, fmt);
    vsprintf(msgbuf, fmt, args);
    now = time(0);
    strcpy(timebuf, ctime(&now));
    int len = strlen(timebuf);
    if (timebuf[len - 1] == '\n')
        timebuf[len - 1] = 0;
    sprintf(outbuf, "[%s]%05u:%s", timebuf, seqnum++, msgbuf);   // 0x10a4fed4
    FILE* file = fopen("dbg.txt", "a");
    if (file) {
        fprintf(file, "%s\n", outbuf);
        fclose(file);
    }
    return 0;
}
