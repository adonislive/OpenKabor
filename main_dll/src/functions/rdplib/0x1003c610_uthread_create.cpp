#include "rdplib.h"
#include <process.h>

// 0x1003c610 uthread_create (the Mac client's name) -- starts a thread that runs threadFunction(data), with a high priority. Returns 0, or 1 when
// Windows doesn't make it
unsigned int __cdecl uthread_create(uthread_t* thread, uthread_f threadFunction, void* data)
{
    thread->proc = threadFunction;
    thread->data = data;
    HANDLE hThread = (HANDLE)_beginthreadex(0, 0, start_routine, thread, 0, &thread->id);
    thread->handle = hThread;
    if (hThread != 0) {
        SetThreadPriority(hThread, THREAD_PRIORITY_HIGHEST);
    }
    return thread->handle == 0;
}
