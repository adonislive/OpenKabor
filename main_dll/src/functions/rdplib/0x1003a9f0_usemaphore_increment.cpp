#include "rdplib.h"

// 0x1003a9f0 usemaphore_increment (the Mac client's name) -- signals the semaphore once
void __cdecl usemaphore_increment(usemaphore_t* sem)
{
    ReleaseSemaphore(sem->semid, 1, 0);
}
