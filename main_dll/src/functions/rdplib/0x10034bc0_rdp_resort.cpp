#include "rdplib.h"

// 0x10034bc0 rdp_resort (the Mac client's name) -- works out again when the connection is due and puts it in its place in conn_eventq. When it is the
// first one now and wakeThread is set, rdp_io_thread is woken with a packet to its own port
void __cdecl rdp_resort(connection_t* c, unsigned int wakeThread)
{
    timeout_data event_time;
    sockaddr_in localAddr;

    rdp_t* rdp = c->cn_rdp;
    connection_recalc_event_timeout(c, &event_time);
    umutex_t* queueLock = &rdp->conn_eventq.lock;
    EnterCriticalSection(queueLock);
    if (memcmp(&c->cn_event_time, &event_time, sizeof(timeout_data)) != 0) {
        c->cn_event_time = event_time;
        pqueue_resort_by_link(&rdp->conn_eventq.q, &c->cn_event_queue_link);
        void* first = pqueue_peek_head(&rdp->conn_eventq.q);
        if (c == first && rdp->wake_sent == 0 && wakeThread != 0) {
            int wakePacket = 0;
            if (rdp->udp_socket != -1) {
                localAddr = rdp->local_udp_addr;
                localAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
                sendto(rdp->udp_socket, (const char*)&wakePacket, 4, 0, (sockaddr*)&localAddr, sizeof(localAddr));
            } else {
                int ipxSocket = rdp->ipx_socket;
                if (ipxSocket != -1) {
                    sendto(ipxSocket, (const char*)&wakePacket, 4, 0, (sockaddr*)&rdp->local_ipx_addr, sizeof(rdp->local_ipx_addr));
                }
            }
            rdp->wake_sent = 1;
        }
    }
    LeaveCriticalSection(queueLock);
}
