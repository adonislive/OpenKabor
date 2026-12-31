#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x0055ca10 rdp_destroy_internal
// __cdecl, ESI=connection_state, EBP=the event queue, EBX/EDI reused
// Callee-saved: EBX, EBP, ESI, EDI

// pqueue_remove_head 0x00561890 (rdplib.h)
// connhash_subref 0x00561c20 (rdplib.h)
// connection_destroy 0x0055e180 (rdplib.h)
// list_remove_head 0x00561e10 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
extern "C" int  __stdcall closesocket(int);   // 0x0056cfae _closesocket@4 (library_names.h:152; WSOCK32 linker stub; this file's types kept)
extern "C" int  __stdcall WSACleanup();   // 0x0056cfa8 _WSACleanup@0 (library_names.h:151; WSOCK32 linker stub)
// serial_destroy 0x00563250 (rdplib.h)
// connhash_destroy 0x00561a50 (rdplib.h)
// serial_rx_destroy 0x00564920 (rdplib.h)
// usemaphore_destroy 0x00561cb0 (rdplib.h)
void __cdecl list_destroy(int);   // definer's C++ declaration; 0x005aac00
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*); // 0x005e3104 DeleteCriticalSection

// 0x0055ca10
void __cdecl rdp_destroy_internal(rdp_t* rdp)
{
    eventq_t* eventq = &rdp->conn_eventq;

    int entry = (int)pqueue_remove_head(&eventq->q);   // 0x00561890
    if (entry != 0) {
        do {
            int block = (int)connhash_subref(&rdp->addr_map, (connection_t*)(entry));   // 0x00561c20
            connection_destroy((connection_t*)(block));   // 0x0055e180
            free((void *)(block));  // 0x005c7bed
            entry = (int)pqueue_remove_head(&eventq->q);   // 0x00561890
        } while (entry != 0);
    }

    int item = (int)list_remove_head((list_t*)&rdp->message_rxq);   // 0x00561e10
    while (item != 0) {
        fast_free((void*)(item));
        item = (int)list_remove_head((list_t*)&rdp->message_rxq);   // 0x00561e10
    }

    int item2 = (int)list_remove_head((list_t*)&rdp->external_rxq);   // 0x00561e10
    while (item2 != 0) {
        fast_free((void*)(item2));
        item2 = (int)list_remove_head((list_t*)&rdp->external_rxq);   // 0x00561e10
    }

    if (rdp->udp_socket != -1) closesocket(rdp->udp_socket);   // 0x0056cfae
    rdp->udp_socket = -1;
    if (rdp->icmp_socket != -1) closesocket(rdp->icmp_socket);   // 0x0056cfae
    rdp->icmp_socket = -1;
    if (rdp->trace_socket != -1) closesocket(rdp->trace_socket);   // 0x0056cfae
    rdp->trace_socket = -1;
    if (rdp->ipx_socket != -1) closesocket(rdp->ipx_socket);   // 0x0056cfae
    rdp->ipx_socket = -1;

    if (rdp->startup != 0) {
        WSACleanup();   // 0x0056cfa8
        rdp->startup = 0;
    }

    serial_destroy(&rdp->serial);   // 0x00563250
    connhash_destroy(&rdp->addr_map);
    serial_rx_destroy((serial_rx_t*)&eventq->q);   // 0x00564920; label candidate: pqueue_destroy -- the queue's array is freed through this body

    void (__stdcall* delCS)(void*) = DeleteCriticalSection; // 0x005e3104
    delCS(&eventq->lock);
    usemaphore_destroy(&rdp->receive_semaphore);   // 0x00561cb0
    list_destroy((int)&rdp->message_rxq);   // 0x005aac00; list_destroy
    delCS(&rdp->message_rxq_mutex);
    list_destroy((int)&rdp->external_rxq);   // 0x005aac00; list_destroy
    delCS(&rdp->external_rxq_mutex);

    if (rdp->app_is_waiting_for_exit == 0) {
        usemaphore_destroy((usemaphore_t*)&rdp->io_thread);   // 0x00561cb0
        free(rdp);  // 0x005c7bed
    }
}
