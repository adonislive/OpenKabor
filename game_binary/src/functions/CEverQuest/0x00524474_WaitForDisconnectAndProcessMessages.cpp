// 0x00524474 WaitForDisconnectAndProcessMessages
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "Packets.h"   // the constants this file now names
#include "EQMisc.h"   // EqGetTime 0x004f35e0
// connection_connected 0x0055eca0 (rdplib.h)
// rdp_receive 0x0055def0 (rdplib.h)
// msg_arrival_has_fin 0x005615b0 (rdplib.h)
void __cdecl net_shutdown(struct connection_t* conn);   // definer's C++ declaration; 0x0054d0d8
// msg_arrival_get_size 0x00561570 (rdplib.h)
// msg_arrival_get_data 0x00561580 (rdplib.h)
extern "C" void msg_new_text(char*);    // 0x004e25a1; msg_new_text
extern "C" void SpecialRenderWorldAndHandleKeyboardMouse();         // 0x005243e2
// fast_free 0x005613b0 (rdplib.h)
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x00805ca8;   // g_rdp (rdplib.h; its globals block says why the type stays); g_rdp

extern "C" __declspec(dllimport) void __stdcall Sleep(int);  // 0x005e315c Sleep
extern int g_0x00791464;  // DumpedMsgs
extern int g_0x007914b4;  // TellsSaved

void WaitForDisconnectAndProcessMessages()   // 0x00524474
{
    int startTime = EqGetTime();
    g_0x00791464 = 0;
    g_0x007914b4 = 0;
    while (true) {
        int connectionStatus = g_world ? connection_connected((connection_t*)(g_world)) : 0;   // 0x0055eca0
        if (connectionStatus == 0)
            goto LAB_00524546;
        int message = (int)rdp_receive((rdp_t*)g_rdp, (unsigned int)(int)(10000));   // 0x0055def0
        if (message != 0) {
            if (((int)msg_arrival_has_fin((msg_arrival_t*)message)) != 0) {   // 0x005615b0
                if (g_world != 0) {
                    net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
                    g_world = 0;
                }
            } else {
                if (msg_arrival_get_size((msg_arrival_t*)message) > 2) {   // 0x00561570
                    short* messageData = ((short*)msg_arrival_get_data((msg_arrival_t*)message));   // 0x00561580
                    if (*messageData == OP_ChannelMessage) {
                        msg_new_text((char*)(messageData + 1));   // 0x004e25a1
                        SpecialRenderWorldAndHandleKeyboardMouse();   // 0x005243e2
                    } else {
                        g_0x00791464 = g_0x00791464 + 1;
                    }
                }
            }
            fast_free((void*)(message));
        }
        if ((unsigned int)(EqGetTime() - startTime) > 120000)
            break;
        Sleep(1); // 0x005e315c
        SpecialRenderWorldAndHandleKeyboardMouse();   // 0x005243e2
    }
    fdebug((const char*)((int)"Timing out of wait_for_disconnect() after 60 seconds.\n"));   // 0x00564b10; 0x00611e80
LAB_00524546:
    if (g_world != 0) {
        net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
        g_world = 0;
    }
}
