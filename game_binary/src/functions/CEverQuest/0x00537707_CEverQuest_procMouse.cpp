#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
extern "C" unsigned char g_0x00798584[];   // container of the data around 0x00798584
extern const float g_0x005e8d98;   // 0x005e8d98 .rdata -8.0f (const; defined in CEverQuest_data.cpp)
extern const float g_0x005e8d9c;   // 0x005e8d9c .rdata -3.0f (const; defined in CEverQuest_data.cpp)
// 0x00537707 CEverQuest::procMouse

#include "EQMisc.h"   // camera_view
extern "C" {
    // each "extern" line below that names a data file is defined there
    extern char  g_0x007985e8;   // g_mouse_y_invert (CEverQuest_data.cpp)
#pragma bss_seg(".datz$0063be68")
extern "C" { int g_0x0063be68; }   // 0x0063be68 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007996c8")
extern "C" { float g_0x007996c8; }   // 0x007996c8 zero-fill: placed by its section name (g_Cameras[2].height, CDisplay.h; the code below reads it through g_Cameras)
#pragma bss_seg()
    __declspec(selectany) extern const float g_0x005e8d94 = (-128.0f);
#pragma bss_seg(".datz$007d01dc")
extern "C" { float g_0x007d01dc; }   // 0x007d01dc zero-fill: placed by its section name
#pragma bss_seg()
}


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CDisplay.h"
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
#include "EQPMInfo.h"
void CEverQuest::procMouse(int canMove)   // 0x00537707
{
    int zero = 0;
    if (g_MouseDeltaX != (short)zero) {   // 0x00798586
        float fHoriz = (float)(int)g_MouseDeltaX;   // 0x00798586
        int view = camera_view;   // 0x0063be68
        if (view > 2 && g_Cameras[view].userTurns != (char)zero) {   // 0x007996A0 + view*0x1C
            float fSens = (float)((int)g_mouse_sensitivity * 2);   // 0x0079858a
            if (fHoriz > fSens) {
                fHoriz = fSens;
            } else {
                float fSensN = (float)(-(int)g_mouse_sensitivity * 2);   // 0x0079858a
                if (fHoriz < fSensN) fHoriz = fSensN;
            }
            float* hp = &g_Cameras[view].heading;   // 0x0079968C + view*0x1C
            strafe_direction = (char)zero;   // 0x007985eb
            float nh = fHoriz + *hp;
            g_Cameras[view].heading = nh;   // 0x0079968C + view*0x1C
            float fixed = g_pDisplay->FixHeading(nh); // 0x004a2eed
            view = camera_view;   // 0x0063be68
            g_Cameras[view].heading = fixed;   // 0x0079968C + view*0x1C
            goto LAB_vert;
        }
        short race = (short)g_pControlledPlayer->Race;
        if (race == (short)RACE_BOAT) {
            if (fHoriz > 3.0f) {   // 0x005e8594
                fHoriz = 3.0f;   // 0x005e8594
            } else if (fHoriz < g_0x005e8d9c) {
                fHoriz = g_0x005e8d9c;
            }
        } else {
            if (view > 2 || canMove == zero) goto LAB_vert_skip_load;
            float fSens = (float)((int)g_mouse_sensitivity * 10);   // 0x0079858a
            if (fHoriz > fSens) {
                fHoriz = fSens;
            } else {
                float fSensN = (float)(-(int)g_mouse_sensitivity * 10);   // 0x0079858a
                if (fHoriz < fSensN) fHoriz = fSensN;
            }
            if (race == (short)RACE_HORSE) {
                if (fHoriz > 8.0f) {   // 0x005e794c
                    fHoriz = 8.0f;   // 0x005e794c
                } else if (fHoriz < g_0x005e8d98) {
                    fHoriz = g_0x005e8d98;
                }
            }
        }
        g_pControlledPlayer->MovementSpeedHeading = -fHoriz;
    }

LAB_vert:
    { int dummy_load_view = camera_view; (void)dummy_load_view; }   // 0x0063be68
LAB_vert_skip_load:
    if (g_MouseDeltaY == (short)zero) return;   // 0x00798588
    if ((short)g_pControlledPlayer->Race == (short)RACE_BOAT) return;
    if (g_mouse_y_invert != (char)zero) {   // 0x007985e8
        g_MouseDeltaY = (short)-g_MouseDeltaY;   // 0x00798588
    }
    float fV = (float)(int)g_MouseDeltaY;   // 0x00798588
    int view3 = camera_view;   // 0x0063be68
    if (view3 > 2 && (char)g_pControlledPlayer->ActorInfo->BodyEnvironment != 5) {
        if (view3 == zero) return;
        double h2 = (int)g_mouse_sensitivity * 0.5;   // 0x0079858a; 0x005e86c8
        float fX;
        if (fV > (float)h2) {
            fX = (float)h2;
        } else {
            if (fV < (float)-h2) fX = (float)-h2;
            else fX = fV;
        }
        float nv = fX + g_Cameras[view3].zoom;   // 0x00799688 + view3*0x1C
        g_Cameras[view3].zoom = nv;   // 0x00799688 + view3*0x1C
        if (nv < 3.0f) {   // 0x005e8594
            g_Cameras[view3].zoom = 3.0f;   // 0x00799688 + view3*0x1C, 0x40400000
        }
        return;
    }
    if (g_pControlledPlayer->ActorInfo->MovementSpeedModifier < (-1.0e+03f)) return;   // 0x005e8d1c
    if (view3 == zero) {
        float h4 = (float)((int)g_mouse_sensitivity << 2);   // 0x0079858a
        float fX;
        if (fV > h4) {
            fX = h4;
        } else {
            float h4n = (float)((int)g_mouse_sensitivity * -4);   // 0x0079858a
            if (fV < h4n) fX = h4n;
            else fX = fV;
        }
        if ((int)g_pSelf->ActorInfo != zero
            && (int)g_pSelf->ActorInfo->Mount != zero) {
            g_pSelf->Pitch -= fX;
            if (128.0f < g_pSelf->Pitch) {   // 0x005e8500
                g_pSelf->Pitch = 128.0f;   // 0x005e8500
            } else if (g_pSelf->Pitch < (-64.0f)) {   // 0x005e8ccc
                g_pSelf->Pitch = (-64.0f);   // 0x005e8ccc
            }
        } else {
            g_pControlledPlayer->Pitch -= fX;
            if (128.0f < g_pControlledPlayer->Pitch) {   // 0x005e8500
                g_pControlledPlayer->Pitch = 128.0f;   // 0x005e8500
            } else if (g_pControlledPlayer->Pitch < g_0x005e8d94) {
                g_pControlledPlayer->Pitch = g_0x005e8d94;
            }
        }
        return;
    }
    float h3 = (float)(int)g_mouse_sensitivity * 0.3f;   // 0x0079858a; 0x005e8d5c
    float fX;
    if (fV > h3) {
        fX = h3;
    } else {
        float h3n = -h3;
        if (fV < h3n) fX = h3n;
        else fX = fV;
    }
    if (view3 == 2) {
        float negprod = -(g_0x007d01dc * fX);
        g_Cameras[2].height = negprod + g_Cameras[2].height;   // 0x007996c8
        g_Cameras[2].pitch = 0.001f;   // 0x007996d0, 0x3A83126F
        return;
    }
    float np = g_Cameras[view3].pitch - fX;   // 0x00799698 + view3*0x1C
    g_Cameras[view3].pitch = np;   // 0x00799698 + view3*0x1C
    if (np > 128.0f) {   // 0x005e8500
        g_Cameras[view3].pitch = 128.0f;   // 0x00799698 + view3*0x1C, 0x43000000
        return;
    }
    if (np < g_0x005e8d94) {
        g_Cameras[view3].pitch = -128.0f;   // 0x00799698 + view3*0x1C, 0xC3000000
    }
}
#pragma optimize("y", on)
