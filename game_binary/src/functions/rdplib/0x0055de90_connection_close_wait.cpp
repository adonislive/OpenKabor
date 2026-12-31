// 0x0055de90 connection_close_wait
// uthread_init 0x00563b60 (rdplib.h)
// uevent_create 0x00564180 (rdplib.h)
// connection_close 0x0055eac0 (rdplib.h)
// uevent_wait 0x005641b0 (rdplib.h)
// usemaphore_destroy 0x00561cb0 (rdplib.h)

// Source shape: the join CLONE-vs-SHARE is a duplicate-vs-shared-jmp decision. Per
// +, that
// pick is flipped by whether c2 has ALREADY lowered a function in this TU.
// This file has a preceding body and uses the plain clone-form Structure A
// (return result -> mov eax,esi); where the first-in-TU bit governs the join, it
// shares at ZERO extra bytes.
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void g_ctx_pad_connection_close_wait(void) { }   // 0x0055de90; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)
#pragma optimize("t", on)
// 0x0055de90 connection_close_wait
unsigned int connection_close_wait(connection_t* c, unsigned int timeout_ms, unsigned int* all_acked)   // third parameter is a pointer passed on to connection_close 0x0055eac0, as all_acked in rdp-main2
{
    uevent_t event;   // uthread_init and usemaphore_destroy are the folded bodies that clear and close a handle's word
    uthread_init((uthread_t*)(&event));   // 0x00563b60
    int result = uevent_create(&event);   // 0x00564180
    if (result != 0) {
        result = 1;
    } else {
        connection_close(c, timeout_ms, all_acked, &event);   // 0x0055eac0
        uevent_wait(&event);   // 0x005641b0
    }
    usemaphore_destroy((usemaphore_t*)(&event));   // 0x00561cb0
    return result;
}
#pragma optimize("", on)
