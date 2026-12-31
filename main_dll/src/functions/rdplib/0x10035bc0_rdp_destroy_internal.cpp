#include <stdlib.h>
#include "rdplib.h"

// 0x10035bc0 rdp_destroy_internal (the Mac client's name) -- frees the connections, the messages that are waiting and everything else of the domain,
// and closes its sockets; the domain itself too, unless rdp_destroy waits and does that
void __cdecl rdp_destroy_internal(rdp_t* rdp)
{
    eventq_t* eventq = &rdp->conn_eventq;

    connection_t* queued = (connection_t*)pqueue_remove_head(&eventq->q);
    while (queued != 0) {
        connection_t* c = connhash_subref(&rdp->addr_map, queued);
        connection_destroy(c);
        free(c);
        queued = (connection_t*)pqueue_remove_head(&eventq->q);
    }

    void* message = list_remove_head(&rdp->message_rxq.list);
    while (message != 0) {
        fast_free(message);
        message = list_remove_head(&rdp->message_rxq.list);
    }

    void* external_message = list_remove_head(&rdp->external_rxq.list);
    while (external_message != 0) {
        fast_free(external_message);
        external_message = list_remove_head(&rdp->external_rxq.list);
    }

    if (rdp->udp_socket != -1) closesocket(rdp->udp_socket);
    rdp->udp_socket = -1;
    if (rdp->icmp_socket != -1) closesocket(rdp->icmp_socket);
    rdp->icmp_socket = -1;
    if (rdp->trace_socket != -1) closesocket(rdp->trace_socket);
    rdp->trace_socket = -1;
    if (rdp->ipx_socket != -1) closesocket(rdp->ipx_socket);
    rdp->ipx_socket = -1;

    if (rdp->startup != 0) {
        WSACleanup();
        rdp->startup = 0;
    }

    serial_destroy(&rdp->serial);
    connhash_destroy(&rdp->addr_map);
    pqueue_destroy(&eventq->q);

    DeleteCriticalSection(&eventq->lock);
    usemaphore_destroy(&rdp->receive_semaphore);
    list_destroy(&rdp->message_rxq.list);
    DeleteCriticalSection(&rdp->message_rxq_mutex);
    list_destroy(&rdp->external_rxq.list);
    DeleteCriticalSection(&rdp->external_rxq_mutex);
    DeleteCriticalSection(&rdp->open_count_mutex);

    if (rdp->app_is_waiting_for_exit == 0) {
        usemaphore_destroy((usemaphore_t*)&rdp->io_thread);   // uthread_destroy: the DLL has one copy for both
        free(rdp);
    }
}
