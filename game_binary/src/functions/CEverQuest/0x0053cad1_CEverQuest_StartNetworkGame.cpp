#include "EQ_Requestor2.h"
#include "EQ_3DView.h"
#include "EqSoundManager.h"
#include "CDisplay.h"
#include "CCharacterSelect.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x0079831c; // ZoneUnavailable
extern int g_0x00798538; // ZoneAddrRecvd
#include "EQMissile.h"
// 0x0053cad1 CEverQuest_StartNetworkGame (Mac, PPC, MMOBUGS EQClasses.h:1825; our earlier name initializeNetworkGame)
// member function, this=ESI, RET 0xc, __EH_prolog via new (throwing ctors), EBX=1, EDI=zero/Sleep

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
void __cdecl EmptyFunction(void);   // definer's C++ declaration; 0x0043777e
void fillEvilProcessNames(struct prohibExe* nameList);   // definer's C++ declaration; 0x0055890c
#include "EQMisc.h"   // EqGetTime 0x004f35e0
// connection_connected 0x0055eca0 (rdplib.h)
// connection_get_disconnect_info 0x0055ed80 (rdplib.h)
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
// connection_close 0x0055eac0 (rdplib.h)

#include "EQ_PC.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"


extern "C" unsigned char g_0x008092d8;        // is_new_ui
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);  // 0x005e315c IAT
#include "EQGfx_Dx8.h"   // t3dClearDisplayBuffers

#include "CEverQuest.h"

