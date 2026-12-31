#include "rdplib.h"

// 0x1003c5f0 start_routine (the Mac client's name) -- where Windows starts the thread: calls the function that was passed to uthread_create
unsigned int __stdcall start_routine(void* thread)
{
    uthread_t* started = (uthread_t*)thread;
    started->proc(started->data);
    return 0;
}
