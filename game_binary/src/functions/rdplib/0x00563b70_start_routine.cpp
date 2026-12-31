#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "EQMisc.h"

// 0x00563b70 start_routine
#pragma optimize("t", on)
// 0x00563b70
unsigned int __stdcall start_routine(void* threadContext) {   // threadContext: the uthread_t uthread_create 0x00563b90 filled
    uthread_t* t = (uthread_t*)threadContext;
    void* arg = t->data;
    t->proc(arg);
    return 0;
}
#pragma optimize("", on)
