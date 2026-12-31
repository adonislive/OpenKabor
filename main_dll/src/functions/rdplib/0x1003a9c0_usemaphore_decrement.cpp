#include "rdplib.h"

// 0x1003a9c0 usemaphore_decrement (the Mac client's name) -- waits for the semaphore, up to timeout milliseconds. Returns 1 when it came, otherwise 0
unsigned int __cdecl usemaphore_decrement(usemaphore_t* sem, unsigned int timeout)
{
    int signaled = 0;
    if (WaitForSingleObjectEx(sem->semid, timeout, 0) == 0)
        signaled = 1;
    return signaled;
}
