#include "rdplib.h"

// 0x1003a970 usemaphore_destroy (the Mac client's name) -- closes the semaphore. It is also uthread_destroy: the DLL has one copy for both
void __cdecl usemaphore_destroy(usemaphore_t* sem)
{
    if (sem->semid != 0)
        CloseHandle(sem->semid);
}
