#include "EQPlayer.h"

// 0x00421112 CInspectWnd_OnProcessFrame

#include "CDisplay.h"
#include "CXWnd.h"
#include "CInspectWnd.h"   // the real class


int CInspectWnd::OnProcessFrame()   // 0x00421112
{
    if (Activated) {
        unsigned int* pCheck = &NextCheckTime;
        unsigned int timer = g_pDisplay->GameTimeMs;
        if (timer >= *pCheck) {
            *pCheck = timer + 0x3E8;
            EQPlayer* target = TargetEntity;
            if (target) {
                float dist = g_pDisplay->PlayerDistance(target, g_pSelf, 1.0f); // 0x004b1f80
                if (dist > 20.0f) {   // 0x005e3840
                    Deactivate();
                }
            }
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CInsp_CID::g_0x00573490())
}
