extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQ_Bag.h"
#include "EqSoundManager.h"
#include "CDisplay.h"
#include <stddef.h>   // offsetof
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00798570[];   // container of the data around 0x00798570
extern "C" unsigned char g_0x00799788[];   // container of the data around 0x00799788
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <float.h>  // _control87 (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include <string.h>  // memcmp, memcpy, strcpy, strlen (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern const float g_0x005e8da0;   // 0x005e8da0 .rdata 1.65f (best guess: JumpHeightMultiplier; const: the binary holds it in .rdata; defined in CEverQuest_data.cpp)
extern int g_0x007985f8; // best guess: g_playerStatusTimer
extern int g_0x007985fc; // best guess: JumpingValue
extern int g_0x00798684; // best guess: g_lastValidPositionX
extern int g_0x00798688; // best guess: lastControlUpdateTime
extern int g_0x00799758; // best guess: g_zoneGravityOverride
extern int g_0x00799784; // best guess: g_campExitCode
extern int g_0x007cf1e4; // best guess: g_clientVersion
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
extern int g_0x007f95bc; // best guess: CampToDesktopBoolean
// 0x0053df6e CEverQuest_DoMainLoop

// CharInfo
// Self
// Controlled
// World
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
// CDisplay
// StringTable
// WorldData
// EntityList
// TextIO
// EQ_Main
#include "EQ_Main.h"
// CInvSlotMgr
// CXWndManager
// SoundManager
// O_Bag1
// O_Bag2
// CampToDesktop

// Target
// Merchant
// Banker
// Corpse
// GMSpawn

// is_new_ui
extern "C" unsigned char g_0x008092d8;
// g_isInSpecialState
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
// g_specialStateFlag
// g_isJumping
// g_isChatWindowActive
// g_playerPositionChanged
// g_controlChanged
extern "C" unsigned char g_0x00799774;
// CampingFinalizing
// g_messagePrefix[0]
// g_welcomeMessageShown
// _IsInGameBoolean
// g_characterStatusEffect
extern "C" int g_0x007d0258;
// g_actionInProgress
// g_playerStatusTimer
// g_voiceRecognitionEnabled
// g_needsUIRefresh
extern "C" unsigned char g_0x00798734;
// g_zoneGravityOverride
// aStartingProces
// g_hasCharacterLoaded
// g_lastValidPositionX
// lastControlUpdateTime
// _g_campExitCode
// JumpingValue
// ScreenMode
// MouseLook
// mouse_client_x, mouse_client_y
extern "C" short g_0x00798580;   // mouse_client_x (EQMisc.h)
// g_clientVersion

// 1.0 (bits)
// -1e27 (bits)
// 25.0 (bits)
// 0.0
// 1.65

// EQTRACE
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
// fdebug
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
#include "EQ_TextIO.h"
// _strlen
// set_anim_speed
void __cdecl push_along_heading(EQPlayer* entity, float movementMagnitude);   // definer's C++ declaration; 0x0054e4e5
// GetPlayerFromPartialName 0x0050820e
extern "C" EQPlayer* __cdecl GetPlayerFromPartialName(char*);   // 0x0050820e
// vehicle_postmove
void __cdecl vehicle_postmove(EQPlayer* mount);   // definer's C++ declaration; 0x0054d7a9
// send_message
extern "C" int __cdecl send_message(int, int, int, int, int);   // 0x0054e51a
// connection_connected
// connection_connected 0x0055eca0 (rdplib.h)
// connection_get_disconnect_info
// connection_get_disconnect_info 0x0055ed80 (rdplib.h)
// sprintf
// strcpy
// IsVoiceRecognitionInitialized
class Util {   // the definer's class (?IsVoiceRecognitionInitialized@Util@@QAEHXZ, 0x00558337)
public:
    int IsVoiceRecognitionInitialized();   // 0x00558337
};
// build_token_string
// EqGetTime
#include "EQMisc.h"   // EqGetTime 0x004f35e0; netphysicsinfo, for Packets.h's positionUpdate
// UpdateLight
// FlushMouse
int __cdecl FlushMouse();   // 0x0055b5b9
// FlushKey
int __cdecl FlushKey();   // 0x0055afb3
// atoi
// t3dFPSEnable
// ProcessLimboBuffer
void __cdecl ProcessLimboBuffer();   // definer's C++ declaration; 0x005473c3
// pack_physics
struct physicsinfo; struct netphysicsinfo;   // EQMisc.h
void __cdecl pack_physics(physicsinfo* pi, netphysicsinfo* np, EQPlayer* spawn);   // pack_physics 0x004f224e (Mac's types)
// _memcmp
// memcpy
// ProcessInput
int __cdecl ProcessInput();   // definer's C++ declaration; 0x0052437f
// wait_for_disconnect
void __cdecl wait_for_disconnect(void);   // definer's C++ declaration; 0x0054d109
// connection_close
// connection_close 0x0055eac0 (rdplib.h)


#include "StringTable.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)



