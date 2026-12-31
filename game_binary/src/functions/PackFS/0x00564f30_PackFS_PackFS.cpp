extern char g_0x00628ca4; // 0x00628ca4
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);


#pragma optimize("t", on)
#include "PackFS.h"
extern "C" char g_0x00809930[];   // 0x00809930
// 0x00564f30 PackFS::PackFS
PackFS::PackFS()   // 0x00564f30 the ctor
{
    if (g_0x00628ca4) {
        InitializeCriticalSection((void*)g_0x00809930);   // 0x00809930
        g_0x00628ca4 = 0;
    }
}
