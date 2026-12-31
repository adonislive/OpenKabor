#include "EQ_PC.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" unsigned char g_0x007ce44c[];   // container of the data around 0x007ce44c
#include <string.h>  // strlen (the real C runtime header)

// 0x0053dcc5 CEverQuest::IFoundMyVehicle
#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a

#include "CEverQuest.h"
extern "C" __declspec(dllimport) void __stdcall Sleep(int);   // 0x005e315c Sleep
extern "C" char strings_InitWorldDone[];   // 0x00612e1c (the block; uses below at offsets into it)
unsigned char CEverQuest::IFoundMyVehicle()   // 0x0053dcc5
{
    char* name = g_pCharInfo->VehicleName;
    char found = 0;
    if ((unsigned int)strlen(name) < 1)  // 0x005c69d0
        return 0;
    g_OnVehicle = 1;   // 0x007ce44d
    int startTime = EqGetTime();
    EQTRACE(strings_InitWorldDone + 1064, g_pCharInfo->VehicleName);   // 0x00402314; 0x00613244
    char* name2 = g_pCharInfo->VehicleName;
    int len = strlen(name2);  // 0x005c69d0
    send_message((int)&g_world, OP_IFoundMyVehicle, name2, len + 1, 1);   // 0x0054e51a
    while (1) {
        ProcessMBox();
        if (g_VehicleFound != 0) {   // 0x007ce44c
            g_VehicleFound = 0;   // 0x007ce44c
            found = 1;
            break;
        }
        int now = EqGetTime();
        if ((unsigned int)(now - startTime) > 60000) {
            EQTRACE(strings_InitWorldDone + 1028);   // 0x00402314; 0x00613220
            g_OnVehicle = 0;   // 0x007ce44d
            goto done;
        }
        Sleep(10);   // 0x005e315c
    }
done:
    return found;
}
