
// 0x00435eae LogUIError
// Zeal hooks this address as "LogUIError" (ui_manager.cpp:650); Mac (__Z10LogUIErrorPc) and PPC (LogUIError__FPc).
// One of the Suite_EQ module's free functions.

#include <time.h>  // time, asctime (the real C runtime header)
#include <stdio.h>  // fprintf, fopen, fclose (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)
extern "C" char strings_UIErrorLogCreatedAt[];   // 0x005fe6a8 (the block; uses below at offsets into it)

extern "C" void LogUIError(const char* msg)   // 0x00435eae
{
    int file = ((int)fopen(strings_UIErrorLogCreatedAt + 28, "at"));  // 0x005c7486; 0x005fe6e4; 0x005fe6c4
    if (file) {
        int t;
        time((long*)(&t));  // 0x005c664d
        char* timeStr = asctime((const struct tm *)(localtime((long*)(&t))));  // 0x005c7a42; localtime 0x005c78a6
        timeStr[strlen(timeStr) - 1] = 0;  // 0x005c69d0
        fprintf((FILE *)(file), "[%s] %s\n", timeStr, msg);  // 0x005c7a06; 0x005fe6d8
        fclose((FILE *)(file));  // 0x005c72c1
    }
}
