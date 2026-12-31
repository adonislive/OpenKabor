// 0x0054d109 wait_for_disconnect

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x00805ca8;   // g_rdp (rdplib.h; its globals block says why the type stays); g_rdp

#include "EQMisc.h"   // EqGetTime 0x004f35e0
// connection_connected 0x0055eca0 (rdplib.h)
// rdp_receive 0x0055def0 (rdplib.h)
// msg_arrival_has_fin 0x005615b0 (rdplib.h)
void __cdecl net_shutdown(struct connection_t* conn);   // definer's C++ declaration; 0x0054d0d8
// fast_free 0x005613b0 (rdplib.h)
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(dllimport) void __stdcall Sleep(int); // 0x005e315c Sleep ptr

void __cdecl wait_for_disconnect(void)   // 0x0054d109
{
    unsigned int startTime = ((unsigned int)EqGetTime());
    while (1) {
        int connected;
        if (g_world != 0)
            connected = connection_connected((connection_t*)(g_world));   // 0x0055eca0
        else
            connected = 0;
        if (connected == 0)
            goto end;
        int result = (int)rdp_receive((rdp_t*)g_rdp, (unsigned int)(int)(0x2710));   // 0x0055def0
        if (result != 0) {
            if (((int)msg_arrival_has_fin((msg_arrival_t*)result)) != 0 && g_world != 0) {   // 0x005615b0
                net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
                g_world = 0;
            }
            fast_free((void*)(result));
        }
        if (((unsigned int)EqGetTime()) - startTime > 0x1d4c0)
            break;
        Sleep(1); // 0x005e315c
    }
    fdebug((const char*)((int)"Timing out of wait_for_disconnect() after 60 seconds.\n"));   // 0x00564b10; 0x00611e80
end:
    if (g_world != 0) {
        net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
        g_world = 0;
    }
}
