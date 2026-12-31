extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EqSoundManager.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "CDisplay.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007989c0[];   // container of the data around 0x007989c0
extern "C" unsigned char g_0x00798584[];   // container of the data around 0x00798584
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
// 0x0053b9cf CEverQuest_DoCharacterSelection
// member function, this=ESI, /Os, SEH via __EH_prolog (new-with-ctor under /GX). EBX=1, EDI=0 0 cache.

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" char  g_0x0079856c;   // InChatMode
extern int g_0x0079831c;  // ZoneUnavailable
extern int g_0x00798ad4;  // g_shadowsEnabled
extern int g_0x0079867c;  // _g_movementStateFlags
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
class CEverQuest;
extern int g_0x0063d3bc;  // FontArial20
extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

class CConfirmationDialog;

extern "C" char g_0x005fb6b4[];   // 0x005fb348, 0x005fb6d8

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE(line, msg) varargs -- own pick-any copy
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
void __cdecl ResetKeys();   // definer's C++ declaration; 0x0055889b
int FlushMouse();                       // 0x0055b5b9
int FlushKey();                       // 0x0055afb3
int __cdecl ProcessInput();   // definer's C++ declaration; 0x0052437f
extern "C" void send_message(int*, int, const char*, int, int); // 0x0054e51a
// connection_connected 0x0055eca0 (rdplib.h)
// connection_get_disconnect_info 0x0055ed80 (rdplib.h)
#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "CEverQuest.h"
#include "EQ_TextO.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int);                      // 0x005e315c Sleep
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);                       // 0x005e3224 WritePrivateProfileStringA
#include "EQGfx_Dx8.h"   // t3dClearDisplayBuffers

#include "EQ_CharSelS.h"   // ctor g_0x0044835e
#include "EQ_Requestor2.h"// ctor g_0x00497293


#include "StringTable.h"



extern "C" short g_0x00798580;  // mouse client y/x (g_0x00798582 was extern "C")

struct S1_t { int v; };   // left on purpose (measured): AbsMouse.y / .x below are read as this one-int struct; plain int reads change the code



