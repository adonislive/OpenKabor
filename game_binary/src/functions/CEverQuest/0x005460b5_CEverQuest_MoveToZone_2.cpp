#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_PC.h"
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
// 0x005460b5 CEverQuest::MoveToZone_2 (by zone name)
// Mac __ZN10CEverQuest10MoveToZoneEPcS0_i15ZONE_REQ_REASON and PPC MoveToZone__10CEverQuestFPcPci15ZONE_REQ_REASON name it MoveToZone,
// the second overload beside 0x00546081. Left as MoveToZone_2 on purpose (measured): as that overload, CEverQuest.h has one
// name fewer and CDisplay::MovePlayer 0x00504765 compiles 0xD87 bytes, eqgame's 0xD7F (in all 14 forms tried), and it renumbers
// MainThread 0x005589d1's and EventThread 0x00558d39's scope tables ($T5880, $T2670; link_facts/scope_tables.txt pins $T5879, $T2669). Adding
// the member IsOkToTransact 0x0054825c in the same step kept MovePlayer's size but raised them to $T5881, $T2671 (check 1).

#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern "C" {
    // data globals
    // each "extern" line below is defined in the named data file
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
#pragma bss_seg(".datz$00798ac8")
extern "C" { float g_0x00798ac8; }   // 0x00798ac8 zero-fill: placed by its section name (the saved Pitch)
#pragma bss_seg()
#pragma bss_seg(".datz$00798908")
extern "C" { int g_0x00798908; }   // 0x00798908 zero-fill: placed by its section name
#pragma bss_seg()
    extern char g_0x0079140c[64];   // CEverQuest_data.cpp

    // cast-called free functions (address taken via cast)

void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a; send_message
    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

int __cdecl ContainsApostrophe(char*);   // 0x00546057
    void SpecialRenderWorldAndHandleKeyboardMouse();   // 0x005243e2


    // direct-called

    __declspec(dllimport) int __stdcall Sleep(unsigned int);      // 0x005e315c Sleep IAT

    void* __cdecl memset(void*, int, unsigned int);
}
extern float g_0x00798318; // best guess: savedPlayerHeading
extern float g_0x0079852c; // best guess: savedPlayerY
extern float g_0x00798530; // best guess: savedPlayerX
extern float g_0x00798534; // best guess: savedPlayerZ
extern int g_0x00798690; // best guess: g_movementSpeedModifier
extern int g_0x00799784; // best guess: g_campExitCode
void WaitForDisconnectAndProcessMessages();   // definer's C++ declaration; 0x00524474
class EQ_Character;
void __cdecl text_to_client(EQ_Character* entity, char* msg, int color);   // definer's C++ declaration; 0x004ef3e1
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
#pragma intrinsic(memset)



#include "StringTable.h"

#include "CEverQuest.h"

