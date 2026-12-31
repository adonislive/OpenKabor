#include "CLootWnd.h"
#include "EQPlayer.h"

// 0x00426708 CLootWnd_OnProcessFrame
// thiscall, EBP frame, virtual call at vtable+0x88

#include "CDisplay.h"
#include "CXWnd.h"

// Base class with 35 virtuals so Deactivate is at vtable offset 0x88 (entry 34)


#pragma optimize("y", off)
int CLootWnd::OnProcessFrame()   // 0x00426708
{
    if (Activated != 0) {
        CDisplay* display = g_pDisplay;
        unsigned int* pf = &Timer;
        unsigned int timer = display->GameTimeMs;
        if (timer >= *pf) {
            *pf = timer + 500;
            EQPlayer* target = g_pCorpse;
            if (target != 0) {
                float threshold = target->ModelHeightOffset;
                threshold *= 1.5f;   // 0x005e4f50
                threshold += 20.0f;   // 0x005e3840
                float dist = g_pDisplay->PlayerDistance(target, g_pSelf, 0.0f); // 0x004b1f80
                if (dist > threshold) {
                    Deactivate();
                }
            }
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CLootWnd_cld::g_0x00573490())
}
#pragma optimize("", on)
