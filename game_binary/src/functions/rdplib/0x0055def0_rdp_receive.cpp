// COMPILE_FLAGS: /O1 /Gy /GX
// Source shape: R = the region-ending `fin: return message_id;` keeps its fall-through predecessor (the
// loop fall-out) so it SURVIVES the cross-jump; E1 jumps INTO it (`goto fin`, const 0 -> post-lay split);
// E2 is an explicit return (own block, CSE-emptied pre-lay -> $L304); the final `done: return message_id;`
// is fed ONLY by X (`goto done`), so it is non-constant through the lay, == R, gets merged into R and drags
// $L304 next to R's reload -- with C (sunk to the region end) landing after it.
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);   // 0x005e3138 EnterCriticalSection (via __imp__)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);   // 0x005e313c LeaveCriticalSection (via __imp__)

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

// list_remove_head 0x00561e10 (rdplib.h)
// serial_recv_from 0x00563340 (rdplib.h)
// rdp_handle_data_recv 0x0055be40 (rdplib.h)
// serial_set_time_next_recv 0x005639c0 (rdplib.h)
// usemaphore_decrement 0x00561d00 (rdplib.h)

#pragma optimize("t", on)
// 0x0055def0
msg_arrival_t* __cdecl rdp_receive(rdp_t* rdp, unsigned int timeout_ms)
{
    int message_id = 0;
    unsigned int* ptm = &timeout_ms;
    unsigned int tm = *ptm;
    unsigned int remaining_timeout = tm;
    unsigned int timeout_deadline;
    unsigned char packet_header[16];
    unsigned int packet_buffer[134];
    int removed;

    if (rdp == 0) {
        goto fin;
    }
    EnterCriticalSection(&rdp->external_rxq_mutex); // 0x005e3138
    message_id = (int)list_remove_head((list_t*)&rdp->external_rxq);   // 0x00561e10
    LeaveCriticalSection(&rdp->external_rxq_mutex); // 0x005e313c
    if (message_id != 0) {
        return (msg_arrival_t*)message_id;
    }
    if (message_id == 0) {
        if (tm != 0 && tm != 0xffffffff) {
            timeout_deadline = time_get_ms() /* 0x00562fe0 */ + tm;
        }
        do {
            do {
                if (rdp->serial.file != (void*)-1) {
                    unsigned int recv;
                    do {
                        recv = ((unsigned int)serial_recv_from(&rdp->serial, (char*)(packet_buffer), 0x218, (sockaddr_com*)(packet_header)));   // 0x00563340
                        rdp_handle_data_recv(rdp, (char*)(packet_buffer), recv, (unsigned char*)(packet_header));   // 0x0055be40
                    } while (recv != 0xffffffff);
                    serial_set_time_next_recv(&rdp->serial, (int)(unsigned int)(time_get_ms() /* 0x00562fe0 */ + 100));
                }
                if (!usemaphore_decrement(&rdp->receive_semaphore, remaining_timeout)) {   // 0x00561d00
                    goto done;
                }
                EnterCriticalSection(&rdp->message_rxq_mutex); // 0x005e3138
                EnterCriticalSection(&rdp->external_rxq_mutex); // 0x005e3138
                {
                    rxq_t* src = &rdp->message_rxq;   // the io thread's queue moves to the app's whole
                    rdp->external_rxq = *src;
                    memset(src, 0, sizeof(rxq_t));
                }
                removed = (int)list_remove_head((list_t*)&rdp->external_rxq);   // 0x00561e10
                message_id = removed;
                LeaveCriticalSection(&rdp->external_rxq_mutex); // 0x005e313c
                LeaveCriticalSection(&rdp->message_rxq_mutex); // 0x005e313c
                if (removed != 0 || tm == 0) {
                    return (msg_arrival_t*)removed;
                }
            } while (tm == 0xffffffff);
            remaining_timeout = timeout_deadline - time_get_ms() /* 0x00562fe0 */;
        } while (0 < (int)remaining_timeout);
fin:
        return (msg_arrival_t*)message_id;
    }
done:
    return (msg_arrival_t*)message_id;
}
#pragma optimize("", on)
