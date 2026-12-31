#include "CDisplay.h"
#include "CFacePick.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
// 0x0053ae99 CEverQuest::DoNewCharacterCreation

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" short g_0x00798580;
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)

// connection_connected 0x0055eca0 (rdplib.h)
// connection_get_disconnect_info 0x0055ed80 (rdplib.h)
int  __cdecl FlushMouse();   // 0x0055b5b9
int  __cdecl FlushKey();   // 0x0055afb3
int __cdecl ProcessInput();   // definer's C++ declaration; 0x0052437f
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long); // 0x005e315c Sleep
#include "CCharacterCreation.h"


#include "CEverQuest.h"

#pragma optimize("y", off)
#include "CXWndManager.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "EQMisc.h"   // g_GameLoopExit
void CEverQuest::DoNewCharacterCreation()   // 0x0053ae99
{
    CEverQuest* self = this;
    char errorMessage[128];
    disconnect_info_t disconnectInfo;   // label: one 12-byte buffer, as the original's: connection_get_disconnect_info fills it, and later its
                            // last word (+8, icmp_from's place) holds the mouse y, reached by that offset as the original does
    unsigned int nextCameraUpdateTime;
    int cv;
    float h;

    nextCameraUpdateTime = 0;
    g_pCharacterSelect->SelectCharacter(-1, 1); // 0x0040f56d
    g_pCharacterCreation->Activate();   // 0x0063d63c; 0x0040b240
    self->GameState = 2;
    FlushMouse();   // 0x0055b5b9
    FlushKey();   // 0x0055afb3

    while (self->GameState == 2) {
        is_right_mouse_look_down = 0;   // 0x007985ea
        ProcessInput();   // 0x0052437f
        self->ProcessMBox(); // 0x0052864f

        int connected;
        int world = g_world;
        if (world) {
            connected = connection_connected((connection_t*)(world));   // 0x0055eca0
            world = g_world;
        } else {
            connected = 0;
        }

        if (!connected) {
            if (world) {
                connection_get_disconnect_info((connection_t*)(world), &disconnectInfo, 0xc);   // 0x0055ed80
                sprintf(errorMessage, "reason = %d", disconnectInfo.disconnect_reason);  // 0x005c5f6c; 0x00612b18
            } else {
                strcpy(errorMessage, "g_world is NULL");  // 0x005c63c0; 0x00612b08
            }
            fdebug("disconnected at %s:%u (char. select) %s\n", (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x501b, errorMessage);   // 0x00564b10; 0x00612b58; 0x00612ae0
            EQ_PC* ci = g_pCharInfo;
            if (ci) {
                fdebug("Character is %s.\n", (int)ci->Name);   // 0x00564b10; 0x00609714
            }
            self->Unknown38E48 = 1;
            self->DisplayScreen("Discon.bmp"); // 0x00538ce6; 0x00612ab0
            Sleep(0xbb8); // 0x005e315c
            self->AbortRequested = 1;
            self->GameState = 0xff;
            g_GameLoopExit = 0xca;
            break;
        }

        unsigned int t = g_pDisplay->GameTimeMs;
        if (t > nextCameraUpdateTime) {
            nextCameraUpdateTime = t + 0x32;
            CFacePick* fp = g_pFacePick;
            do {
            if (!fp->Activated) {
                if (g_pCharacterCreation->Rotate) {   // 0x0063d63c
                    cv = camera_view;   // 0x0063be68
                    h = g_Cameras[cv].heading;   // 0x0079968C + cv*0x1C
                    h += 3.0f;   // 0x005e8594
                    h = (g_pDisplay)->FixHeading(h); // 0x004a2eed
                    cv = camera_view;   // 0x0063be68
                    g_Cameras[cv].heading = h;   // 0x0079968C + cv*0x1C
                    goto cam_join;
                }
                cv = camera_view;   // 0x0063be68
                break;
            } else {
                if (fp->Mode == 2) {
                    (g_pDisplay)->SetCCreateCamera(2); // 0x0049fa4e
                    if (g_pSelf->HasAttachedHair() == 1) { // 0x0052049a
                        cv = camera_view;   // 0x0063be68
                        h = g_Cameras[cv].heading;   // 0x0079968C + cv*0x1C
                        h += 1.5f;   // 0x005e4f50
                        h = (g_pDisplay)->FixHeading(h); // 0x004a2eed
                        cv = camera_view;   // 0x0063be68
                        g_Cameras[cv].heading = h;   // 0x0079968C + cv*0x1C
                    }
                    goto cam_join;
                }
                cv = camera_view;   // 0x0063be68
                goto cam_heading;
            }
            } while (0);
cam_heading:
            g_Cameras[cv].heading = g_pSelf->Heading;   // 0x0079968C + cv*0x1C
cam_join: ;
        }

        CXWndManager* wm = g_pCXWndManager;   // 0x00809db4
        if (wm) {
            if (!is_right_mouse_look_down) {   // 0x007985ea
                CXPoint cur = wm->AbsMouse;
                int* mySlot = (int*)((char*)&disconnectInfo + 8);   // the mouse y (see disconnectInfo)
                *(int*)((char*)&disconnectInfo + 8) = (int)mouse_client_y;   // 0x00798582
                int mx = (int)mouse_client_x;   // 0x00798580
                if (cur.x != mx || cur.y != *mySlot) {
                    (wm->*(void (CXWndManager::*)(int, int))&CXWndManager::HandleMouseMove)(mx, *(int*)((char*)&disconnectInfo + 8));   // 0x0059e9e0 (re-typed: the caller's two ints for the CXPoint, result unused)
                    wm = g_pCXWndManager;   // 0x00809db4
                }
            }
            wm->ProcessFrame(); // 0x005a07d0
            wm = g_pCXWndManager;   // 0x00809db4
            wm->DrawWindows(); // 0x0059e000
            if (!is_right_mouse_look_down) {   // 0x007985ea
                wm = g_pCXWndManager;   // 0x00809db4
                wm->DrawCursor(); // 0x0059e320
            }
        }

        (g_pDisplay)->DDrawUpdateDisplay(); // 0x004ac9ed
        (g_pDisplay)->Render_MinWorld(); // 0x004abe54

        CCharacterCreation* cc2 = g_pCharacterCreation;   // 0x0063d63c
        int f3c8 = cc2->ReturnToCharSelect;
        if (f3c8) {
            cc2->ReturnToCharSelect = 0;
            goto exit_loop;
        }
        Sleep(10); // 0x005e315c
    }

exit_loop:
    g_pCharacterCreation->Deactivate();
}
