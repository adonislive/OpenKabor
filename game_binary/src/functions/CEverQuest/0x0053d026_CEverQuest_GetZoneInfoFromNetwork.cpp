#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x007952f8; // ZoneInfoRecvd
extern int g_0x00799730; // weather_received
#include "EQMissile.h"

// 0x0053d026 CEverQuest_GetZoneInfoFromNetwork

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);  // 0x005e315c

unsigned int __cdecl crc32mem(char* buffer, long length);   // definer's C++ declaration; 0x0054ce78
#include "EQMisc.h"   // EqGetTime 0x004f35e0
// connection_connected 0x0055eca0 (rdplib.h)
// connection_get_disconnect_info 0x0055ed80 (rdplib.h)
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
// connection_close 0x0055eac0 (rdplib.h)
extern "C" void send_message(int, int, void*, int, int); // 0x0054e51a; send_message/OpCode
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" EQPlayer* GetPlayerFromName(const char*);                     // 0x005081db

#include "Packets.h"   // zoneRequest, message 0x4028 out


#include "CEverQuest.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" char strings_InitWorldDone[];   // 0x00612e1c (the block; uses below at offsets into it)
void CEverQuest::GetZoneInfoFromNetwork(char* playerName)   // 0x0053d026
{
    int startTime;
    disconnect_info_t disconnectInfo;
    zoneRequest msg;   // message 0x4028: this player's name and its checksum
    char errorMessageBuffer[128];
    int one = 1;

    g_0x007952f8 &= 0;
    g_0x00799730 &= 0;
    strcpy(msg.name, playerName);  // 0x005c63c0
    msg.checksum = crc32mem(msg.name, 0x20);   // 0x0054ce78
    send_message((int)&g_world, OP_ZoneEntry, &msg, sizeof(msg), one);   // 0x0054e51a
    startTime = EqGetTime();
    GameState = 4;

    while (GameState == 4) {
        ProcessMBox();
        if (passed_solo == 0) {
            int world = g_world;
            int connectionStatus;
            if (world != 0) {
                connectionStatus = connection_connected((connection_t*)(world));   // 0x0055eca0
                world = g_world;
            } else {
                connectionStatus = 0;
            }
            if (connectionStatus == 0) {
                if (world != 0) {
                    connection_get_disconnect_info((connection_t*)(world), &disconnectInfo, 0xc);   // 0x0055ed80
                    sprintf(errorMessageBuffer, "reason = %d", disconnectInfo.disconnect_reason);  // 0x005c5f6c; 0x00612b18
                } else {
                    strcpy(errorMessageBuffer, "g_world is NULL");  // 0x005c63c0; 0x00612b08
                }
                fdebug(strings_InitWorldDone + 532, (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x5556, errorMessageBuffer);   // 0x00564b10; 0x00613030; 0x00612ae0
                EQ_PC* charInfo = g_pCharInfo;
                if (charInfo != 0) {
                    fdebug("Character is %s.\n", (int)(charInfo)->Name);   // 0x00564b10; 0x00609714
                }
                Unknown38E48 = one;
                DisplayScreen("Discon.bmp");   // 0x00538ce6; 0x00612ab0
                Sleep(3000);
                GameState = 0xff;
                g_GameLoopExit = 0xca;
                AbortRequested = one;
                goto done;
            }
        }
        if (g_0x007952f8 != 0 && g_0x00799730 != 0) {
            if (g_pEntityList != 0) {
                g_pSelf = GetPlayerFromName(playerName);   // 0x005081db
                if (g_pSelf == 0) {
                    if (g_pCharInfo != 0) {
                        g_pSelf = GetPlayerFromName(g_pCharInfo->Name);   // 0x005081db
                    }
                    if (g_pSelf == 0) {
                        fdebug(strings_InitWorldDone + 504, (int)playerName);   // 0x00564b10; 0x00613014
                    }
                }
                g_pSelf->StandingState = 0x64;
                g_pCharInfo->StandingState = 0x64;
                g_pControlledMissile = 0;
                g_pControlledPlayer = g_pSelf;
                GameState = 0xfd;
                goto done;
            }
        } else {
            if (g_LeaveWorld == one) {   // 0x00799777
                fdebug(strings_InitWorldDone + 452, (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x557c);   // 0x00564b10; 0x00612fe0; 0x00612ae0
                goto cleanup;
            }
        }
        if ((unsigned int)(EqGetTime() - startTime) > 0x2bf20) {
            goto timeout;
        }
        Sleep(10);
    }
    goto done;

timeout:
    DisplayScreen("Respond.bmp");   // 0x00538ce6; 0x00609644
    Sleep(2000);
    EQTRACE((int)(strings_InitWorldDone + 384));   // 0x00402314; 0x00612f9c
    fdebug(strings_InitWorldDone + 308, (int)g_pEntityList);   // 0x00564b10; 0x00612f50

cleanup:
    Unknown38E48 = one;
    GameState = 0xff;
    g_GameLoopExit = 0xca;
    AbortRequested = one;
    if (g_world != 0) {
        connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
        g_world = 0;
    }
done:
    ;
}