#include "CEverQuest.h"
#include "EQWorldData.h"
#include "CInvSlotMgr.h"
#include "EQ_Character.h"
#include "CXWndManager.h"
#include "EQPMInfo.h"
#include "Packets.h"   // guildmotdSet, message 0x4203 out
// Left on purpose (measured): 3 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern char g_0x00798784[];   // 0x00798784 (the block; uses below at offsets into it)
extern "C" __declspec(dllimport) void __stdcall Sleep(int);   // 0x005e315c Sleep
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(int, int);   // 0x005e3294 SetWindowTextA
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(int);   // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(int);   // 0x005e313c LeaveCriticalSection
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(int, int, int, int, int, int);   // 0x005e3218 GetPrivateProfileStringA
extern "C" char string_TargetGroupBuff[];   // 0x0060dab0
extern "C" char g_0x007914b8[];   // 0x007914b8
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4
extern "C" char strings_SavingPCBeforeQuiting[];   // 0x00613298 (the block; uses below at offsets into it)
void CEverQuest::DoMainLoop(HWND__* hwnd)   // 0x0053df6e
{
    int& value = *(int*)&hwnd;   // the window's slot, reused below as an int: the buff loop, the atoi result sent by address, a flag
    int renderDelayFrames = 0x1e;
    char mountNameBuffer[128];
    char msgBuffers[2][64];
    char messageBuffer[1024];
    disconnect_info_t disconnectInfoBuffer;
    disconnect_info_t disconnectReason;   // label: as in the original, its last word (+8) later holds the mouse y (L_ed7b), reached by that offset
    guildmotdSet guildMotd;   // message 0x4203: this player's name and guild id, with an empty message
    // Left on purpose: physicsBuf is the position message (0x40F3: the spawn id, then a netphysicsinfo from +2), the packets row's
    // positionUpdate, not in Packets.h yet; a spawn's Y .. Pitch (EQPlayer +0x48 .. +0x77) are Mac's physicsinfo, which EQPlayer's
    // flat fields do not name as one member -- hence the two casts in each pack_physics call below.
    positionUpdate physicsBuf;   // message 0x40F3: our position
    int savedGameState;
    EQPlayer* playerEntity;
    float collisionHeight;
    float zArg;
    int connectionStatus;
    int cc;
    int shouldGround;
    EQPMInfo* actor;
    int ctrlPos;
    unsigned short race;
    int ts;
    int tnow;
    long double jv;
    float saveZ;
    unsigned char vcnt;
    EQPlayer* rider;
    int World;
    int mx;
    int wx;
    int wy;
    int my;

    ProcessMBox();
    savedGameState = GameState;
    EQTRACE((int)(strings_SavingPCBeforeQuiting + 1068));   // 0x00402314; 0x006136c4
    GameState = 0x7;
    CreateInitialActors();
    GameState = savedGameState;
    fdebug(strings_SavingPCBeforeQuiting + 1004);   // 0x00564b10; 0x00613684
    if (g_pCharInfo == 0) {
        fdebug(strings_SavingPCBeforeQuiting + 960);   // 0x00564b10; 0x00613658
        goto L_e287;
    }
    if ((unsigned int)((int)strlen(g_pCharInfo->VehicleName)) <= 0)  // 0x005c69d0
        goto L_e287;
    fdebug(strings_SavingPCBeforeQuiting + 912, (int)g_pCharInfo->VehicleName);   // 0x00564b10; 0x00613628
    playerEntity = GetPlayerFromPartialName(StripShipName(g_pCharInfo->VehicleName, (char*)((int)mountNameBuffer)));   // 0x0050820e; StripShipName 0x00537acf
    if (playerEntity != 0) {
    EQTRACE((int)(strings_SavingPCBeforeQuiting + 884), (int)playerEntity->Name);   // 0x00402314; 0x0061360c
    g_pSelf->Y = g_pCharInfo->ZoneEnterY;
    g_pSelf->X = g_pCharInfo->ZoneEnterX;
    g_pSelf->Z = g_pCharInfo->ZoneEnterZ;
    g_pSelf->Heading = g_pCharInfo->ZoneEnterHeading;
    g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)((int)playerEntity);
    vehicle_postmove(playerEntity);   // 0x0054d7a9
    g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
    g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)(0);
    zArg = g_pSelf->Z;
    zArg += 1.0f;   // 0x005e780c
    collisionHeight = (g_pDisplay->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (re-typed: the caller's types kept)
        (int)g_pSelf, g_pSelf->Y, g_pSelf->X, zArg, 1);
    if (collisionHeight == (-1.0e+27f) ||   // 0x005e76f4
        (int)g_pSelf->ActorInfo->AttachedEntity == 0) {
        EQTRACE((int)(strings_SavingPCBeforeQuiting + 824));   // 0x00402314; 0x006135d0
        g_pSelf->Y = 0.0f;
        g_pSelf->X = 0.0f;
        g_pSelf->Z = 25.0f;   // 0x005e8554
        g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)((int)playerEntity);
        vehicle_postmove(playerEntity);   // 0x0054d7a9
        g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
        g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)(0);
        zArg = g_pSelf->Z;
        zArg += 1.0f;   // 0x005e780c
        collisionHeight = (g_pDisplay->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (re-typed: the caller's types kept)
            (int)g_pSelf, g_pSelf->Y, g_pSelf->X, zArg, 1);
    }
    if (collisionHeight != (-1.0e+27f)) {   // 0x005e76f4
        g_pSelf->ActorInfo->FloorZ = collisionHeight;
        g_pSelf->Z = collisionHeight + g_pSelf->ModelHeightOffset;
    }
    if ((int)g_pSelf->ActorInfo->AttachedEntity != 0)
        goto L_e287;
    fdebug(strings_SavingPCBeforeQuiting + 756, (int)g_pCharInfo->VehicleName);   // 0x00564b10; 0x0061358c
    EQTRACE((int)(strings_SavingPCBeforeQuiting + 688), (int)g_pCharInfo->VehicleName);   // 0x00402314; 0x00613548
    g_pDisplay->MoveLocalPlayerToSafeCoords(); // 0x004b459c
    goto L_e287;
    } else {
    EQTRACE((int)(strings_SavingPCBeforeQuiting + 636), (int)g_pCharInfo->VehicleName);   // 0x00402314; 0x00613514
    if (IFoundMyVehicle() != 0) {
        GameState = 0x5;
        g_ZoneServer = 1;   // 0x00799776
        return;
    }
    fdebug(strings_SavingPCBeforeQuiting + 584, (int)g_pCharInfo->VehicleName);   // 0x00564b10; 0x006134e0
    EQTRACE((int)(strings_SavingPCBeforeQuiting + 532), (int)g_pCharInfo->VehicleName);   // 0x00402314; 0x006134ac
    g_pDisplay->MoveLocalPlayerToSafeCoords(); // 0x004b459c
    }

