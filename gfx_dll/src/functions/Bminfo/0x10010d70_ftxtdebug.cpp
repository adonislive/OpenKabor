/* 0x10010d70 ftxtdebug: adds a line to texture.txt in the current folder: the time, the line's number (from 0) and the message, which is made
   from format as printf does it. _t3dLoadBMInfo 0x1000f9d0 reports the textures there that it can't load. Always gives 0. The DLL's own
   mistake: the length is not tested, and a text of more than 2,015 characters runs over the buffer. */
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include "Bminfo.h"

extern "C" int __cdecl ftxtdebug(const char* format, ...)   /* 0x10010d70 */
{
    time_t now;
    char when[32];
    char* last;
    char message[2048];
    char line[2048];
    va_list args;
    FILE* file;
#pragma bss_seg(".datz$10208950")
    static unsigned short count;   /* the number of the next line */
#pragma bss_seg()

    va_start(args, format);
    vsprintf(message, format, args);
    now = time(NULL);
    strcpy(when, ctime(&now));
    last = &when[strlen(when) - 1];
    if (*last == '\n')
        *last = 0;
    sprintf(line, "[%s]%05u:%s", when, count++, message);
    file = fopen("texture.txt", "a");
    if (file) {
        fprintf(file, "%s\n", line);
        fflush(file);
        fclose(file);
    }
    return 0;
}
