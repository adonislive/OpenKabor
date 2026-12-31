#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0054cea7 wait_message
// Source shape: while (msg == 0), top-tested, a register-free natural exit
int __cdecl fdebug(const char* fmt, ...);   // the definer's C++ declaration (0x00564b10_fdebug.cpp)
// rdp_receive 0x0055def0 (rdplib.h)
// msg_arrival_get_sender 0x005615a0 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// connection_app_ptr 0x0055ecb0 (rdplib.h)
// connection_close 0x0055eac0 (rdplib.h)
// msg_arrival_get_size 0x00561570 (rdplib.h)
// msg_arrival_has_fin 0x005615b0 (rdplib.h)
// connection_connected 0x0055eca0 (rdplib.h)

extern "C" int g_0x00805ca8;   // g_rdp (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


int __cdecl wait_message(void)   // 0x0054cea7
{
    int msg = 0;
    int conn;

    while (msg == 0) {
        fdebug("wait_message(), (g_rdp=0x%08x, g_world=0x%08x) before receive\n", g_rdp, g_world);   // 0x00564b10; 0x0061af5c
        msg = (int)rdp_receive((rdp_t*)g_rdp, (unsigned int)(int)(10000));   // 0x0055def0
        fdebug("wait_message(), after receive, msg is 0x%08x\n", msg);   // 0x00564b10; 0x0061af2c
        if (msg == 0) {
            fdebug("*** ERROR: wait_message(), no message, bailing\n");   // 0x00564b10; 0x0061adec
            return 0;
        }
        conn = (int)msg_arrival_get_sender((msg_arrival_t*)msg);   // 0x005615a0
        if (conn == 0) {
            fast_free((void*)(msg));
            fdebug("*** ERROR: wait_message(), connectionless message discarded \n");   // 0x00564b10; 0x0061aeec
            msg = 0;
            continue;
        }
        if (*((int*)connection_app_ptr((connection_t*)(conn))) == 0) {   // 0x0055ecb0
            connection_close((connection_t*)conn, 0, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
            fast_free((void*)(msg));
            msg = 0;
            fdebug("*** ERROR: wait_message(), client accepts no connections\n");   // 0x00564b10; 0x0061aeb0
        }
    }

    if (msg_arrival_get_size((msg_arrival_t*)msg) < 2 ||   // 0x00561570
        ((int)msg_arrival_has_fin((msg_arrival_t*)msg)) ||   // 0x005615b0
        !connection_connected((connection_t*)(conn))) {   // 0x0055eca0
        fdebug("*** ERROR: wait_message(), failed: msg = 0x%08x, sender 0x%08x, size = %d, fin = %d, connected = %d\n", msg, conn,   // 0x00564b10; 0x0061ae48
               msg_arrival_get_size((msg_arrival_t*)msg),   // 0x00561570
               ((int)msg_arrival_has_fin((msg_arrival_t*)msg)),   // 0x005615b0
               connection_connected((connection_t*)(conn)));   // 0x0055eca0
        fast_free((void*)(msg));
        msg = 0;
    }

    fdebug("wait_message is returning: msgptr = 0x%08x\n", msg);   // 0x00564b10; 0x0061ae1c
    return msg;
}