L_e287:
    SetWindowTextA((int)hwnd, 0x60c7ac);   // 0x005e3294
    if (g_bNewUI == 0)
        g_pEQMain->DrawnTarget = 0;
    g_pTarget = 0;
    fdebug(strings_SavingPCBeforeQuiting + 492);   // 0x00564b10; 0x00613484
    GameState = 0x5;
    in_game = 0;
    EnterCriticalSection((int)g_0x007914b8);   // 0x005e3138; 0x007914b8
    fdebug(strings_SavingPCBeforeQuiting + 456);   // 0x00564b10; 0x00613460
    loadSoundsGame();   // 0x00548110
    fdebug(strings_SavingPCBeforeQuiting + 408);   // 0x00564b10; 0x00613430
    if (passed_solo == 0) {
    if (passed_tutorial == 0) {
    RequestUnknownGuilds();   // 0x0053dc11
    send_message((int)&g_world, OP_ReqClientSpawn, 0, 0, 1);   // 0x0054e51a
    fdebug(strings_SavingPCBeforeQuiting + 352);   // 0x00564b10; 0x006133f8
    while (in_game == 0) {
        ProcessMBox();
        World = g_world;
        if (World != 0) {
            cc = connection_connected((connection_t*)(World));   // 0x0055eca0
            World = g_world;
        } else {
            cc = 0;
        }
        if (cc == 0) {
            World = g_world;
            if (World != 0) {
                connection_get_disconnect_info((connection_t*)(World), &disconnectReason, 0xc);   // 0x0055ed80
                sprintf((char*)((int)msgBuffers[0]), "reason = %d", disconnectReason.disconnect_reason);  // 0x005c5f6c; 0x00612b18
            } else {
                ((int)strcpy((char*)((int)msgBuffers[0]), "g_world is NULL"));  // 0x005c63c0; 0x00612b08
            }
            fdebug("disconnected at %s:%u %s\n", 0x612ae0, 0x590c, (int)msgBuffers[0]);   // 0x00564b10; 0x00612ac4
            goto L_disc_tail;
        }
        Sleep(1);   // 0x005e315c
    }
    in_game = 0;
    fdebug(strings_SavingPCBeforeQuiting + 292);   // 0x00564b10; 0x006133bc
    loadCustom();
    g_WaitingForNPC = 0;
    g_WaitingForServerAck = 0;
    ProcessLocalPCIni(1);
    if (g_bNewUI == 0) {
        if (g_pTextIO != 0) {
            g_pTextIO->NeedsRedraw = 1;
            g_pTextIO->DefineImages(); // 0x00499341
            g_pTextIO->Activate();
        }
        if (g_pEQMain != 0) {
            g_pEQMain->NeedsRedraw = 1;
            g_pEQMain->CurrentScreen = 0;
            g_pEQMain->Activate();   // vtable slot 1
        }
    }
    Unknown38E44 = 1;
    if (g_EverQuestinfo.FirstZoneIn != 0) {   // 0x007f6ffd
        g_EverQuestinfo.FirstZoneIn = 0;   // 0x007f6ffd
        dsp_chat((char*)((int)g_pStringTable->getString(STR_WELCOME_TO_EVERQUEST, 0))); // 0x007f9490; 0x00550efe
        union { int (Util::*m)(); int (__cdecl* f)(); } vr;   // 0x00558337: the member, called as before (no ECX set)
        vr.m = &Util::IsVoiceRecognitionInitialized;
        if (g_Voice != 0 && vr.f() != 0)
            dsp_chat((char*)((int)g_pStringTable->getString(STR_VOICE_RECOGNITION_IS_ENABLED_USE_THE, 0)), 0xd, 1); // 0x007f9490; 0x00550efe
        value = 0;
        do {
            _GAMEBUFFINFO* buffSlot = g_pCharInfo->GetBuff(value); // 0x004c465a
            if (buffSlot->BuffType != 0) {
                g_0x00798734 = 1;
                if (g_pEQMain != 0)
                    g_pEQMain->NeedsRedraw = 1;
            }
            value = value + 1;
        } while ((short)value < 0xf);
    }
    build_token_string_PARAM((char*)((int)messageBuffer), (int)(STR_YOU_HAVE_ENTERED), (g_0x00798784 + 96), 0, 0, 0, 0, 0, 0, 0, 0);   // 0x007987e4
    dsp_chat((char*)((int)messageBuffer));
    if (g_0x00799758 == 4 && g_pCharInfo->Level < 6 &&
        g_pEQWorldData->IsNewbieZone(g_pCharInfo->ZoneId) == 0) // 0x00523f15
        dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_IN_A, 0)), 0xd, 1); // 0x007f9490; 0x00550efe
    if (g_MOTD[0] != 0) {   // 0x0079978a
        if (g_MOTD[0] != 0x7e) {   // 0x0079978a
            build_token_string_PARAM((char*)((int)messageBuffer), (int)(STR_MESSAGE_OF_THE_DAY_MAINLOOP), (char*)((int)g_MOTD), 0, 0, 0, 0, 0, 0, 0, 0);   // 0x0079978a
            dsp_chat((char*)((int)messageBuffer), 0xf, 1);
        }
        g_MOTD[0] = 0;   // 0x0079978a
    }
    fdebug(strings_SavingPCBeforeQuiting + 236);   // 0x00564b10; 0x00613384
    send_message((int)&g_world, OP_SendExpZonein, 0, 0, 1);   // 0x0054e51a
    EQTRACE(1, (int)(strings_SavingPCBeforeQuiting + 192), EqGetTime());   // 0x00402314; 0x00613358
    while (in_game == 0) {
        ProcessMBox();
        World = g_world;
        if (World != 0) {
            cc = connection_connected((connection_t*)(World));   // 0x0055eca0
            World = g_world;
        } else {
            cc = 0;
        }
        if (cc == 0) {
            World = g_world;
            if (World != 0) {
                connection_get_disconnect_info((connection_t*)(World), &disconnectReason, 0xc);   // 0x0055ed80
                sprintf((char*)((int)msgBuffers[0]), "reason = %d", disconnectReason.disconnect_reason);  // 0x005c5f6c; 0x00612b18
            } else {
                ((int)strcpy((char*)((int)msgBuffers[0]), "g_world is NULL"));  // 0x005c63c0; 0x00612b08
            }
            fdebug("disconnected at %s:%u %s\n", 0x612ae0, 0x597a, (int)msgBuffers[0]);   // 0x00564b10; 0x00612ac4
            goto L_disc_tail;
        }
    }
    fdebug(strings_SavingPCBeforeQuiting + 136);   // 0x00564b10; 0x00613320
    if (g_GuildMOTDPending == 1) {   // 0x00799b8a
        g_GuildMOTDPending = 0;   // 0x00799b8a
        if (g_pSelf->GuildId != -1) {
            short* pGuildId = &g_pSelf->GuildId;
            guildMotd.guild = *(volatile short*)pGuildId;   // a qualified read on purpose (measured): read without the qualifier, the code differs
            guildMotd.message[0] = 0;
            ((int)strcpy(guildMotd.name, g_pSelf->Name));  // 0x005c63c0
            send_message((int)&g_world, OP_SetGuildMOTD, (int)&guildMotd, sizeof(guildMotd), 1);   // 0x0054e51a
        }
    }
    goto L_e798;

