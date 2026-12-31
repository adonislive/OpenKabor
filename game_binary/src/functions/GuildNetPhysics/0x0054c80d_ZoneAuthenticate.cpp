#include <stdio.h>  // fclose, fopen, fprintf, fscanf (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "Packets.h"   // ZoneServerInfo_Struct, message 0x8004
// 0x0054c80d ZoneAuthenticate, __cdecl

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

void __cdecl net_shutdown(struct connection_t* conn);   // definer's C++ declaration; 0x0054d0d8
extern "C" int  __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub; this file's parameter types kept)
int __cdecl net_connect(struct connection_t** connection, char* host, int port);   // definer's C++ declaration; 0x0054cfb3
extern "C" int  send_message(int, int, int, int, int); // 0x0054e51a; send_message/OpCode
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
// connection_connected 0x0055eca0 (rdplib.h)


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct ZA_Locals {
    float finalDataRate;   // offset 0  -> [ebp-0x10]
    int   retryCount;      // offset 4  -> [ebp-0xc]
    int   connectionStatus;// offset 8  -> [ebp-8]
    float dataRate;        // offset 0xc-> [ebp-4]
};

int __cdecl ZoneAuthenticate(ZoneServerInfo_Struct& serverInfo)   // 0x0054c80d; message 0x8004: the zone server to connect to
{
    ZA_Locals L;
    L.dataRate = 5.0f;

    g_world = 0;              // World = 0
    L.retryCount = 3;
    net_shutdown(0);               // 0x0054d0d8; net_shutdown(0)
    g_world = 0;              // World = 0

    int configFile = ((int)fopen((const char *)((int)"DataRate.txt"), (const char *)((int)"rt")));  // 0x005c7486; 0x0061a3f0; 0x00601fe0
    if (configFile == 0) {
        L.dataRate = 5.0f;
        int fileHandle = ((int)fopen((const char *)((int)"DataRate.txt"), (const char *)((int)"wt")));  // 0x005c7486; 0x0061a3f0; 0x005fe6d4
        if (fileHandle != 0) {
            fprintf((FILE *)(fileHandle), (const char *)((int)"%2.1f"), (double)L.dataRate);  // 0x005c7a06; 0x0061a3e8
            fclose((FILE *)(fileHandle));  // 0x005c72c1
        }
    } else {
        if (fscanf((FILE *)(configFile), (const char *)((int)"%f"), (int)&L.dataRate) != 1) {  // 0x005ca39c; 0x0060c930
            fclose((FILE *)(configFile));  // 0x005c72c1
            L.dataRate = 5.0f;
            int fileHandle = ((int)fopen((const char *)((int)"DataRate.txt"), (const char *)((int)"wt")));  // 0x005c7486; 0x0061a3f0; 0x005fe6d4
            if (fileHandle != 0) {
                fprintf((FILE *)(fileHandle), (const char *)((int)"%2.1f"), (double)L.dataRate);  // 0x005c7a06; 0x0061a3e8
                fclose((FILE *)(fileHandle));  // 0x005c72c1
            }
        } else {
            fclose((FILE *)(configFile));  // 0x005c72c1
        }
    }

    if (L.dataRate < 2.0f)   // 0x005e84e0
        L.dataRate = 2.0f;   // 0x005e84e0
    else if (L.dataRate > 15.0f)   // 0x005e44d4
        L.dataRate = 15.0f;   // 0x005e44d4
    L.finalDataRate = L.dataRate;

    while (true) {
        do {
            L.connectionStatus = net_connect((connection_t**)&g_world, serverInfo.ip,   // 0x0054cfb3
                                            ntohs(serverInfo.port));   // 0x0056cf66
            if (L.connectionStatus == 0) {
                send_message((int)&g_world, OP_DataRate, (int)&L.finalDataRate, 4, 1);   // 0x0054e51a
                if (g_world == 0) {
                    fdebug((const char*)((int)"Zone Connect -- Error setting datarate.\n"));   // 0x00564b10; 0x0061a3bc
                    L.connectionStatus = -1;
                } else {
                    if (connection_connected((connection_t*)(g_world)) != 0) {   // 0x0055eca0
                        goto done;
                    }
                }
                Sleep(1000);
            } else {
                fdebug((const char*)((int)"Zone Connect -- Error connecting to zone.\n"));   // 0x00564b10; 0x0061a390
            }
        } while (L.connectionStatus == 0);

        if (g_world != 0) {
            net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
            g_world = 0;
        }
        Sleep(1000);
        L.retryCount--;
        if (L.retryCount <= 0) break;
        fdebug((const char*)((int)"Zone Connect -- Retrying connection.\n"));   // 0x00564b10; 0x0061a368
    }
done:
    return L.connectionStatus;
}
