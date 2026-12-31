#include "rdplib.h"

// 0x1003c5e0 uthread_init (the Mac client's name) -- sets up the record of a thread that hasn't been started. It is also usemaphore_init: the DLL has one
// copy for both
void __cdecl uthread_init(uthread_t* thread)
{
    thread->handle = 0;
}