L_disc_tail:
    if (g_pCharInfo != 0)
        fdebug("Character is %s.\n", (int)g_pCharInfo->Name);   // 0x00564b10; 0x00609714
    Unknown38E48 = 1;
    DisplayScreen("Discon.bmp");   // 0x00612ab0
    Sleep(0xbb8);   // 0x005e315c
    AbortRequested = 1;
    GameState = 0xff;
    g_GameLoopExit = 0xca;
    return;
    }
    }
    if (passed_tutorial != 0) {
        dsp_chat((char*)((int)g_pStringTable->getString(STR_WELCOME_TO_EVERQUEST, 0))); // 0x007f9490; 0x00550efe
        dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_ARE_IN_OUR_WORLD_NOW, 0))); // 0x007f9490; 0x00550efe
        dsp_chat((char*)((int)g_pStringTable->getString(STR_THIS_TUTORIAL_WILL_WALK_YOU_THROUGH, 0))); // 0x007f9490; 0x00550efe
    } else {
        ((UdpLibrary::UdpManager*)g_pDisplay)->ProcessIcmpErrors();   /* 0x0043777e -- left on purpose: one folded empty function, defined once as UdpManager::ProcessIcmpErrors; eqgame calls it on the CDisplay global */
        loadCustom();
        if (g_pEQMain != 0)
            g_pEQMain->NeedsRedraw = 1;
        dsp_chat((char*)((int)g_pStringTable->getString(STR_WELCOME_TO_EVERQUEST, 0))); // 0x007f9490; 0x00550efe
    }

