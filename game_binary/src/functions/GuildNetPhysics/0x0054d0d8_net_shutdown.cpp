#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" int g_0x00805ca8;   // g_rdp (rdplib.h; its globals block says why the type stays)
   // 0x0055de90
   // 0x0055da50

// 0x0054d0d8 net_shutdown
void __cdecl net_shutdown(connection_t* conn)   // 0x0054d0d8
{
    if (conn) {
        connection_close_wait((connection_t*)((char*)conn), 10000, 0);   // 0x0055de90
 // connection_close_wait
    }
    rdp_destroy((rdp_t*)(g_rdp), 0);   // 0x0055da50
 // rdp_destroy
    g_rdp = 0;
}
