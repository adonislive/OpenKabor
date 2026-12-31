#include "rdplib.h"

// 0x1003a990 usemaphore_create (the Mac client's name) -- makes a semaphore that starts at 0. Returns 0, or 3 when Windows doesn't make one
unsigned int __cdecl usemaphore_create(usemaphore_t* sem)
{
    int result = 0;
    sem->semid = CreateSemaphoreA(0, 0, 0x7fffffff, 0);
    if (sem->semid == 0)
        result = 3;
    return result;
}
