#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0054cfb3 net_connect
// 14 calls (12 cdecl + 2 returning ptr/int), 13 branches, goto label_086 & done
// Uses g_rdp at 0x00805ca8

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
   // 0x0055da50
   // 0x0055d560
// rdp_connect 0x0055dd50 (rdplib.h)
// connection_app_ptr 0x0055ecb0 (rdplib.h)
   // 0x00560f90
   // 0x0055ec90

extern "C" void* g_0x00805ca8;   // g_rdp (rdplib.h; its globals block says why the type stays); 0x00805ca8
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); 0x007952fc


// Mac's short port (__Z11net_connectPP12connection_tPcs) was tried: net_connect came out 2 bytes shorter,
// 0 of 4; the port stays int.
int __cdecl net_connect(connection_t** connection, char* host, int port)   // 0x0054cfb3
{
    int result;
    int zero = 0;

    fdebug("net_connect(), (g_rdp=0x%08x, g_world=0x%08x) before receive\n", g_rdp, g_world);   // 0x00564b10; 0x0061b0e0
 // fdebug
    if (g_rdp != 0) {
        fdebug("net_connect: destroying old g_rdp at 0x%08x\n", g_rdp);   // 0x00564b10; 0x0061b0b0
 // fdebug
        rdp_destroy((rdp_t*)(g_rdp), zero);   // 0x0055da50
 // rdp_destroy
        g_rdp = 0;
    }
    result = rdp_create((rdp_t**)(&g_rdp), (unsigned short)zero, 1, (unsigned int)(int)(0x40000002));   // 0x0055d560
 // rdp_create 0x0055d560
    if (result != 0) {
        fdebug("*** ERROR: net_connect: rdp create failed...\n");   // 0x00564b10; 0x0061b080
 // fdebug
        goto done_check;
    }
    {
        short s = (short)port;
        fdebug("net_connect: rdp 0x%08x is connecting to %s:%d...\n", g_rdp, host, (int)s);   // 0x00564b10; 0x0061b04c
 // fdebug
        result = rdp_connect((rdp_t*)g_rdp, connection, host, port, 1);   // 0x0055dd50
 // rdp_connect
        if (result != 0) {
            fdebug("*** ERROR: net_connect: rdp connect failed...\n");   // 0x00564b10; 0x0061b01c
 // fdebug
            goto done_check;
        }
        *(int*)connection_app_ptr(*connection) = 0x200;   // 0x0055ecb0
 // connection_app_ptr
        fdebug("net_connect: I am connected to %s:%d...\n", host, (int)s);   // 0x00564b10; 0x0061aff0
 // fdebug
        connection_set_max_data_rate(*connection, 0x1400);   // 0x00560f90
 // connection_set_max_data_rate
        connection_set_send_buffer_size(*connection, 0x40000);   // 0x0055ec90
 // connection_set_send_buffer_size
    }

done_check:
    if (result != 0) {
        fdebug("*** ERROR: net_connect: cleaning up connection...\n");   // 0x00564b10; 0x0061afbc
 // fdebug
        if (g_rdp != 0) {
            rdp_destroy((rdp_t*)(g_rdp), 0);   // 0x0055da50
 // rdp_destroy
            g_rdp = 0;
        }
    }
    fdebug("net_connect: returning %lu...\n", result);   // 0x00564b10; 0x0061af9c
 // fdebug
    return result;
}
