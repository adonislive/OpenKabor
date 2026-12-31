// COMPILE_FLAGS: /Og /Oy
#include "rdplib.h"   // rdplib declarations (real names, one header)
// this file also carried copies of the uevent.c neighbours under their old g_0x names
// (uevent_create, uevent_wait, the CloseHandle function) and the Win32 declarations they used. Nothing referenced them,
// each has its own definer file, and they followed this function, so they were removed

// 0x00563b60 uthread_init
// label: one body for several callers' objects, each starting with its handle: rdp_init 0x0055d480 passes rdp_t::io_thread
// (uthread_t, rdp-main2's type) and receive_semaphore (usemaphore_t), connection_close_wait 0x0055de90 its uevent_t; those
// two cast.
void __cdecl uthread_init(uthread_t* event_ptr)
{
    event_ptr->handle = 0;
}
