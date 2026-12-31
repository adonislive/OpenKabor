/* 0x10080f60 stfdebug: adds a line to dbg.txt in the current folder: the date and time in brackets, a counter of five digits (from 0; after
   65535 it starts again), and a text made as by printf. Always gives 0. fdebug 0x10085490 does the same in C++, with a counter of its own.
   The DLL's own mistake: the length is not tested, and a text of more than 2,015 characters runs over the buffer. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>

#pragma bss_seg(".datz$10a4fa80")
unsigned short seqnum;   /* 0x10a4fa80  the message counter */
#pragma bss_seg()

int stfdebug(const char* format, ...)
{
    char line[2048];
    char message[2048];
    char timeText[32];
    time_t now;
    va_list args;
    int length;
    FILE* file;

    va_start(args, format);
    now = time(0);
    vsprintf(message, format, args);
    strcpy(timeText, ctime(&now));
    length = strlen(timeText);
    if (timeText[length - 1] == '\n')
        timeText[length - 1] = 0;
    sprintf(line, "[%s]%05u:%s", timeText, seqnum++, message);   /* 0x10a4fa80 */
    file = fopen("dbg.txt", "a");
    if (file) {
        fprintf(file, "%s\n", line);
        fclose(file);
    }
    return 0;
}
