#include "CEverQuest.h"
#include "EQMisc.h"   // g_ZoneServer
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)
#include "CCharacterCreation.h"   // g_pCharacterCreation
#include "CFacePick.h"

#include "CDisplay.h"
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)

#include "CXWnd.h"


// 0x0041a3e6 CFacePick_Deactivate
void CFacePick::Deactivate()   // 0x0041a3e6
{
    Activated = 0;
    Mode = 0;
    if (g_pEverQuest->GameState == 2) {
        g_pDisplay->SetCCreateCamera(0); // 0x0049fa4e
        g_pCharacterCreation->Show(1, 1);   // 0x0063d63c
    } else if (g_ZoneServer == 0) {   // 0x00799776
        g_pDisplay->SwitchToDefaultCameraMode(); // 0x004aca74
        g_Cameras[3].zoom = 30.0f;   // 0x007996DC; 0x41F00000
        g_Cameras[3].heading = 192.0f;   // 0x007996E0; 0x43400000
        g_Cameras[3].autoHeading = 0.001f;   // 0x007996E8
        g_Cameras[3].pitch = 0.001f;   // 0x007996EC
        g_Cameras[3].height = 15.0f;   // 0x007996E4; 0x41700000
        g_Cameras[3].viewAngle = 90.0f;   // 0x007996F0; 0x42B40000
        g_Cameras[3].userTurns = 1;   // 0x007996F4
    }
    Show(0, 1);
}
