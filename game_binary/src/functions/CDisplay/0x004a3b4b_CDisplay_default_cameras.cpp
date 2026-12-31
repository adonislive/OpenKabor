extern "C" int g_0x00799770; // best guess: languageId; C, decided for this address
#include "CDisplay.h"
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
#include "EQMisc.h"   // g_LocaleIndex
// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)
// 0x004a3b4b CDisplay_default_cameras
// MMOBUGS's list (EQClasses.cpp:3383), Mac (__ZN8CDisplay15default_camerasEv) and PPC (default_cameras__8CDisplayFv) name
// it; ours was DefaultCamera. It fills the six camera views (g_Cameras) with their defaults.
// 0x004a3b4b
void CDisplay::default_cameras() {
    g_Cameras[0].userTurns = 0;   // 0x007996a0
    g_Cameras[1].userTurns = 0;   // 0x007996bc
    g_Cameras[0].zoom = 0.0f;   // 0x00799688
    g_Cameras[0].heading = 0.0f;   // 0x0079968c
    g_Cameras[0].viewAngle = 110.0f;   // 0x0079969c, 0x42DC0000
    g_Cameras[0].height = 0.0f;   // 0x00799690
    g_Cameras[1].height = 25.0f;   // 0x007996ac, 0x41C80000
    g_Cameras[1].pitch = -100.0f;   // 0x007996b4, 0xC2C80000
    g_Cameras[0].autoHeading = 0.0f;   // 0x00799694
    g_Cameras[0].pitch = 0.0f;   // 0x00799698
    g_Cameras[1].zoom = 0.0f;   // 0x007996a4
    g_Cameras[1].heading = 0.0f;   // 0x007996a8
    g_Cameras[1].autoHeading = 0.0f;   // 0x007996b0
    float defaultFOV = 90.0f;   // 0x005e8514
    g_Cameras[1].viewAngle = defaultFOV;   // 0x007996b8
    if (g_LocaleIndex == 1) {
        g_Cameras[2].zoom = 8.43998f;   // 0x007996c0, 0x41070A28
        g_Cameras[2].heading = 0.0f;   // 0x007996c4
        g_Cameras[2].height = 3.05999f;   // 0x007996c8, 0x4043D6E0
        g_Cameras[2].autoHeading = 0.0f;   // 0x007996cc
        g_Cameras[2].pitch = -17.52f;   // 0x007996d0, 0xC18C28F6
    } else {
        g_Cameras[2].zoom = 0.0f;   // 0x007996c0
        g_Cameras[2].heading = 0.0f;   // 0x007996c4
        g_Cameras[2].height = 0.0f;   // 0x007996c8
        g_Cameras[2].autoHeading = 0.0f;   // 0x007996cc
        g_Cameras[2].pitch = 0.0f;   // 0x007996d0
    }
    g_Cameras[2].viewAngle = defaultFOV;   // 0x007996d4
    float val2 = (0.001f);
    g_Cameras[2].userTurns = 1;   // 0x007996d8
    g_Cameras[3].zoom = 30.0f;   // 0x007996dc, 0x41F00000
    g_Cameras[3].autoHeading = val2;   // 0x007996e8
    g_Cameras[3].pitch = val2;   // 0x007996ec
    g_Cameras[3].viewAngle = defaultFOV;   // 0x007996f0
    g_Cameras[3].heading = 192.0f;   // 0x007996e0, 0x43400000
    g_Cameras[3].height = 15.0f;   // 0x007996e4, 0x41700000
    g_Cameras[3].userTurns = 1;   // 0x007996f4
    g_Cameras[4].zoom = 82.0f;   // 0x007996f8, 0x42A40000
    g_Cameras[4].autoHeading = val2;   // 0x00799704
    g_Cameras[4].pitch = val2;   // 0x00799708
    g_Cameras[4].heading = 277.0f;   // 0x007996fc, 0x438A8000
    g_Cameras[4].height = 18.0f;   // 0x00799700, 0x41900000
    g_Cameras[4].viewAngle = defaultFOV;   // 0x0079970c
    g_Cameras[4].userTurns = 1;   // 0x00799710
}