#include "EQ_CharSelS.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" char strings_InitWorldDone[];   // 0x00612e1c (the block; uses below at offsets into it)
extern "C" char string_Load2S3d[];   // 0x005fc554
extern "C" char g_0x00798324[];   // 0x00798324
void CEverQuest::StartNetworkGame(int a1, int a2, char* outName)   // 0x0053cad1; a1, a2 kept on purpose: unused here; ProcessGameLoop 0x00543cb9 passes its own two parameters through. Mac, PPC and MMOBUGS (EQClasses.h:1825) give HWND__*, HINSTANCE__*; kept int: struct HINSTANCE__ declared in CEverQuest.h renames MainThread's (0x005589d1) and EventThread's (0x00558d39) pinned $T scope tables (probe)
{
    char msgBuf[128];   // EBP-0x9c
    disconnect_info_t dcInfo;   // EBP-0x1c
    EQPlayer* mp;
    int idx;
    char* nm;
    short* kb;
    int avail;
    short avail2;

    fdebug(strings_InitWorldDone + 284);     // 0x00564b10; fdebug; 0x00612f38
    ProcessMBox();                     // this->ProcessMBox
        ::EmptyFunction();   // 0x0043777e; the free function (CEverQuest now has a member of this name, vtable slot 5)
    fillEvilProcessNames(0);                 // 0x0055890c; fillEvilProcessNames(0)

    EQ_PC* ci = g_pCharInfo;           // CharInfo -> EAX (early load)
    g_GameLoopExit = 0;               // aStartingProces
    g_LFG = 0;               // IsLFG
    if (g_pCharInfo != 0) {
        delete ci;
        g_pCharInfo = 0;
    }
    g_pCharInfo = new EQ_PC(0);

    mp = new EQPlayer(0, 0, 1, 1, (char*)((void*)"load")); // 0x00506802; 0x0060488c
    g_pModelPlayer = mp;                  // ModelPlayer_ptr_
    g_pSelf = mp;                  // Self
    mp->SetHeights();                 // SetHeights ; 0x0051f79b
    g_pSelf->SetSounds();       // SetSounds ; 0x0050c2c9

    if (g_bNewUI != 0 && DoesFileExist((const char*)((int)string_Load2S3d)) == 1)   // 0x005fc554
        g_pSelf->ZoneId = 0xb9;   // ZoneId
    else
        g_pSelf->ZoneId = 0xb8;

    g_pCharInfo->ZoneId = (int)g_pSelf->ZoneId; // ZoneId copy
    g_pControlledPlayer = g_pSelf;   // Controlled = Self
    g_pControlledMissile = 0;
    g_pDisplay->AnimatePlayers = 0;
    g_pSelf->Y = 0.0f;   // Y
    g_pSelf->X = 0.0f;   // X
    g_pSelf->Z = 7.0f;   // Z
    fdebug(strings_InitWorldDone + 268);     // 0x00564b10; fdebug; 0x00612f28

    g_pDisplay->StartWorldDisplay((int)g_pSelf->ZoneId, 0); // StartWorldDisplay ; 0x004a849e
    fdebug(strings_InitWorldDone + 256);     // 0x00564b10; fdebug; 0x00612f1c
    CreateInitialActors();                     // this->CreateInitialActors
    g_pDisplay->SetViewActor((int)g_pSelf->ActorInfo->ActorInstance);     // SetViewActor ; 0x004ac9f7
    SetupCharSelectCamera();                          // 0x0053c7cd
    g_ScreenMode = 5;                   // ScreenMode = 5
    g_pDisplay->ChangeVideoMode(1);   // ChangeVideoMode(1) ; 0x004acc0f

    if (g_p3DView == 0)
        g_p3DView = new EQ_3DView();   // O_3DView_ptr

    g_pDisplay->TurnCharacterNameSpritesOff();    // TurnCharacterNameSpritesOff ; 0x004b1471
    GameState = 1;
    g_pDisplay->SetupEQPlayers();    // SetupEQPlayers ; 0x004b4a20
    fdebug(strings_InitWorldDone + 232);     // 0x00564b10; fdebug; 0x00612f04

outer:
    {
        if (GameState != 1) {
            if (GameState != 3) {
    if (g_bNewUI == 0) {
        kb = &g_pCharSelS->SelectedCharacter;
        if (*kb == 20000) {
            *(int*)kb &= 0xffff0000;   // on purpose: SelectedCharacter = 0 -- c2 narrows the mask to the original's and word ptr [eax], 0, so ButtonGroup (+0x82) is not written; every short form (*kb = 0, *kb &= 0, *kb &= 0xffff0000, &= ~0xffff, the field by name) folds to xor edi, edi / mov word ptr [eax], di and adds 20 bytes (measured)
            idx = g_pCharSelS->SelectedCharacter;
            sprintf(outName, "NPC_%s", (int)(CharNames[idx]));  // 0x005c5f6c; 0x00612c14
            if (g_bNewUI == 0) {
                EQ_Overlay* o2 = g_pRequestor2;   // an overlay holder, reused for the character select screen below
                if (o2 != 0) { delete o2; g_pRequestor2 = 0; }
                o2 = g_pCharSelS;
                if (o2 != 0) { delete o2; g_pCharSelS = 0; }
            }
            mp = g_pModelPlayer;
            if (mp != 0) { mp->~EQPlayer(); ::operator delete(mp); }  // 0x005c63b3; 0x0050723d
            g_pModelPlayer = 0;
            g_pSelf = 0;
            g_pControlledPlayer = 0;
            camera_view = 0;   // 0x0063be68
            goto nullouts;
        }
        goto charCountOld;
    }
    {   // newui
        avail = g_pCharacterSelect->NumberOfCharacters(); // 0x0040f4ef
        if (avail > 0) { idx = g_pCharacterSelect->SelectIndex; goto haveName; }
    }
    if (g_bNewUI == 0) {               // cedb: guard REGION, fall-out -> defName
charCountOld:
        avail2 = g_pCharSelS->CountAvailableCharacters(); // 0x00448b0f
        if (avail2 > 0) {                  // guard: fall-out -> defName
            idx = g_pCharSelS->SelectedCharacter;
haveName:
            strcpy(outName, CharNames[idx]);  // 0x005c63c0
            goto afterCopy;
        }
    }
defName:
    strcpy(outName, g_0x00798324);  // 0x005c63c0; 0x00798324
afterCopy:
    if (g_bNewUI == 0) {
        EQ_Overlay* o = g_pRequestor2;   // an overlay holder, reused for the character select screen below
        if (o != 0) { delete o; g_pRequestor2 = 0; }
        o = g_pCharSelS;
        if (o != 0) { delete o; g_pCharSelS = 0; }

    }

    mp = g_pModelPlayer;
    if (mp != 0) { mp->~EQPlayer(); ::operator delete(mp); }  // 0x005c63b3; 0x0050723d
    g_pModelPlayer = 0;                  // ModelPlayer_ptr_
    g_pSelf = 0;                  // Self
    g_pControlledPlayer = 0;                  // Controlled
    camera_view = 0;                  // 0x0063be68; CameraView_F9
nullouts:
    g_ScreenMode = 1;                  // ScreenMode = 1
    g_pDisplay->ChangeVideoMode(1);   // ChangeVideoMode(1) ; 0x004acc0f
    g_pDisplay->AnimatePlayers = 1;
    g_pDisplay->StopWorldDisplay();    // StopWorldDisplay ; 0x004a91dc
    goto done;
    }
        }
        if (GameState == 1) {
            g_pEqSoundManager->SetMusicSelection(4, 1);   // SetMusicSelection ; 0x004d54c1
            fdebug(strings_InitWorldDone + 204);     // 0x00564b10; fdebug; 0x00612ee8
            t3dClearDisplayBuffers(g_pDisplay->RenderContext); // 0x007f98a8; t3dClearDisplayBuffers
            fdebug(strings_InitWorldDone + 176);     // 0x00564b10; fdebug; 0x00612ecc
            this->DoCharacterSelection();                     // this->DoCharacterSelection ; 0x0053b9cf
        }
    g_0x00798538 = 0;               // ZoneAddrRecvd (state3, fall through)
    g_0x0079831c = 0;               // ZoneUnavailable
    {
        int timeout = EqGetTime() + 0x2bf20;
    inner:
        if (GameState != 3) goto outer;
        ProcessMBox();                 // ProcessMBox
        {
            int conn;
            if (g_0x00798538) { GameState = 0xfd; goto outer; }
            if (g_0x0079831c) { GameState = 1; goto outer; }
            int world = g_world;
            if (world != 0) {
                conn = connection_connected((connection_t*)(world));   // 0x0055eca0
                world = g_world;
            } else {
                conn = 0;
            }
            if (conn) {
                Sleep(10);       // Sleep(10)
                if ((unsigned)EqGetTime() > (unsigned)timeout) goto timeoutLab;
                goto inner;
            }
            if (world != 0) {
                connection_get_disconnect_info((connection_t*)(world), &dcInfo, 0xc);   // 0x0055ed80
                sprintf(msgBuf, "reason = %d", dcInfo.disconnect_reason);  // 0x005c5f6c; sprintf "reason: %d"; 0x00612b18
            } else {
                strcpy(msgBuf, "g_world is NULL");  // 0x005c63c0; strcpy "g_world is NULL"; 0x00612b08
            }
        }
        fdebug("disconnected at %s:%u %s\n", "C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x54db, msgBuf);  // 0x00564b10; fdebug 4 args; 0x00612ac4; 0x00612ae0
        if (g_pCharInfo != 0)
            fdebug("Character is %s.\n", (int)g_pCharInfo->Name);   // 0x00564b10; 0x00609714
        Unknown38E48 = 1;
        DisplayScreen((char*)((int)"Discon.bmp"));   // DisplayScreen; 0x00612ab0
        Sleep(3000);            // Sleep(3000)
        GameState = 0xff;
        g_GameLoopExit = 0xca;           // aStartingProces
        AbortRequested = 1;   // GameState
        goto outer;
    }
    }
timeoutLab:
    DisplayScreen((char*)((int)"Respond.bmp")); // DisplayScreen; 0x00609644
    Sleep(2000);                 // Sleep(2000)
    EQTRACE((int)(strings_InitWorldDone + 140)); // 0x00402314; EQTRACE; 0x00612ea8
    fdebug(strings_InitWorldDone + 140);      // 0x00564b10; fdebug; 0x00612ea8
    Unknown38E48 = 1;
    GameState = 0xff;
    g_GameLoopExit = 0xca;
    AbortRequested = 1;   // GameState
    {
        int w = g_world;
        if (w != 0) {
            connection_close((connection_t*)w, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
            g_world = 0;
        }
    }
done:
    return;
}