L_e798:
    LeaveCriticalSection((int)g_0x007914b8);   // 0x005e313c; 0x007914b8
    fdebug(strings_SavingPCBeforeQuiting + 100);   // 0x00564b10; 0x006132fc
    g_WaitingForNPC = 0;
    g_WaitingForServerAck = 0;
    send_message((int)&g_world, OP_PetitionRefresh, 0, 0, 1);   // 0x0054e51a
    {
        EQPlayer* pe = g_pEntityList;
        while (pe != 0) {
            pe->DisplayWeaponsAndArmor(); // 0x005079b0
            if ((int)(pe)->ActorInfo != 0)
                pe->SetSounds(); // 0x0050c2c9
            pe = pe->Next;
        }
    }
    if (passed_solo == 0) {
        UpdateMyAppearance();   // 0x0053dabf
        UpdateLight(g_pCharInfo);
    }
    g_pDisplay->SetupEQPlayers(); // 0x004b4a20
    FlushMouse();   // 0x0055b5b9
    FlushKey();   // 0x0055afb3
    g_pSelf->ChangeStance(0x64); // 0x0050be3c
    value = 0;
    msgBuffers[1][0] = 0;
    GetPrivateProfileStringA(   // 0x005e3218
        (int)g_0x005fb6b4, (int)string_TargetGroupBuff, (int)"*NULL*", (int)msgBuffers[1], 0x20, (int)".\\eqclient.ini");   // 0x005fb6b4; 0x0060dab0; 0x005fbec0; 0x005fb6d8
    if (msgBuffers[1][0] != 0x2a) {
        value = atoi((const char *)((int)msgBuffers[1]));  // 0x005c67f6
        send_message((int)&g_world, OP_TGB, (int)&value, 4, 1);   // 0x0054e51a
    }
    g_pEqSoundManager->SetMusicSelection(1, 0); // 0x004d54c1

