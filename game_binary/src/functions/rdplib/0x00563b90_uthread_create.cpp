
// 0x00563b90 uthread_create

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

typedef void* HANDLE;

extern "C" unsigned long __cdecl _beginthreadex(void *, unsigned, unsigned (__stdcall *) (void *), void *, unsigned, unsigned *);  // 0x005caa25 __beginthreadex (the library_names.h prototype)
// start_routine 0x00563b70 (rdplib.h)

extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void*, int);  // 0x005e31c4 SetThreadPriority IAT

// 0x00563b90
unsigned int __cdecl uthread_create(uthread_t* threadInfo, uthread_f threadFunction, void* threadContext)
{
    uthread_t* t = threadInfo;
    t->proc = threadFunction;
    t->data = threadContext;
    HANDLE hThread = (HANDLE)_beginthreadex(0, 0, start_routine, threadInfo, 0, &t->id);  // 0x005caa25; 0x00563b70 start_routine
    t->handle = hThread;
    if (hThread != 0) {
        SetThreadPriority(hThread, 2); // 0x005e31c4
    }
    return t->handle == 0;
}
