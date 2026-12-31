
// 0x00435e5f InitUILogging
// Mac (__Z13InitUILoggingv, in Suite_EQ.o) and PPC (InitUILogging__Fv). One of the Suite_EQ module's free functions.

#include <time.h>  // time, asctime (the real C runtime header)
#include <stdio.h>  // fprintf, fopen, fclose (the real C runtime header)
extern "C" char strings_UIErrorLogCreatedAt[];   // 0x005fe6a8

extern "C" void InitUILogging()   // 0x00435e5f
{
    int file = ((int)fopen(strings_UIErrorLogCreatedAt + 28, "wt"));  // 0x005c7486; 0x005fe6d4; 0x005fe6c4
    if (file) {
        int t;
        time((long*)(&t));  // 0x005c664d
        char* timeStr = asctime((const struct tm *)(localtime((long*)(&t))));  // 0x005c7a42; localtime 0x005c78a6
        fprintf((FILE *)(file), strings_UIErrorLogCreatedAt, timeStr);  // 0x005c7a06; 0x005fe6a8
        fclose((FILE *)(file));  // 0x005c72c1
    }
}
