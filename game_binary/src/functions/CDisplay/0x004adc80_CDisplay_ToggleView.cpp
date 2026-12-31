#include "EQ_PC.h"
extern int g_0x0063b8ec; // best guess: bSelectedCamera
// 0x004adc80 CDisplay_ToggleView
#include "CDisplay.h"
#include "EQMisc.h"   // camera_view
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)

#include "CEverQuest.h"

#include "EQ_Character.h"
// 0x004adc80
void CDisplay::ToggleView()
{
    EQ_PC* pChar = g_pCharInfo;
    short* pField = &pChar->Drunkness;
    short viewAngle;

    if (*pField >= 0x46) {
        camera_view = 0;   // 0x0063be68
        viewAngle = (short)g_Cameras[0].viewAngle;   // 0x0079969C
        viewAngle = viewAngle + *pField - 0x46;
        goto set_view;
    }

    if (camera_view == 3 || camera_view == 4) {   // 0x0063be68
        g_pEverQuest->saveOptions(); // 0x0053698a
        pChar = g_pCharInfo;
    }

    camera_view = camera_view + 1;   // 0x0063be68
    if (camera_view >= 5) {   // 0x0063be68
        camera_view = 0;   // 0x0063be68
        if (pChar != 0) {
            viewAngle = pChar->TotalSpellAffects('W', 1, 0); // 0x004c6b6d
            if (viewAngle > 0)
                goto set_view;
        }
    }
    {
        int idx = camera_view;   // 0x0063be68
        viewAngle = (short)g_Cameras[idx].viewAngle;   // 0x0079969C + idx*0x1C
    }

set_view:
    g_pDisplay->SetViewAngle(viewAngle); // 0x004acaa6
    g_0x0063b8ec = camera_view;   // 0x0063be68
}