#include "EQ_DragItem.h"
#include "CConfirmationDialog.h"
#include "CXWndManager.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
void CEverQuest::DoCharacterSelection()   // 0x0053b9cf
{
    // one-web: pure literal
    // zero-web: pure literal
    short loopCounter;
    int  frameTimer;
    char textbuf[128];   // -0x124
    char msgbuf[64];     // -0xa4



    loopCounter = 0;
    EQTRACE(1, "Starting Character Selection\n");   // 0x00402314; 0x00612dfc
    g_EverQuestinfo.FirstZoneIn = 1;   // 0x007f6ffd
    ChatServerDisconnect();   // 0x00524e0e
    SetDefaultGameValues();
    ResetKeys();   // 0x0055889b
    FlushMouse();   // 0x0055b5b9
    FlushKey();   // 0x0055afb3

    if (g_bNewUI == 0) {
        // ---------- OLD UI ----------
        g_ZoneInfo.fogBaseStart[0] = 700.0f;   // 0x00798908
        g_ZoneInfo.fogBaseEnd[0] = 800.0f;   // 0x00798918
        g_ZoneInfo.FogColorRed[0] = 1; g_ZoneInfo.FogColorGreen[0] = 1; g_ZoneInfo.FogColorBlue[0] = 1;   // 0x007988FB, 0x00798903; 0x007988ff
        fdebug("Char select point a.\n");   // 0x00564b10; 0x00612de4
        if (g_pDisplay == 0) { fdebug("**** **** ERROR: Display object is NULL in DoCharacterSelection!!!\n"); EQTRACE((int)"**** **** ERROR: Display object is NULL in DoCharacterSelection!!!\n"); }   // 0x00402314; 0x00564b10; 0x00612da0
        g_pDisplay->SetSkyBackground(); // 0x004b19f3
        g_SkyValuesSet = 1;   // 0x007989c0
        fdebug("Char select point b.\n");   // 0x00564b10; 0x00612d88
        g_pDisplay->TurnCharacterNameSpritesOff(); // 0x004b1471
        g_pDisplay->TurnNPCNameSpritesOn(); // 0x004b14da
        fdebug("Char select point c.\n");   // 0x00564b10; 0x00612d70
        g_pDisplay->SetViewAngle(0x5a); // 0x004acaa6
        fdebug("Char select point d.\n");   // 0x00564b10; 0x00612d58
        g_pDisplay->ClearScreen(); // 0x004adf0c
        fdebug("Char select point e.\n");   // 0x00564b10; 0x00612d40
        if (g_pCharSelS == 0) g_pCharSelS = new EQ_CharSelS();
        fdebug("Char select point f.\n");   // 0x00564b10; 0x00612d28
        if (g_pRequestor2 == 0) g_pRequestor2 = new EQ_Requestor2();
        fdebug("Char select point g.\n");   // 0x00564b10; 0x00612d10
        g_pDisplay->CursorHasItem = 0;     // CDisplay IsCursorItem = 0
        g_pDragItem->Active = 1;
        if (g_0x0079831c == 0) g_pCharSelS->SelectCharacter(0x3ea, 1); // 0x0044965f
        fdebug("Char select point h.\n");   // 0x00564b10; 0x00612cf8
        EQTRACE(1, "Entering Character Selection Loop\n");   // 0x00402314; 0x00612cd4
        g_pDisplay->SetLoadZoneWeather(); // 0x004abc45

        while (GameState == 1) {
            is_right_mouse_look_down = 0;   // 0x007985ea
            if (loopCounter < 1) fdebug("char 1\n");   // 0x00564b10; 0x00612ccc
            ProcessInput();   // 0x0052437f
            g_pEqSoundManager->GiveTime(); // 0x004d54e4
            if (loopCounter < 1) fdebug("char 2\n");   // 0x00564b10; 0x00612cc4
            ProcessMBox();
            if (loopCounter < 1) fdebug("char 3\n");   // 0x00564b10; 0x00612cbc
            int conn = g_world ? connection_connected((connection_t*)(g_world)) : 0;   // 0x0055eca0
            if (conn == 0) {
                fdebug("char 3a\n");   // 0x00564b10; 0x00612c1c
                if (g_world) {
                    disconnect_info_t discinfo;          connection_get_disconnect_info((connection_t*)(g_world), &discinfo, 0xc);   // 0x0055ed80
                    sprintf(msgbuf, "reason = %d", discinfo.disconnect_reason);  // 0x005c5f6c; 0x00612b18
                } else {
                    strcpy(msgbuf, "g_world is NULL");  // 0x005c63c0; 0x00612b08
                }
                fdebug("disconnected at %s:%u (char. select) %s\n", "C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x526c, msgbuf);   // 0x00564b10; 0x00612b58; 0x00612ae0
                if (g_pCharInfo != 0) { fdebug("Character is %s.\n", (int)g_pCharInfo->Name); Unknown38E48 = 1; }  // 0x00564b10; 0x00609714
                else                   { Unknown38E48 = 1; }
                DisplayScreen("Discon.bmp");  // 0x00612ab0
                Sleep(0xbb8); // 0x005e315c
                AbortRequested = 1;
                GameState = 0xff;
                g_GameLoopExit = 0xca;
                goto end;
            }
            if (g_0x00798ad4 != 0 && g_pCharSelS != 0) {
                if (g_MouseDeltaX == 0 && g_MouseDeltaY == 0) {   // 0x00798588; 0x00798586
                    int t = EqGetTime();
                    if ((unsigned)(t - g_0x0079867c) > 0x1f4) {
                        g_0x0079867c = EqGetTime();
                        short m = g_pCharSelS->IdleCount;
                        if (m < 3) g_pCharSelS->IdleCount = m + 1;
                    }
                } else {
                    g_pCharSelS->IdleCount = 0;
                }
            }
            if (loopCounter < 1) fdebug("char 4\n");   // 0x00564b10; 0x00612cb4
            g_pDragItem->CalcRedraw2(); // 0x0044bd1e
            if (loopCounter < 1) fdebug("char 5\n");   // 0x00564b10; 0x00612cac
            g_pCharSelS->draw(); // 0x004490ef
            if (loopCounter < 1) fdebug("char 6\n");   // 0x00564b10; 0x00612ca4
            g_pRequestor2->draw(); // 0x00497400
            if (loopCounter < 1) fdebug("char 7\n");   // 0x00564b10; 0x00612c9c
            g_Cameras[camera_view].heading = g_pDisplay->FixHeading(g_Cameras[camera_view].heading + 3.0f); // 0x0079968C + camera_view*0x1C; 0x0063be68; 0x004a2eed
            if (loopCounter < 1) fdebug("char 8 %x\n", g_pDragItem);   // 0x00564b10; 0x00612c90
            g_pDragItem->draw2(); // 0x0044bda4
            if (loopCounter < 1) fdebug("char 9\n");   // 0x00564b10; 0x00612c88
            g_pCharSelS->AutoHelp(); // 0x00448b44
            if (loopCounter < 1) fdebug("char 10\n");   // 0x00564b10; 0x00612c7c
            short cc = g_pCharSelS->SelectedCharacter;
            if (cc != -1 && cc != 0x4e20) {
                short cb = g_pEverQuest->CharClasses[cc];
                strcpy(textbuf, g_pEverQuest->GetClassDesc(cb));  // 0x005c63c0; 0x0052d5f1
                int len = strlen(textbuf);  // 0x005c69d0
                g_pTextO->WriteTextHD(textbuf, 0x1e4 - (short)((unsigned)(len*9)>>1), 0x168, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
                unsigned char cb2 = g_pEverQuest->CharLevels[g_pCharSelS->SelectedCharacter];
                sprintf(textbuf, "Level %d", cb2);  // 0x005c5f6c; 0x00612c70
                len = strlen(textbuf);  // 0x005c69d0
                g_pTextO->WriteTextHD(textbuf, 0x1e9 - (short)((unsigned)(len*9)>>1), 0x17c, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            }
            if (loopCounter < 1) fdebug("char 11\n");   // 0x00564b10; 0x00612c64
            g_pDisplay->Render_MinWorld(); // 0x004abe54
            if (loopCounter < 1) fdebug("char 12\n");   // 0x00564b10; 0x00612c58
            g_pDisplay->DDrawUpdateDisplay(); // 0x004ac9ed
            if (loopCounter < 1) fdebug("char 13\n");   // 0x00564b10; 0x00612c4c
            if (g_pCharSelS->EnterWorldRequested != 0 && g_pCharSelS->PressedButton == -1 && g_pCharSelS->SelectedCharacter != -1) {
                fdebug("char 13a\n");   // 0x00564b10; 0x00612c40
                g_pCharSelS->EnterWorldRequested = 0;
                if (g_pCharSelS->SelectedCharacter == 0x4e20) {
                    char nbuf[64];
                    sprintf(nbuf, "NPC_%s", CharNames[0]);  // 0x005c5f6c; 0x00612c14
                    send_message(&g_world, OP_EnterWorld, nbuf, strlen(nbuf) + 1, 1);  // 0x0054e51a; 0x005c69d0; message 0x8001: the text "NPC_<first character's name>" (g_0x00612c14), strlen + 1 bytes; no record (a text message)
                    GameState = 3;
                    goto end;
                }
                if (g_pCharSelS->CountAvailableCharacters() > 0) { // 0x00448b0f
                    fdebug("char 13b\n");   // 0x00564b10; 0x00612c08
                    char numbuf[8];
                    sprintf(numbuf, "%d", g_pCharSelS->SelectedCharacter);  // 0x005c5f6c; 0x005fb348
                    WritePrivateProfileStringA(g_0x005fb6b4, "LastCharSel", numbuf, ".\\eqclient.ini");  // 0x005e3224; 0x005fc568; 0x005fb6d8
                    send_message(&g_world, OP_EnterWorld,   // 0x0054e51a
                        CharNames[g_pCharSelS->SelectedCharacter],
                        strlen(CharNames[g_pCharSelS->SelectedCharacter]) + 1, 1);  // 0x005c69d0
                    GameState = 3;
                    goto end;
                }
            }
            if (g_pCharSelS->EnterWorldRequested != 0) g_pCharSelS->EnterWorldRequested = 0;
            if (g_pCharSelS->QuitRequested != 0) {
                fdebug("Quitting normally.\n");   // 0x00564b10; 0x00612bf4
                AbortRequested = 1;
                GameState = 0xff;
                g_pCharSelS->QuitRequested = 0;
                send_message(&g_world, OP_WorldLogout, (const char*)0, 0, 1);   // 0x0054e51a
                goto end;
            }
            if (g_pCharSelS->DeleteRequested != 0 && g_pCharSelS->SelectedCharacter >= 0 && g_pCharSelS->PressedButton == -1) {
                g_pCharSelS->DeleteRequested = 0;
                DoCharacterDeletion();   // 0x0053b21b
                g_pCharSelS->SelectCharacter(0x3ea, 1); // 0x0044965f
            }
            if (loopCounter < 1) fdebug("char 14\n");   // 0x00564b10; 0x00612c34
            if (g_pCharSelS->CreateRequested != 0 && g_pCharSelS->CountAvailableCharacters() < 10 && g_pCharSelS->PressedButton == -1) { // 0x00448b0f
                g_pCharSelS->CreateRequested = 0;
                g_pCharSelS->Deactivate();
                g_ScreenMode = 6;
                g_pDisplay->ChangeVideoMode(1); // 0x004acc0f
                DoCharacterCreation();
                g_pDisplay->SetCCreateCamera(0); // 0x0049fa4e
                g_pCharSelS->SelectCharacter(0x3ea, 1); // 0x0044965f
                Unknown38E44 = 0;
                if (GameState == 2) GameState = 1;
                g_ScreenMode = 5;
                g_pDisplay->ChangeVideoMode(1); // 0x004acc0f
                g_pCharSelS->Activate();
            }
            if (loopCounter < 1) fdebug("char 15\n");   // 0x00564b10; 0x00612c28
            Sleep(0xa); // 0x005e315c
            loopCounter++;
        }
    } else {
        // ---------- NEW UI ----------
        frameTimer = 0;
        g_pDisplay->InitCharSelectUI(); // 0x004a5f85
        g_pDisplay->TurnCharacterNameSpritesOn(); // 0x004b143b
        g_pDisplay->TurnNPCNameSpritesOff(); // 0x004b14a4
        g_0x0079856c = 1;
        g_pDisplay->SetActorYon(250.0f); // 0x004aca90
        g_pDisplay->SetYon(250.0f); // 0x004aca7f
        g_ZoneInfo.fogBaseStart[0] = 150.0f;   // 0x00798908
        g_ZoneInfo.fogBaseEnd[0] = 250.0f;   // 0x00798918
        g_ZoneInfo.FogColorRed[0] = 0xc8; g_ZoneInfo.FogColorGreen[0] = 0xc8; g_ZoneInfo.FogColorBlue[0] = 0xc8;   // 0x007988FB, 0x00798903; 0x007988ff
        g_pDisplay->SetSkyBackground(); // 0x004b19f3
        g_SkyValuesSet = 1;   // 0x007989c0
        g_pDisplay->SetCCreateCamera(0); // 0x0049fa4e
        g_ScreenMode = 2;
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        g_pDisplay->ClearScreen(); // 0x004adf0c
        g_pCharacterSelect->Activate(); // 0x0040f0d9
        if (g_0x0079831c != 0) {
            g_0x0079831c = 0;
            char* s = g_pStringTable->getString(STR_THAT_ZONE_IS_UNAVAILABLE, 0); // 0x007f9490; 0x00550efe
            g_pConfirmationDialog->Activate(0x1d, 0xfa0, s); // 0x0063d5d4; 0x00415a80
        }
        EQTRACE(1, "Entering Character Selection Loop\n");   // 0x00402314; 0x00612cd4
        while (GameState == 1) {
            ProcessInput();   // 0x0052437f
            ProcessMBox();
            g_pEqSoundManager->GiveTime(); // 0x004d54e4
            int conn = g_world ? connection_connected((connection_t*)(g_world)) : 0;   // 0x0055eca0
            if (conn == 0) {
                if (g_world) {
                    disconnect_info_t discinfo;          connection_get_disconnect_info((connection_t*)(g_world), &discinfo, 0xc);   // 0x0055ed80
                    sprintf(msgbuf, "reason = %d", discinfo.disconnect_reason);  // 0x005c5f6c; 0x00612b18
                } else {
                    strcpy(msgbuf, "g_world is NULL");  // 0x005c63c0; 0x00612b08
                }
                fdebug("disconnected at %s:%u (char. select) %s\n", "C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x533c, msgbuf);   // 0x00564b10; 0x00612b58; 0x00612ae0
                if (g_pCharInfo != 0) { fdebug("Character is %s.\n", (int)g_pCharInfo->Name); Unknown38E48 = 1; }  // 0x00564b10; 0x00609714
                else                   { Unknown38E48 = 1; }
                DisplayScreen("Discon.bmp");  // 0x00612ab0
                Sleep(0xbb8); // 0x005e315c
                AbortRequested = 1;
                GameState = 0xff;
                g_GameLoopExit = 0xca;
                goto end;
            }
            if (g_pCharacterSelect->Explore != 0) {
                ProcessControls();
            } else {
                is_right_mouse_look_down = 0;   // 0x007985ea
                unsigned t = g_pDisplay->GameTimeMs;
                if (t > (unsigned)frameTimer) {
                    char charFlag = g_pCharacterSelect->Rotate;
                    frameTimer = t + 0x32;
                    if (charFlag != 0)
                        g_Cameras[camera_view].heading = g_pDisplay->FixHeading(g_Cameras[camera_view].heading + 3.0f); // 0x0079968C + camera_view*0x1C; 0x0063be68; 0x004a2eed
                    else
                        g_Cameras[camera_view].heading = g_pSelf->Heading;   // 0x0079968C + camera_view*0x1C; 0x0063be68
                }
            }
            // window manager handling (new UI)
            if (g_pCXWndManager != 0) {   // 0x00809db4
                if (is_right_mouse_look_down == 0) {   // 0x007985ea
                    int my0 = mouse_client_y;   // 0x00798582
                    int mx = mouse_client_x;   // 0x00798580
                    S1_t sy = *(S1_t*)&g_pCXWndManager->AbsMouse.y;   // 0x00809db4
                    volatile int my = my0;
                    S1_t sx = *(S1_t*)&g_pCXWndManager->AbsMouse.x;   // 0x00809db4
                    goto L_mouse;
                L_mouse:
                    if (sx.v != mx || sy.v != my) {
                        (g_pCXWndManager->*(void (CXWndManager::*)(unsigned, unsigned))&CXWndManager::HandleMouseMove)(mx, my);   // 0x00809db4; 0x0059e9e0 (re-typed: the caller's unsigned x / y kept, result unused)
                    }
                }
                g_pCXWndManager->ProcessFrame(); // 0x00809db4; 0x005a07d0
                g_pCXWndManager->DrawWindows(); // 0x00809db4; 0x0059e000
                if (is_right_mouse_look_down == 0) g_pCXWndManager->DrawCursor(); // 0x007985ea; 0x00809db4; 0x0059e320
            }
            g_pDisplay->DDrawUpdateDisplay(); // 0x004ac9ed
            g_pDisplay->Render_MinWorld(); // 0x004abe54
            if (g_pCharacterSelect->EnterWorldRequested != 0 && g_pCharacterSelect->SelectIndex != -1) {
                g_pCharacterSelect->EnterWorldRequested = 0;
                if (g_pCharacterSelect->SelectIndex == 0x4e20) {
                    g_pEqSoundManager->SetMusicSelection(4, 0); // 0x004d54c1
                    char nbuf[64];
                    sprintf(nbuf, "NPC_%s", CharNames[0]);  // 0x005c5f6c; 0x00612c14
                    send_message(&g_world, OP_EnterWorld, nbuf, strlen(nbuf) + 1, 1);  // 0x0054e51a; 0x005c69d0; message 0x8001: the text "NPC_<first character's name>" (g_0x00612c14), strlen + 1 bytes; no record (a text message)
                    GameState = 3;
                    goto end;
                }
                if (g_pCharacterSelect->NumberOfCharacters() > 0) { // 0x0040f4ef
                    g_pEqSoundManager->SetMusicSelection(4, 0); // 0x004d54c1
                    char numbuf[8];
                    sprintf(numbuf, "%d", g_pCharacterSelect->SelectIndex);  // 0x005c5f6c; 0x005fb348
                    WritePrivateProfileStringA(g_0x005fb6b4, "LastCharSel", numbuf, ".\\eqclient.ini");  // 0x005e3224; 0x005fc568; 0x005fb6d8
                    send_message(&g_world, OP_EnterWorld,   // 0x0054e51a
                        CharNames[g_pCharacterSelect->SelectIndex],
                        strlen(CharNames[g_pCharacterSelect->SelectIndex]) + 1, 1);  // 0x005c69d0
                    GameState = 3;
                    goto end;
                }
            }
            if (g_pCharacterSelect->EnterWorldRequested != 0) g_pCharacterSelect->EnterWorldRequested = 0;
            if (g_pCharacterSelect->NewCharacterRequested != 0) {
                g_pCharacterSelect->NewCharacterRequested = 0;
                g_pCharacterSelect->Deactivate();
                DoNewCharacterCreation();
                if (GameState == 2) GameState = 1;
                g_pCharacterSelect->Activate(); // 0x0040f0d9
            }
            if (g_pCharacterSelect->BackButtonActive != 0) {
                fdebug("Quitting normally.\n");   // 0x00564b10; 0x00612bf4
                AbortRequested = 1;
                GameState = 0xff;
                g_pCharacterSelect->BackButtonActive = 0;
                send_message(&g_world, OP_WorldLogout, (const char*)0, 0, 1);   // 0x0054e51a
                goto end;
            }
            Sleep(0xa); // 0x005e315c
        }
        g_pCharacterSelect->Deactivate();
        t3dClearDisplayBuffers(0);   // 0x007f98a8
    }
    GameState = 0xfd;
end:;
}
