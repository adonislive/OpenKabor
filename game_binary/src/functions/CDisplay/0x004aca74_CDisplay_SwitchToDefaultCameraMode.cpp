extern int g_0x0063b8ec; // best guess: bSelectedCamera
#include "CDisplay.h"
#include "EQMisc.h"   // camera_view
// 0x004aca74 CDisplay_SwitchToDefaultCameraMode
// 0x004aca74
void CDisplay::SwitchToDefaultCameraMode()
{
    camera_view = g_0x0063b8ec;   // 0x0063be68
}
