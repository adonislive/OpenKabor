
// 0x00524219 bazaarlog
// Its callees are declared functions (a relative CALL), not called through cast pointers (CALL [mem]).

#include <time.h>  // ctime, time (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fwrite (the real C runtime header)
#include <string.h>  // strcat, strcpy, strlen, strncpy (the real C runtime header)
#include "EQ_PC.h"
extern char strings_S05uS[];   // 0x00611e50 (the block; uses below at offsets into it)
extern "C" char g_0x005fc0cc[];   // 0x005fc0cc
extern char g_0x008079ac;   // 0x008079ac

#pragma optimize("y", off)
// 0x00524219 bazaarlog
void __cdecl bazaarlog(const char *logMessage)   // 0x00524219
{
    char versionBuffer[4];
    int currentTime;
    char logFilePath[256];
    char formattedLogEntry[2048];

    currentTime = time(0);  // 0x005c664d
    formattedLogEntry[0] = '[';
    formattedLogEntry[1] = 0;
    char *timeString = ctime((const time_t *)(&currentTime));  // 0x005c788d
    strcat(formattedLogEntry, timeString);  // 0x005c63d0
    int timestampLength = strlen(formattedLogEntry);  // 0x005c69d0
    if (formattedLogEntry[timestampLength - 1] == '\n') {
        formattedLogEntry[timestampLength - 1] = ']';
        formattedLogEntry[timestampLength] = ' ';
        formattedLogEntry[timestampLength + 1] = 0;
    } else {
        formattedLogEntry[timestampLength] = ']';
        formattedLogEntry[timestampLength + 1] = ' ';
        formattedLogEntry[timestampLength + 2] = 0;
    }
    strcat(formattedLogEntry, logMessage);  // 0x005c63d0
    strcat(formattedLogEntry, g_0x005fc0cc);  // 0x005c63d0; 0x005fc0cc
    strcpy(logFilePath, strings_S05uS + 32);  // 0x005c63c0; 0x00611e70
    strncpy(versionBuffer, &g_0x008079ac, 3);  // 0x005c6f90; 0x008079ac
    versionBuffer[3] = 0;
    if (versionBuffer[2] == '.') {
        versionBuffer[2] = 0;
    }
    strcat(logFilePath, versionBuffer);  // 0x005c63d0
    strcat(logFilePath, "_");  // 0x005c63d0; 0x00600208
    if (g_pCharInfo != 0 && g_pCharInfo->Name[0] != 0) {
        strcat(logFilePath, g_pCharInfo->Name);  // 0x005c63d0
    } else {
        strcat(logFilePath, strings_S05uS + 20);  // 0x005c63d0; 0x00611e64
    }
    strcat(logFilePath, strings_S05uS + 12);  // 0x005c63d0; 0x00611e5c
    int logFile = ((int)fopen(logFilePath, "a"));  // 0x005c7486; 0x0060cbb8
    if (logFile != 0) {
        ((int)fwrite(formattedLogEntry, (size_t)(strlen(formattedLogEntry)), (size_t)(1), (FILE *)(logFile)));  // 0x005c7499; 0x005c69d0
        fclose((FILE *)(logFile));  // 0x005c72c1
    }
}
#pragma optimize("y", on)
