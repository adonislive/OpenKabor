#include "rdplib.h"
#include <stdlib.h>

// 0x10036a30 rdp_destroy (the Mac client's name) -- stops the domain's thread, which frees everything. With waitForExit it returns after that,
// otherwise at once
void __cdecl rdp_destroy(rdp_t* rdp, int waitForExit)
{
    sockaddr_in localhost_addr;
    unsigned int sendData;   // what wakes the thread, later also its exit code: the DLL has one variable for the two

    if (rdp->io_thread_running != 1)
        return;
    if (waitForExit != 0)
        rdp->app_is_waiting_for_exit = 1;
    else
        rdp->app_is_waiting_for_exit = 0;
    sendData = 1;
    rdp->io_thread_running = 0;
    if (rdp->udp_socket != -1) {
        localhost_addr = rdp->local_udp_addr;
        localhost_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        sendto(rdp->udp_socket, (const char*)&sendData, 4, 0, (sockaddr*)&localhost_addr, sizeof(localhost_addr));
    } else if (rdp->ipx_socket != -1) {
        sendto(rdp->ipx_socket, (const char*)&sendData, 4, 0, (sockaddr*)&rdp->local_ipx_addr, sizeof(rdp->local_ipx_addr));
    }
    if (waitForExit != 0) {
        uthread_wait_exit_code(&rdp->io_thread, &sendData);
        usemaphore_destroy((usemaphore_t*)&rdp->io_thread);   // uthread_destroy: the DLL has one copy for both
        free(rdp);
    }
}