L_e8a9:
    if (GameState != 5)
        return;
    ((int)_control87((unsigned int)(0xa031f), (unsigned int)(0xf031f)));  // 0x005c864a
    ProcessLimboBuffer();   // 0x005473c3
    ProcessMBox();
    ChatServerGiveTime();
    if (g_ZoneServer != 0) {   // 0x00799776
        if ((int)g_pSelf->ActorInfo->DeathTimer != 0)
            g_pDisplay->SwitchToDefaultCameraMode(); // 0x004aca74
        EQTRACE((int)(strings_SavingPCBeforeQuiting + 80));   // 0x00402314; 0x006132e8
        return;
    }
    if (g_LeaveWorld != 0)   // 0x00799777
        goto L_f04e;
    if (passed_solo != 0)
        goto L_e9b8;
    World = g_world;
    if (World != 0) {
        cc = connection_connected((connection_t*)(World));   // 0x0055eca0
        World = g_world;
    } else {
        cc = 0;
    }
    if (cc != 0)
        goto L_e9ac;
    World = g_world;
    if (World != 0) {
        connection_get_disconnect_info((connection_t*)(World), &disconnectInfoBuffer, 0xc);   // 0x0055ed80
        sprintf((char*)((int)msgBuffers[0]), "reason = %d", disconnectInfoBuffer.disconnect_reason);  // 0x005c5f6c; 0x00612b18
    } else {
        ((int)strcpy((char*)((int)msgBuffers[0]), "g_world is NULL"));  // 0x005c63c0; 0x00612b08
    }
    fdebug("disconnected at %s:%u %s\n", (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x5a1b, (int)msgBuffers[0]);   // 0x00564b10; 0x00612ac4; 0x00612ae0
    if (g_pCharInfo != 0)
        fdebug("Character is %s.\n", (int)g_pCharInfo->Name);   // 0x00564b10; 0x00609714
    Unknown38E48 = 1;
    DisplayScreen("Discon.bmp");   // 0x00612ab0
    Sleep(0xbb8);   // 0x005e315c
    g_LeaveWorld = 1;   // 0x00799777
L_e9ac:
    if (g_LeaveWorld != 0)   // 0x00799777
        goto L_f04e;
L_e9b8:
    value = 1;
    if ((char)g_pCharInfo->StunnedState > 2 ||
        g_pSelf->StandingState == 0x66)
        value = 0;
    if (passed_solo != 0 || passed_tutorial != 0) {
        value = 1;
        if (passed_solo != 0 || passed_tutorial != 0) {
            g_pCharInfo->Fatigue = 0;
            goto L_ece6;
        }
    }
    shouldGround = 0;
    if (g_pControlledPlayer != 0 && (int)g_pControlledPlayer->ActorInfo->Rider != 0)
        shouldGround = 1;
    if (value != 0) {
    if (g_SelfPositionChanged == 0)   // 0x00799775
        goto L_eb50;
    if (shouldGround != 0)
        goto L_eb50;
    tnow = g_pDisplay->GameTimeMs;
    if ((unsigned int)g_0x00798684 > (unsigned int)tnow)
        g_0x00798684 = tnow;
    if ((unsigned int)(g_pDisplay->GameTimeMs - g_0x00798684) <= 0x96)
        goto L_eb50;
    physicsBuf.spawn_id = g_pSelf->SpawnId;
    pack_physics((physicsinfo*)&g_pSelf->Y, &physicsBuf.physics, g_pSelf);   // 0x004f224e
    actor = g_pSelf->ActorInfo;
    if (actor == 0)
        goto L_eb15;
    if (memcmp((const void *)(actor)->LastMovementPacket, (const void *)((int)(&physicsBuf.physics)), (size_t)(0xd)) == 0) {  // 0x005ca2f0
    (g_pSelf->ActorInfo->MovementRepeatCount)++;
    vcnt = g_pSelf->ActorInfo->MovementRepeatCount;
    if (vcnt > 0xc8) {
        g_pSelf->ActorInfo->MovementRepeatCount = 0xc8;
        goto L_eb45;
    }
    if (vcnt <= 6)
        goto L_eb15;
    goto L_eb4a;
    }
    g_pSelf->ActorInfo->MovementRepeatCount = 0;
    ((int)memcpy((void*)g_pSelf->ActorInfo->LastMovementPacket, (const void*)((int)(&physicsBuf.physics)), (unsigned int)(0xd)));  // 0x005c6c50
    goto L_eb15;
L_eb15:
    send_message((int)&g_world, OP_ClientUpdate, (int)&physicsBuf, sizeof(physicsBuf), 1);   // 0x0054e51a
    g_SelfPositionChanged = 0;   // 0x00799775
    g_0x00798684 = g_pDisplay->GameTimeMs;
L_eb45:
L_eb4a:
L_eb50:
    if (g_pSelf != g_pControlledPlayer && g_pControlledPlayer != 0 && g_ControlledPositionChanged != 0) {   // 0x00799774
        tnow = g_pDisplay->GameTimeMs;
        if ((unsigned int)g_0x00798688 > (unsigned int)tnow)
            g_0x00798688 = tnow;
        if ((unsigned int)(g_pDisplay->GameTimeMs - g_0x00798688) > 0x12c) {
            if (shouldGround) {
                rider = g_pControlledPlayer->ActorInfo->Rider;
                physicsBuf.spawn_id = rider->SpawnId;
                saveZ = g_pControlledPlayer->Z;
                g_pControlledPlayer->Z =
                    g_pControlledPlayer->ActorInfo->Rider->ModelHeightOffset +
                    g_pControlledPlayer->ActorInfo->FloorZ;
                pack_physics((physicsinfo*)&g_pControlledPlayer->Y, &physicsBuf.physics, g_pControlledPlayer);   // 0x004f224e
                g_pControlledPlayer->Z = saveZ;
            } else {
                physicsBuf.spawn_id = g_pControlledPlayer->SpawnId;
                pack_physics((physicsinfo*)&g_pControlledPlayer->Y, &physicsBuf.physics, g_pControlledPlayer);   // 0x004f224e
            }
            send_message((int)&g_world, OP_ClientUpdate, (int)&physicsBuf, sizeof(physicsBuf), 1);   // 0x0054e51a
            g_ControlledPositionChanged = 0;   // 0x00799774
            g_0x00798688 = g_pDisplay->GameTimeMs;
        }
    }
    goto L_ece6;
    }

    if (g_SelfPositionChanged == 0)   // 0x00799775
        goto L_ece6;
    if (g_pSelf->StandingState != 0x66)
        goto L_ece6;
    if (g_0x007cf1e4 != 0)
        goto L_ece6;
    tnow = g_pDisplay->GameTimeMs;
    if ((unsigned int)g_0x00798684 > (unsigned int)tnow)
        g_0x00798684 = tnow;
    if ((unsigned int)(g_pDisplay->GameTimeMs - g_0x00798684) <= 0x12c)
        goto L_ece6;
    physicsBuf.spawn_id = g_pSelf->SpawnId;
    pack_physics((physicsinfo*)&g_pSelf->Y, &physicsBuf.physics, g_pSelf);   // 0x004f224e
    send_message((int)&g_world, OP_ClientUpdate, (int)&physicsBuf, sizeof(physicsBuf), 1);   // 0x0054e51a
    g_SelfPositionChanged = 0;   // 0x00799775
    g_0x00798684 = g_pDisplay->GameTimeMs;

L_ece6:
    ProcessInput();   // 0x0052437f
    g_GameLoopExit = 0;
    g_pEQWorldData->AdvanceTime(EqGetTime()); // 0x00523b6c
    if (g_pControlledPlayer != 0) {
        race = g_pControlledPlayer->Race;
        actor = g_pControlledPlayer->ActorInfo;
        ctrlPos = (int)&g_pControlledPlayer->Y;   // left on purpose (measured): the bytes keep the controlled spawn's &Y; as EQPlayer* ctrlPos = g_pControlledPlayer with ctrlPos->MovementSpeedZ the code differs (read back below through offsetof)
        if (race == 0x8f || race == 0x8e || race == RACE_HORSE) {   // a race id without a client text (GetRaceDesc names none): stays a number
            g_0x007985f8 = 0;
            goto L_ee29;
        }
        if (g_DuckedUnderCeiling != 0) {   // 0x00798572
            g_0x007985f8 = 0;
            if (g_pControlledPlayer->StandingState != 0x6f)
                g_pControlledPlayer->ChangeStance(0x6f); // 0x0050be3c
        }
        if ((unsigned int)g_0x007985f8 <= g_pDisplay->GameTimeMs)
            goto L_ee29;
        goto L_ed75;
L_ee29:
        ts = g_0x007985f8;
        if (ts == 0)
            goto L_ed7b;
        if ((unsigned int)(g_pDisplay->GameTimeMs - ts) < 500) {
            if (g_pControlledPlayer->MovementSpeed > 0.0f) {   // 0x005e6f4c
                g_0x007985f8 = 0;
                if (g_pControlledPlayer->MyFeetAreOnGround()) { // 0x0050ba07
                    if (g_pControlledPlayer->StandingState == 0x6f)
                        g_pControlledPlayer->ChangeStance(0x64); // 0x0050be3c
                    g_0x007985fc = g_pDisplay->GameTimeMs;
                    if (g_pSelf == g_pControlledPlayer)
                        g_SelfPositionChanged = 1;   // 0x00799775
                    else
                        g_ControlledPositionChanged = 1;   // 0x00799774
                    if (g_pControlledPlayer == g_pSelf)
                        ((EQPlayer*)(ctrlPos - offsetof(EQPlayer, Y)))->MovementSpeedZ = (float)(
                            g_pCharInfo->encum_factor() * (long double)(actor)->JumpHeightModifier   // 0x004bb9c7
                            * g_0x005e8da0 + (long double)((EQPlayer*)(ctrlPos - offsetof(EQPlayer, Y)))->MovementSpeedZ);
                    else
                        ((EQPlayer*)(ctrlPos - offsetof(EQPlayer, Y)))->MovementSpeedZ = (float)(
                            (long double)(actor)->JumpHeightModifier
                            * g_0x005e8da0 + (long double)((EQPlayer*)(ctrlPos - offsetof(EQPlayer, Y)))->MovementSpeedZ);
                    if (g_pControlledPlayer->IsSneaking == 0)
                        push_along_heading(g_pControlledPlayer, 1.0f);   // 0x0054e4e5
L_eef9:
                    send_message((int)&g_world, OP_Jump, 0, 0, 1);   // 0x0054e51a
                    g_pCharInfo->SetFatigue((char)(unsigned char)g_pCharInfo->Fatigue + 10); // 0x004d06c8
                    goto L_ed7b;
                }
            } else {
                if (g_pControlledPlayer->MovementSpeed < 0.0f)   // 0x005e6f4c
                    goto L_ed75;
                if (g_pControlledPlayer->StandingState == 0x64)
                    g_pControlledPlayer->ChangeStance(0x6f); // 0x0050be3c
                if (g_pControlledPlayer->StandingState != 0x6f)
                    g_0x007985f8 = 0;
                if (g_pSelf == g_pControlledPlayer)
                    g_SelfPositionChanged = 1;   // 0x00799775
                else
                    g_ControlledPositionChanged = 1;   // 0x00799774
            }
        } else {
            g_0x007985f8 = 0;
            if (g_pControlledPlayer->StandingState == 0x6f) {
                g_pControlledPlayer->ChangeStance(0x64); // 0x0050be3c
                if (g_pControlledPlayer->MyFeetAreOnGround()) { // 0x0050ba07
                    g_0x007985fc = g_pDisplay->GameTimeMs;
                    if (g_pSelf == g_pControlledPlayer)
                        g_SelfPositionChanged = 1;   // 0x00799775
                    else
                        g_ControlledPositionChanged = 1;   // 0x00799774
                    if (g_pControlledPlayer == g_pSelf)
                        ((EQPlayer*)(ctrlPos - offsetof(EQPlayer, Y)))->MovementSpeedZ = (float)(
                            g_pCharInfo->encum_factor() * (long double)(actor)->JumpHeightModifier   // 0x004bb9c7
                            * g_0x005e8da0 + (long double)((EQPlayer*)(ctrlPos - offsetof(EQPlayer, Y)))->MovementSpeedZ);
                    else
                        ((EQPlayer*)(ctrlPos - offsetof(EQPlayer, Y)))->MovementSpeedZ = (float)(
                            (long double)(actor)->JumpHeightModifier
                            * g_0x005e8da0 + (long double)((EQPlayer*)(ctrlPos - offsetof(EQPlayer, Y)))->MovementSpeedZ);
                    send_message((int)&g_world, OP_Jump, 0, 0, 1);   // 0x0054e51a
                    g_pCharInfo->SetFatigue((char)(unsigned char)g_pCharInfo->Fatigue + 10); // 0x004d06c8
                    goto L_ed7b;
                }
                goto L_ed75;
            }
        }
        goto L_ed7b;
L_ed75:
        g_0x007985f8 = 0;
    }
L_ed7b:
    if (g_bNewUI != 0) {
        if (g_pInvSlotMgr != 0)   // 0x0063d6b4
            g_pInvSlotMgr->UpdateSlots(); // 0x0063d6b4; 0x00423089
        if (g_pCXWndManager != 0) {   // 0x00809db4
            if (is_right_mouse_look_down == 0) {   // 0x007985ea
                mx = (int)mouse_client_x;   // 0x00798580
                wx = g_pCXWndManager->AbsMouse.x;   // 0x00809db4
                wy = g_pCXWndManager->AbsMouse.y;   // 0x00809db4
                int* mySlot = (int*)((char*)&disconnectReason + 8);
                *(int*)((char*)&disconnectReason + 8) = (int)mouse_client_y;   // 0x00798582
                if (wx != mx || wy != *mySlot)
                    (g_pCXWndManager->*(void (CXWndManager::*)(int, int))&CXWndManager::HandleMouseMove)(mx, *(int*)((char*)&disconnectReason + 8));   // 0x00809db4; 0x0059e9e0 (re-typed: the caller's types kept)
            }
            g_pCXWndManager->ProcessFrame(); // 0x00809db4; 0x005a07d0
            if (g_ScreenMode != 3) {
                g_pCXWndManager->DrawWindows(); // 0x00809db4; 0x0059e000
                if (is_right_mouse_look_down == 0)   // 0x007985ea
                    g_pCXWndManager->DrawCursor(); // 0x00809db4; 0x0059e320
            }
        }
    }
    if (value != 0)
        ProcessControls();
    if (renderDelayFrames == 0)
        g_pDisplay->Render_World(); // 0x004aa8bc
    else
        renderDelayFrames = renderDelayFrames - 1;
    connectionStatus = GameState;
    goto L_e8a9;

L_f04e:
    if (g_bNewUI != 0)
        goto L_f155;
    if (g_pBag2->Active != 0) {
        (g_pBag2->Container)->isOpen = 0;
        g_pBag2->Deactivate();
        g_pBag2->Container = 0;
        return;
    }
    if (g_pBag1->Active != 0) {
        (g_pBag1->Container)->isOpen = 0;
        g_pBag1->Deactivate();
        g_pBag1->Container = 0;
        return;
    }
    if (g_pEQMain != 0) {
        g_pEQMain->LootOpen = 0;
        g_pEQMain->TradeOpen = 0;
        g_pEQMain->MerchantOpen = 0;
        g_pEQMain->InspectActive = 0;
        g_pEQMain->MenuPage = 0;
        g_pEQMain->BankOpen = 0;
        g_pEQMain->TrackSelectionOpen = 0;
        g_pEQMain->SkillsSubScreen = 0;
        g_pEQMain->Deactivate();   // vtable slot 2
        g_pEQMain->CurrentScreen = 0;
        g_pEQMain->ReturnScreen = 0;
        g_pEQMain->PreviousScreen = 0;
        g_pEQMain->Activate();   // vtable slot 1
        g_pEQMain->NeedsRedraw = 1;
    }
L_f155:
    g_pMerchant = 0;
    g_pBanker = 0;
    g_pCorpse = 0;
    g_pGMSpawn = 0;
    g_WaitingForNPC = 0;
    g_WaitingForServerAck = 0;
    if (passed_solo == 0 && passed_tutorial == 0) {
    if (g_LeaveWorld == 1) {   // 0x00799777
    g_GameLoopExit = 0xcb;
    if (g_world != 0 && connection_connected((connection_t*)(g_world)) != 0) {   // 0x0055eca0
        if (g_pSelf != 0 && (int)g_pSelf->ActorInfo->DeathTimer == 0) {
            {
                g_0x00799784 = 0x1a;
                g_pCharInfo->ZoneEnterY = g_pSelf->Y;
                g_pCharInfo->ZoneEnterX = g_pSelf->X;
                g_pCharInfo->ZoneEnterZ = g_pSelf->Z;
                g_pCharInfo->ZoneEnterHeading = g_pSelf->Heading;
                SavePCForce(0);
                // message 0x4029, Packets.h's DeleteSpawn_Struct: its one field, spawn_id, is sent straight from our spawn's SpawnId; a
                // DeleteSpawn_Struct local makes this function 9 bytes longer (measured)
                send_message((int)&g_world, OP_DeleteSpawn, (int)&g_pSelf->SpawnId, sizeof(DeleteSpawn_Struct), 1);   // 0x0054e51a
            }
        } else if (g_pSelf == 0) {
            EQTRACE((int)(strings_SavingPCBeforeQuiting + 56));   // 0x00402314; 0x006132d0
        } else {
            EQTRACE((int)(strings_SavingPCBeforeQuiting + 32), (int)g_pSelf->ActorInfo->DeathTimer);   // 0x00402314; 0x006132b8
        }
    }
    wait_for_disconnect();   // 0x0054d109
    switch (g_0x007f95bc) {
    case 1:
        g_GameLoopExit = 0xca;
        g_LeaveWorld = 0;   // 0x00799777
        return;
    case 2:
        g_GameLoopExit = 0xca;
        g_0x007f95bc = 0;
        g_LeaveWorld = 0;   // 0x00799777
        return;
    }
    g_LeaveWorld = 0;   // 0x00799777
    return;
    }

    if (g_pSelf != 0 && (int)g_pSelf->ActorInfo->DeathTimer == 0) {
        EQTRACE((int)strings_SavingPCBeforeQuiting);   // 0x00402314; 0x00613298
        g_0x00799784 = 0x1a;
        SavePCForce(0);
        Sleep(0x7d0);   // 0x005e315c
    }
    Unknown38E48 = 1;
    GameState = 0xff;
    g_GameLoopExit = 0xca;
    AbortRequested = 1;
    if (g_world != 0) {
        connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
        g_world = 0;
        return;
    }
    return;
    }
    g_GameLoopExit = 0xca;
    g_LeaveWorld = 0;   // 0x00799777
    return;
}
