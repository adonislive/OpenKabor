
// 0x00548141 CEverQuest::GetSingleMessage
#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "Packets.h"   // the constants this file now names
int __cdecl wait_message(void);   // definer's C++ declaration; 0x0054cea7
   // 0x00561580
   // 0x005613b0
extern "C" void __cdecl msg_new_text(short*);   // 0x004e25a1
   // 0x0055eca0
   // 0x0055ed80
extern "C" int __cdecl sprintf(char*, const char*, ...);   // real library name; 0x005c5f6c
extern "C" char* __cdecl strcpy(char*, const char*);   // real library name; 0x005c63c0
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" __declspec(dllimport) void __stdcall Sleep(int); // 0x005e315c Sleep
#pragma optimize("y", off)
#include "CEverQuest.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" char strings_DisconnectedAtZStatusGoingToFrom[];   // 0x00613c74 (the block; uses below at offsets into it)
int CEverQuest::GetSingleMessage(unsigned int targetOpcode, int timeout)   // 0x00548141
{
    int result = 0;
    unsigned int deadline = EqGetTime() + timeout;
    do {
        int msg = wait_message();   // 0x0054cea7
 // gsm_wait_message
        if (msg) {
            short* data = ((short*)msg_arrival_get_data((msg_arrival_t*)msg));   // 0x00561580
 // gsm_msg_data
            short opcode = data[0];
            if ((unsigned short)opcode == targetOpcode) {
                result = msg;
                goto done;
            }
            if (opcode == OP_ChannelMessage)
                msg_new_text(data + 1);   // 0x004e25a1
 // gsm_msg_new_text
            fast_free((void*)(msg));
 // gsm_msg_free
        } else {
            int conn = g_world;
            int hasData;
            if (conn) {
                hasData = connection_connected((connection_t*)(conn));   // 0x0055eca0
 // gsm_conn_connected
                conn = g_world;
            } else {
                hasData = 0;
            }
            if (!hasData) {
                char errBuf[128];
                if (conn) {
                    disconnect_info_t discInfo;
                    connection_get_disconnect_info((connection_t*)(conn), &discInfo, 0xc);   // 0x0055ed80
 // gsm_conn_disc
                    sprintf(errBuf, "reason = %d", discInfo.disconnect_reason); // gsm_sprintf; 0x00612b18
                } else {
                    strcpy(errBuf, "g_world is NULL"); // gsm_strcpy; 0x00612b08
                }
                int one = 1;
                Unknown38E48 = one;
                DisplayScreen("Discon.bmp");   // 0x00612ab0
                ((void (__stdcall*)(int))(int)Sleep)(0xbb8); // 0x005e315c; cast kept on purpose (measured): without it the expression is not a function (C2064)
                AbortRequested = one;
                GameState = 0xff;
                g_GameLoopExit = 0xca;
                return 0;
            }
        }
    } while (EqGetTime() <= deadline);
    fdebug(strings_DisconnectedAtZStatusGoingToFrom + 300);   // 0x00564b10; 0x00613da0
 // gsm_fdebug
done:
    return result;
}
#pragma optimize("y", on)