#include "CDisplay.h"
#include "EQWorldData.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
extern "C" char g_0x0079147c[];   // 0x0079147c, its own symbol
extern "C" char g_0x00795274[];   // 0x00795274, its own symbol
extern int g_0x00791464;   // 0x00791464 (the block; uses below at offsets into it)
extern "C" char strings_DisconnectedAtZStatusGoingToFrom[];   // 0x00613c74 (the block; uses below at offsets into it)
void CEverQuest::MoveToZone_2(char* zoneName, char* debugMsg, int forceSave, int zoneLoadOptions)   // 0x005460b5
{
    CEverQuest* self = this;
    char currentZoneName[0x20];
    char targetZoneName[0x40];
    strcpy(targetZoneName, zoneName);  // 0x005c63c0
    g_0x00798690 = 0;
    if (passed_solo != 0 || passed_tutorial != 0) goto loading;

    if (g_pSelf == 0) goto done;
    if ((char)g_pSelf->StandingState == 0x66) goto done;

    {
        int result = self->IsZoneAvailable(targetZoneName, 0, zoneLoadOptions); // 0x00545e59
        if (g_pCharInfo->Deity == DEITY_MNPC)
            result = 0;
        if (result == -4) goto done;
        if (result == 1) goto loading;

        g_pEQWorldData->GetZoneNameFromIndex(g_pCharInfo->ZoneId, currentZoneName); // 0x00523f73

        if ((char)g_pCharInfo->StunnedState == 4) goto send_zone;
        if (forceSave != 0) goto send_zone;

        if (ContainsApostrophe(g_pCharInfo->Name) == 0) {   // 0x00546057

        g_pEQWorldData->GetZoneNameFromIndex(g_pCharInfo->ZoneId, targetZoneName); // 0x00523f73
        fdebug(strings_DisconnectedAtZStatusGoingToFrom + 236, targetZoneName, result);   // 0x00564b10; 0x00613d60
        fdebug(debugMsg);   // 0x00564b10
        {
            int result2 = self->IsZoneAvailable(targetZoneName, 0, zoneLoadOptions); // 0x00545e59
            if (result2 == -4) goto done;
        }
        {
            int zoneIdx = g_pEQWorldData->GetIndexFromZoneName(targetZoneName); // 0x00523fa4

            if (result == -7) {
                self->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_NOT_YET_EXPERIENCED_ENOUGH, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                goto after_msg;
            }
            if (result == -2) {
                self->dsp_chat(g_pStringTable->getString(STR_AN_UNKNOWN_FORCE_PREVENTS_YOU_FROM_ENTERING_THIS_ZONE_THIS_ZONE_CAN_ONLY_BE_ENTERED_BY, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                goto after_msg;
            }
            if (result == -3) {
                self->dsp_chat(g_pStringTable->getString(STR_AN_UNKNOWN_FORCE_PREVENTS_YOU_FROM_ENTERING_THIS_ZONE_THIS_ZONE_CAN_ONLY_BE_ENTERED_ONCE, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                goto after_msg;
            }
            if (result == -6) {
                self->dsp_chat(g_pStringTable->getString(STR_NO_EXPAN, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                goto after_msg;
            }
            if (result == -1) {
                self->dsp_chat(g_pStringTable->getString(STR_THIS_ZONE_IS_NOT_READY_TO, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                goto after_msg;
            }
            if (zoneIdx != 0) {
                int minLevel = g_pEQWorldData->GetMinLevel(zoneIdx); // 0x00523f42
                int playerLevel = g_pCharInfo->Level;
                if (minLevel > playerLevel) {
                    self->dsp_chat(g_pStringTable->getString(STR_YOUR_WILL_IS_NOT_STRONG_ENOUGH, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
                }
                goto after_msg;
            }
            self->dsp_chat(g_pStringTable->getString(STR_THAT_ZONE_IS_CURRENTLY_DOWN_MOVING, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            goto after_msg;
        }
    after_msg:
        g_pCharInfo->VehicleName[0] = (char)0;
        g_pSelf->Y = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
        g_pCharInfo->ZoneEnterY = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
        g_pSelf->X = g_ZoneInfo.SafeCoordsX;   // 0x00798970
        g_pCharInfo->ZoneEnterX = g_ZoneInfo.SafeCoordsX;   // 0x00798970
        g_pSelf->Z = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
        g_pCharInfo->ZoneEnterZ = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
        g_pDisplay->MoveLocalPlayerToSafeCoords(); // 0x004b459c
        g_pEverQuest->SavePC(0, 1, 0x20); // 0x00535eca
        goto done;
        }
    }
    send_zone:
        text_to_client(g_pCharInfo, strings_DisconnectedAtZStatusGoingToFrom + 160, 0xd);   // 0x004ef3e1; 0x00613d14
        g_0x00799784 = 8;
        send_message((int)&g_world, OP_Logout, (void*)0, 0, 1);   // 0x0054e51a
        g_LeaveWorld = 1;   // 0x00799777
        Sleep(0x3e8); // 0x005e315c
        goto done;
loading:
    self->dsp_chat(g_pStringTable->getString(STR_LOADING_PLEASE_WAIT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    EQTRACE(strings_DisconnectedAtZStatusGoingToFrom + 136, targetZoneName);   // 0x00402314; 0x00613cfc
    SpecialRenderWorldAndHandleKeyboardMouse();   // 0x005243e2
    g_0x00798ac8 = g_pSelf->Pitch;
    g_pCharInfo->ZoneId = g_pEQWorldData->GetIndexFromZoneName(targetZoneName); // 0x00523fa4
    if (passed_solo == 0 && passed_tutorial == 0) {
        self->SavePCForce(forceSave); // 0x0052b089
        // message 0x4029, Packets.h's DeleteSpawn_Struct (2 bytes): its one field, spawn_id, is sent straight from our spawn's
        // SpawnId; a DeleteSpawn_Struct local makes this function 9 bytes longer (measured)
        send_message((int)&g_world, OP_DeleteSpawn, (void*)&g_pSelf->SpawnId, 2, 1);   // 0x0054e51a
    } else {
        strncpy_terminated((char*)g_0x0079147c, targetZoneName, 0x13);   // 0x0079147c; 0x004ef43b
        g_0x0079852c = g_pSelf->Y;
        g_0x00798530 = g_pSelf->X;
        g_0x00798534 = g_pSelf->Z;
        g_0x00798318 = g_pSelf->Heading;
        if (strcmp(targetZoneName, (char*)"qrg") == 0) {  // 0x005c6940; 0x0060c6bc
            g_ZoneInfo.fogBaseStart[0] = 60.0f;   // 0x00798908, 0x42700000
            g_ZoneInfo.fogBaseEnd[0] = 400.0f;   // 0x00798918, 0x43C80000
        } else {
            g_ZoneInfo.fogBaseStart[0] = 150.0f;   // 0x00798908, 0x43160000
            g_ZoneInfo.fogBaseEnd[0] = 390.0f;   // 0x00798918, 0x43C30000
        }
    }
    {
        g_ZoneServer = (char)(g_pCharInfo->Deity != DEITY_MNPC);   // 0x00799776
    }
    WaitForDisconnectAndProcessMessages();   // 0x00524474
    strcpy(g_0x00795274, g_pCharInfo->Name);  // 0x005c63c0; 0x00795274
    if (g_GroupLeader[0] != 0) goto done;
    memset(g_GroupMembers, 0, 20);
done:
    ;
}
