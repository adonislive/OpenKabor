#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern int g_0x007996c0; // g_Cameras[2].zoom (CDisplay.h), by its own symbol on purpose: the guarded read below keeps it, and with the other zoom reads through g_Cameras the function is 13 bytes shorter (measured)
// 0x00546f3f CEverQuest::HandleMouseWheelZoom
// Ours; Mac and PPC have no function here. The old file name had no class.
// FP CSE-break via *(volatile float*) on ONE read. When a global float
// is compared then immediately reused (zoom<max; zoom=zoom+step), c2.dll CSEs both
// reads onto the FPU stack -> FCOM (no pop) on the compare + FADD st(1) cascade.
// The original spills/reloads: FCOMP (pop) keeps the persistent operand (max)
// resident and reloads zoom fresh. Casting ONLY the arithmetic read to
// *(volatile float*) defeats the CSE (volatile reads are never coalesced),
// forcing the reload -> compare's operand becomes dead -> FCOMP pop. Byte-neutral
// (same FLD encoding). This is the lever for "FCOM should be FCOMP" / register-form
// FP compare with a reused limit constant.

#include "EQMisc.h"   // camera_view


#include "CEverQuest.h"
#include "CDisplay.h"
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
void CEverQuest::HandleMouseWheelZoom(int mouseWheelDelta)   // 0x00546f3f
{
    int zero = 0;
    float zoomLimit;
    if (g_pCharSelS != (EQ_CharSelS*)zero) return;
    if (g_pCharCreateS != (EQ_CharCreateS*)zero) return;
    if (!g_pDisplay->is_3dON()) return; // 0x004a3ca8
    if (is_right_mouse_look_down != zero) return;   // 0x007985ea

    if (mouseWheelDelta > zero) {
        if (camera_view != 2) return;   // 0x0063be68
        if (*(float*)&g_0x007996c0 > 0.0f) {   // 0x005e6f4c
            *(float*)&g_0x007996c0 = *(float*)&g_0x007996c0 - 3.0f;   // 0x005e8594
            g_Cameras[2].autoHeading = g_Cameras[2].autoHeading - 2.0f;   // 0x007996CC; 0x005e84e0
            if (*(float*)&g_0x007996c0 < 0.0f) {   // 0x005e6f4c
                zoomLimit = 0.0f;
                *(float*)&g_0x007996c0 = zoomLimit;
            }
        } else {
            camera_view = 0;   // 0x0063be68
        }
    } else if (mouseWheelDelta < zero) {
        if (camera_view == 2) {   // 0x0063be68
            if (*(float*)&g_0x007996c0 < 100.0f) {   // 0x005e853c
                *(float*)&g_0x007996c0 = *(volatile float*)&g_0x007996c0 + 3.0f;   // 0x005e8594
                if (*(float*)&g_0x007996c0 > 100.0f) {   // 0x005e853c
                    *(float*)&g_0x007996c0 = 100.0f;   // 0x005e853c
                }
            }
        } else if (camera_view == 0) {   // 0x0063be68
            *(float*)&g_0x007996c0 = 0.0f;
            camera_view = 2;   // 0x0063be68
        }
    }
}
