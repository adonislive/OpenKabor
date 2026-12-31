#include "EQPlayer.h"

// 0x0053c7cd CEverQuest_SetupCharSelectCamera (Zeal's game_structures.h model, MMOBUGS EQClasses.h:1821, Mac, PPC; our
// earlier name SetupCharacterSelectCamera, in no source)
#include "EQMisc.h"   // camera_view

#include "CEverQuest.h"
#include "CDisplay.h"
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
void CEverQuest::SetupCharSelectCamera()   // 0x0053c7cd
{
    camera_view = 5;   // 0x0063be68
    g_Cameras[5].zoom = 6.0f;   // 0x00799714, 0x40C00000
    float heading = g_pSelf->CameraHeightOffset;
    heading *= 0.33f;   // 0x005e84e4
    g_Cameras[5].heading = 456.0f;   // 0x00799718, 0x43E40000
    g_Cameras[5].autoHeading = 0.001f;   // 0x00799720, 0x3A83126F
    g_Cameras[5].viewAngle = 90.0f;   // 0x00799728, 0x42B40000
    g_Cameras[5].height = -heading;   // 0x0079971c
    g_Cameras[5].pitch = 0.0f;   // 0x00799724
}
