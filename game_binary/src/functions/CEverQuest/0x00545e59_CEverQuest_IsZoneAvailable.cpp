#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x00545e59 CEverQuest::IsZoneAvailable
// msgId!=0 falls through to shared `return result` (mov eax,edi merge)
// conn/hasData in else; single return result at end -> hasData falls through (short jne)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int __cdecl sprintf(char*, const char*, ...);   // real library name; 0x005c5f6c
extern "C" char* __cdecl strcpy(char*, const char*);   // real library name; 0x005c63c0
extern "C" void __cdecl send_message(void*, int, void*, int, int);   // send_message 0x0054e51a: the definer's C name
   // 0x00561580
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
   // 0x005613b0
   // 0x0055eca0
   // 0x0055ed80
extern "C" __declspec(dllimport) void __stdcall Sleep(int); // 0x005e315c Sleep


#include "StringTable.h"

#include "CEverQuest.h"
#include "Packets.h"   // zserver_statmsg, message 0x40A3 out

#pragma optimize("y", off)
#include "EQWorldData.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "EQMisc.h"   // DoesFileExist 0x004f2aa1
extern "C" char strings_DisconnectedAtZStatusGoingToFrom[];   // 0x00613c74
int CEverQuest::IsZoneAvailable(char* zoneName, int zoneIndex, int reason)   // 0x00545e59
{
    int zero = 0;
    char zoneFilePath[128];
    char errorMessage[128];
    zserver_statmsg packet;   // message 0x40A3: this player's name, the zone and the reason
    disconnect_info_t disconnectInfo;

    if (zoneIndex == zero) {
        zoneIndex = g_pEQWorldData->GetIndexFromZoneName(zoneName); // 0x00523fa4
    }

    if (g_pCharInfo == (EQ_PC*)zero) {
        return 1;
    }

    if (zoneIndex == 0x4b) {
        sprintf(zoneFilePath, strings_DisconnectedAtZStatusGoingToFrom + 128, zoneName); // iza_sprintf; 0x00613cf4
        if (!DoesFileExist((const char*)(zoneFilePath))) {
 // iza_fileExists
            this->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_MAY_NOT_ZONE_THERE_YOU, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
            return 0;
        }
    }

    strcpy(packet.playername, g_pCharInfo->Name); // iza_strcpy
    packet.zoneid = zoneIndex;
    packet.reason = reason;
    packet.status = zero;
    send_message(&g_world, OP_ZoneChange, &packet, sizeof(packet), 1);   // 0x0054e51a

    int messageId = this->GetSingleMessage(OP_ZoneChange, 0x2bf20); // 0x00548141
    int result = zero;

    if (messageId != zero) {
        short* data = ((short*)msg_arrival_get_data((msg_arrival_t*)messageId));   // 0x00561580
 // iza_msgData
        if (data[0] == OP_ZoneChange) {
            zserver_statmsg* reply = (zserver_statmsg*)(data + 1);   // message 0x40A3's reply, after its opcode
            result = reply->status;
            if (result != 1) {
                fdebug(   // 0x00564b10
 // iza_fdebug
                    strings_DisconnectedAtZStatusGoingToFrom + 60,   // 0x00613cb0
                    reply->playername,
                    g_pSelf->Name,
                    reply->zoneid,
                    zoneName,
                    result);
            }
        }
        fast_free((void*)(messageId));
 // iza_fastFree
    } else {
        int conn = g_world;
        int hasData;
        if (conn) {
            hasData = connection_connected((connection_t*)(conn));   // 0x0055eca0
 // iza_connConnected
            conn = g_world;
        } else {
            hasData = 0;
        }
        if (!hasData) {
            if (conn) {
                connection_get_disconnect_info((connection_t*)(conn), &disconnectInfo, 0xc);   // 0x0055ed80
 // iza_connDisc
                sprintf(errorMessage, "reason = %d", disconnectInfo.disconnect_reason); // iza_sprintf; 0x00612b18
            } else {
                strcpy(errorMessage, "g_world is NULL"); // iza_strcpy; 0x00612b08
            }
            fdebug(   // 0x00564b10
 // iza_fdebug
                strings_DisconnectedAtZStatusGoingToFrom,   // 0x00613c74
                "C:\\EverQuest\\EverQuest\\EverQuest.cpp",   // 0x00612ae0
                0x7229,
                errorMessage,
                zoneName,
                (int)g_pSelf->ZoneId);
            if (g_pCharInfo != (EQ_PC*)zero) {
                fdebug("Character is %s.\n", g_pCharInfo->Name);   // 0x00564b10; 0x00609714
 // iza_fdebug
            }

            int one = 1;
            Unknown38E48 = one;
            this->DisplayScreen("Discon.bmp"); // 0x00538ce6; 0x00612ab0
            ((void (__stdcall*)(int))(int)Sleep)(0xbb8); // 0x005e315c; cast kept on purpose (measured): without it the expression is not a function (C2064)
            AbortRequested = one;
            GameState = 0xff;
            g_GameLoopExit = 0xca;
            return -4;
        }
    }
    return result;
}
#pragma optimize("y", on)
