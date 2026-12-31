// 0x004f43e2 do_switchzone
// Mac __Z13do_switchzoneP8EQPlayerPc, PPC do_switchzone__FP8EQPlayerPc (in this function's slot, between do_kill and
// do_servers, ours 0x004f45af and 0x004f43bc), and eqgame's own string "in do_switchzone, getting safe coords" (the fdebug
// 0x00564b10 call below). Ours was _zone (C name __zone), for the /zone command; the old label was
// "/zone: the loop compare + the six tail".
// The loop compare and the tail's six
// uses of 1 ride a loop-carried variable (multi-def phi at the loop header) so they
// form their OWN value node: the loop compare emits cmp eax,1 IMMEDIATE while the
// tail's 6 uses dedicate to scratch ECX (push 1;pop ecx + push ecx x5), exactly the
// original. The pre-loop send arg / loop store / SavePC arg stay literal 1s.

#include <stdio.h>  // sprintf (the real C runtime header)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // strlen (the real C runtime header)
#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" {
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); defined in CEverQuest_data.cpp


    __declspec(dllimport) void __stdcall Sleep(int); // 0x005e315c Sleep
    void         __cdecl send_message(int*, int, char*, int, int);   // 0x0054e51a
}
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "EQWorldData.h"
#include "CEverQuest.h"

#include "StringTable.h"
#include "Packets.h"   // msgGetSafeCoords


#pragma optimize("y", off)
extern "C" void __cdecl do_switchzone(EQPlayer* unused, char* zoneName)   // 0x004f43e2
{
    char tokenString[512];
    char debugMessage[256];
    msgGetSafeCoords request;   // the 0x414F message: only zoneid is filled
    int startTime;
    int zoneId;
    bool timeoutFlag;

    if (strlen(zoneName) < 1U || strlen(zoneName) > 0x1fU) {  // 0x005c69d0
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_PLEASE_TYPE_A_VALID_ZONE_NAME, 0)); // 0x007f9490; 0x00550efe
        return;
    }

    fdebug("in do_switchzone, getting safe coords\n");   // 0x00564b10; 0x0060c908
    timeoutFlag = false;
    zoneId = g_pEQWorldData->GetIndexFromZoneName(zoneName); // 0x00523fa4
    if (zoneId == 0) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_PLEASE_TYPE_A_VALID_ZONE_NAME, 0)); // 0x007f9490; 0x00550efe
        return;
    }

    sprintf(debugMessage, "zone %s converted to id %d\n", zoneName, zoneId);  // 0x005c5f6c; 0x0060c8ec
    fdebug(debugMessage);   // 0x00564b10
    request.zoneid = zoneId;
    g_ZoneRequestId = zoneId;
    startTime = EqGetTime();
    g_ZoneRequestStatus = -5;
    send_message(&g_world, OP_GMZoneRequest, (char*)&request, sizeof(request), 1);   // 0x0054e51a

    while (!timeoutFlag) {
        g_pEverQuest->ProcessMBox(); // 0x0052864f
        if (g_ZoneRequestStatus == 1) {
            g_ZoneRequestId = 0;
            break;
        }
        if (g_ZoneRequestStatus != -5) timeoutFlag = true;
        if ((unsigned)(EqGetTime() - startTime) > 0xea60) break;
        Sleep(10); // 0x005e315c
    }

    int status = g_ZoneRequestStatus;
    if (status == 1) {
        send_message(&g_world, OP_GMZoneRequest2, (char*)&zoneId, 4, 1);   // 0x0054e51a
        return;
    }

    if (status == -2) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_AN_UNKNOWN_FORCE_PREVENTS_YOU_FROM_ENTERING_THIS_ZONE_THIS_ZONE_CAN_ONLY_BE_ENTERED_BY, 0), 0xd, 1); // 0x007f9490; 0x00550efe
    } else if (status == -3) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_AN_UNKNOWN_FORCE_PREVENTS_YOU_FROM_ENTERING_THIS_ZONE_THIS_ZONE_CAN_ONLY_BE_ENTERED_ONCE, 0), 0xd, 1); // 0x007f9490; 0x00550efe
    } else if (status == -6) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_NO_EXPAN, 0), 0xd, 1); // 0x007f9490; 0x00550efe
    } else if (status == -7) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_ARE_NOT_YET_EXPERIENCED_ENOUGH, 0), 0xd, 1); // 0x007f9490; 0x00550efe
    } else {
        build_token_string_PARAM((char*)(tokenString), (int)(STR_ERROR_COULDNT_GET_SAFE_COORDS_FOR), zoneName, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(tokenString, 0xd, 1); // 0x00537f99
    }
    g_pEverQuest->SavePC(0, 1, 0x1f); // 0x00535eca
}
#pragma optimize("y", on)
