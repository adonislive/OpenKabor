#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00561cb0 usemaphore_destroy
typedef void* HANDLE;
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE h);
// 0x00561cb0
// label: one body for several callers' handles: rdp_destroy 0x0055da50 and rdp_destroy_internal 0x0055ca10 pass
// rdp_t::io_thread (uthread_t) and receive_semaphore (usemaphore_t), connection_close_wait 0x0055de90 its uevent_t; each
// starts with its handle, and the callers whose struct is another cast it to rdp-main2's usemaphore_t*.
void __cdecl usemaphore_destroy(usemaphore_t* sem) {
    HANDLE h = sem->semid;
    if (h) {
        CloseHandle(h);
    }
}
