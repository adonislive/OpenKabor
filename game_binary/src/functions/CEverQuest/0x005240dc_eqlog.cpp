#include "CEverQuest.h"

// 0x005240dc eqlog
// Free function (cdecl), one stack arg `msg`
// __EH_prolog SEH frame, CXStr ctor + inline dtor, fopen/fwrite/fclose

#include <time.h>  // ctime, time (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fwrite (the real C runtime header)
#include <string.h>  // strcat, strlen (the real C runtime header)

extern "C" char g_0x005fc0cc;     // "\n"

#include "CXStr.h"

void __cdecl ConvertItemTags(CXStr& str, char flag);   // definer's C++ declaration; 0x00502322

void __cdecl eqlog(const char* msg)   // 0x005240dc
{
    if (g_pEverQuest == 0) return;
    if (g_pEverQuest->LogFilenameReady == 0) return;

    char buf[2048];
    int t;

    t = time(0);  // 0x005c664d
    buf[0] = '[';
    buf[1] = 0;
    strcat(buf, ctime((const time_t *)(&t)));  // 0x005c63d0; 0x005c788d

    int len = strlen(buf);  // 0x005c69d0
    if (buf[len-1] == '\n') {
        buf[len-1] = ']';
        buf[len] = ' ';
        buf[len+1] = 0;
    } else {
        buf[len] = ']';
        buf[len+1] = ' ';
        buf[len+2] = 0;
    }

    CXStr str(msg);

    ConvertItemTags(str, 0);   // 0x00502322
    strcat(buf, str.operator char*());  // 0x005c63d0
    strcat(buf, &g_0x005fc0cc);  // 0x005c63d0

    void* f = ((void*)fopen(g_pEverQuest->LogFilename, "a"));  // 0x005c7486; 0x0060cbb8
    if (f) {
        ((int)fwrite(buf, (size_t)(strlen(buf)), (size_t)(1), (FILE *)(f)));  // 0x005c7499; 0x005c69d0
        fclose((FILE *)(f));  // 0x005c72c1
    }
}
