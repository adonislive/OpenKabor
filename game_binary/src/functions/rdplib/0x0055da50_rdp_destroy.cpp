// 0x0055da50 rdp_destroy
// __cdecl void rdp_destroy(rdp_t* rdp, int cleanup_mode)

#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" int  __stdcall htonl(int);   // 0x0056cf7e _htonl@4 (library_names.h:144; WSOCK32 linker stub; this file's types kept)
extern "C" int  __stdcall sendto(unsigned int, const char*, int, int, const void*, int);   // 0x0056cfcc _sendto@24 (library_names.h:157; WSOCK32 linker stub)
// uthread_wait_exit_code 0x00563b00 (rdplib.h)
// usemaphore_destroy 0x00561cb0 (rdplib.h)

#pragma optimize("t", on)
// 0x0055da50
void __cdecl rdp_destroy(rdp_t* rdp, int cleanup_mode)
{
    addr16 localhost_addr;
    int sendData;
    unsigned int s;

    if (rdp->io_thread_running != 1) {
        return;
    }
    if (cleanup_mode != 0) {
        rdp->app_is_waiting_for_exit = 1;
    } else {
        rdp->app_is_waiting_for_exit = 0;
    }
    sendData = 1;
    rdp->io_thread_running = 0;
    if (rdp->udp_socket != -1) {
        localhost_addr = rdp->local_udp_addr;
        localhost_addr.b = htonl(0x7f000001);   // the sockaddr_in address (+4): 127.0.0.1 // 0x0056cf7e
        sendto((unsigned int)rdp->udp_socket, (const char*)&sendData, 4, 0, (const void*)&localhost_addr, 0x10);   // 0x0056cfcc
    } else {
        s = (unsigned int)rdp->ipx_socket;
        if (s != 0xffffffff) {
            sendto(s, (const char*)&sendData, 4, 0, (const void*)&rdp->local_ipx_addr, 0xe);   // 0x0056cfcc
        }
    }
    if (cleanup_mode != 0) {
        uthread_wait_exit_code(&rdp->io_thread, (unsigned int*)(&sendData));   // 0x00563b00
        usemaphore_destroy((usemaphore_t*)&rdp->io_thread);   // 0x00561cb0
        free(rdp);  // 0x005c7bed
    }
}
#pragma optimize("", on)
