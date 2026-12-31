#include <string.h>  // strcpy (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" char string_ChatWinW;  // key; 0x00601454
extern "C" char string_ChatWinH;  // key; 0x00601460
extern "C" char string_ChatWinX;  // key; 0x0060146c
extern "C" char string_ChatWinY;  // key; 0x00601478
extern int g_0x0063beb0; // oldScreenMode
extern "C" int g_0x00798738; // CampingInProgress (the C name 0x00530829 defines -- SH)
extern int g_0x007cf22c; // g_lockWindows
extern "C" int g_0x007d0254;  // g_actionInProgress
// 0x0049a2c6 EQ_TextIO_ProcessButton
// Mac (__ZN9EQ_TextIO13ProcessButtonEss) and PPC (ProcessButton__9EQ_TextIOFss) name it as our code does (vtable slot 0);
// the file and label had our old name, HandleTextIOCommand.

#include "EQ_Main.h"
extern "C" int g_0x007d0258;   // g_characterStatusEffect
extern "C" unsigned char g_0x00798598;  // g_defaultChatChannel

extern "C" char string_Windows1024;  // "Windows1024"; 0x0060140c
extern "C" char g_0x005fb6b4;  // "Defaults"

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

#include "EQ_TextIO.h"


#include "CDisplay.h"
#include "EQ_Overlay.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_TextIO::ProcessButton(short commandType, short commandAction)   // 0x0049a2c6
{
    char windowProfileName[16];
    char configValue[16];
    InitializeOverlayProperties_t* c;

    if (g_ScreenMode == 2) {
        c = &g_pEQMain->ChatWin;
        c->Changed = 0;
        if (c->Visible == 0)
            return;
    }

    if (InputActive != 0) {
        if (MouseDown != 0)
            return;
    } else {
        if (MouseDown != 0) {
            PressedButton = commandAction;
            if (commandType != 0) return;
            if (commandAction != 2) return;
            ThumbDragging = 1;
            return;
        }
    }

    if (g_ScreenMode == 2) {
        int width = g_mouse_screen_res_x;
        if (width == 0x320) strcpy(windowProfileName, "Windows800");  // 0x005c63c0; 0x00601418
        else if (width == 0x400) strcpy(windowProfileName, &string_Windows1024);  // 0x005c63c0; 0x0060140c
        else if (width == 0x500) strcpy(windowProfileName, "Windows1280");  // 0x005c63c0; 0x00601400
        else if (width == 0x640) strcpy(windowProfileName, "Windows1600");  // 0x005c63c0; 0x006013f4
        else strcpy(windowProfileName, "Windows640");  // 0x005c63c0; 0x00601578

        if (g_LockWindows != 0) {   // 0x007cf22c
            c = &g_pEQMain->ChatWin;
            c->Changed = 1;
            c->IsMoving = 0;
            c = &g_pEQMain->ChatWin;
            c->Changed = 1;
            c->IsResizing = 0;
            goto LAB_4e0;
        }

        if (commandAction == 3) {
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            if (c->IsMoving != 0) {
                c = &g_pEQMain->ChatWin;
                c->Changed = 1;
                c->IsMoving = 0;
                c = &g_pEQMain->ChatWin;
                c->Changed = 0;
                g_pEQMain->WritePrivateProfileWindowValue(windowProfileName, &string_ChatWinX, c->X); // 0x0046a5ac; 0x0060146c
                c = &g_pEQMain->ChatWin;
                c->Changed = 0;
                g_pEQMain->WritePrivateProfileWindowValue(windowProfileName, &string_ChatWinY, c->Y); // 0x0046a5ac; 0x00601478
                goto LAB_4e0;
            } else {
                c = &g_pEQMain->ChatWin;
                c->Changed = 1;
                c->IsMoving = 1;
            }
        }

        if (commandAction != 4) goto LAB_4e0;
        c = &g_pEQMain->ChatWin;
        c->Changed = 0;
        if (c->IsResizing != 0) {
            c = &g_pEQMain->ChatWin;
            c->Changed = 1;
            c->IsResizing = 0;
            UpdateBufferFromRawTextLines(); // 0x0049bca4
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            g_pEQMain->WritePrivateProfileWindowValue(windowProfileName, &string_ChatWinW, c->Width); // 0x0046a5ac; 0x00601454
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            g_pEQMain->WritePrivateProfileWindowValue(windowProfileName, &string_ChatWinH, c->Height); // 0x0046a5ac; 0x00601460
            goto LAB_4e0;
        } else {
            c = &g_pEQMain->ChatWin;
            c->Changed = 1;
            c->IsResizing = 1;
        }
    }

LAB_4e0:
    {
    EQ_Main* m = g_pEQMain;
    if (m != 0 && g_CampingInProgress == 0 && g_WaitingForNPC == 0 && g_WaitingForServerAck == 0   // 0x00798738
        && commandType == 1 && commandAction != 0 && commandAction != 1) {
        if (InputActive != 0) {
            if (g_0x0063beb0 == 2) {
                g_ScreenMode = 2;
                m->NeedsRedraw = 1;
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            }
            InputActive = 0;
        } else {
            if (g_ScreenMode == 2) {
                g_0x0063beb0 = 2;
                g_ScreenMode = 1;
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            }
            InputActive = 1;
        }
        Deactivate();
        Activate();
    }
    }

    if (InputActive != 0) {
        if (commandType == 0) {
            switch (commandAction) {
            case 0:
                if (g_DefaultLanguage < 0x1f) g_DefaultLanguage = g_DefaultLanguage + 1;   // 0x0079859a
                else g_DefaultLanguage = 0;   // 0x0079859a
                if (Languages[g_DefaultLanguage] == -1)   // 0x0079859a
                    g_DefaultLanguage = 0;   // 0x0079859a
                sprintf(configValue, "%d", g_DefaultLanguage);  // 0x005c5f6c; 0x005fb348
                WritePrivateProfileStringA(&g_0x005fb6b4, "DefaultLanguage", configValue, ".\\eqclient.ini");  // 0x005fc4cc; 0x005fb6d8
                break;
            case 1: g_DefaultChannel = 8; break;
            case 2: g_DefaultChannel = 2; break;
            case 3: g_DefaultChannel = 7; break;
            case 4: g_DefaultChannel = 5; break;
            case 5: g_DefaultChannel = 4; break;
            case 6: g_DefaultChannel = 0; break;
            }
            sprintf(configValue, "%d", g_DefaultChannel);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA(&g_0x005fb6b4, "DefaultChannel", configValue, ".\\eqclient.ini");   // 0x0060229c; 0x005fb6d8
        }
    } else {
        if (commandType == 0) {
            switch (commandAction) {
            case 0: scrollTextBufferUp(); break; // 0x0049b9a1
            case 1: ScrollTextBufferDown(); break; // 0x0049b929
            }
        } else if (commandType == 1) {
            switch (commandAction) {
            case 0: ResetChatBufferToTop(); break; // 0x0049b88e
            case 1: bottom(); break; // 0x0049b840
            }
        }
    }
}
