#include "CDisplay.h"
#include "CCompassWnd.h"
#include "CBuffWindow.h"
#include "CScreenPieceTemplate.h"
extern const double g_0x005e4800;   // 0x005e4800 .rdata 145.0 (const: the binary holds it in .rdata; defined in CCompassWnd_data.cpp)
extern const double g_0x005e4808;   // 0x005e4808 .rdata 0.3515625 (const; defined in CCompassWnd_data.cpp)
// 0x0041564d CCompassWnd_OnProcessFrame
// cx11: cx9 base (11B), hoist pt.x=adj+0xb4 before 2nd if (align with orig's pre-test computation)

#include <stdlib.h>  // abs (the real C runtime header)




struct CXPoint { int x; int y; };


#include "EQ_PC.h"
#include "EQPlayer.h"


#include "CSidlScreenWnd.h"


// 0x0041564d (the real virtual, so the vtable slot reaches it)
int CCompassWnd::OnProcessFrame()   // 0x0041564d
{
    int currentTime = g_pDisplay->GameTimeMs;
    int rotAmount;
    int adj;

    if (Activated != 0 && g_pCharInfo != 0) {
        if (SenseHeadingTime <= 0) {
            if (g_pCharInfo->Skills[SKILL_SENSE_HEADING] < 200) {
                rotAmount = (int)((double)(currentTime - LastTime) * RotationSpeed * 0.001);   // 0x005e4810
                if (abs(NeedleTarget - NeedleCurrent) < rotAmount) {  // 0x005c7180
                    NeedleCurrent = NeedleTarget;
                    PickNewTarget(); // 0x004157ca
                    SetSpeed();   // 0x0041584e
                } else {
                    NeedleCurrent += rotAmount;
                    if (NeedleCurrent > 0x100) {
                        NeedleCurrent -= 0x200;
                    } else if (NeedleCurrent < -0x100) {
                        NeedleCurrent += 0x200;
                    }
                    SetSpeed();   // 0x0041584e
                }
            } else {
                NeedleCurrent = 0;
            }
        }

        int currentHeadingI = (int)g_pSelf->Heading;
        currentHeadingI += NeedleCurrent;
        int rem = currentHeadingI % 0x200;
        adj = (int)((double)rem * g_0x005e4808 - g_0x005e4800) + 0x2f;
        if (adj > 0) {
            adj -= (int)((unsigned)(adj + 0xb3) / 0xb4u) * 0xb4;
        }

        CXPoint pt;
        pt.y = 0;
        if (CompassStrip1 != 0) {
            pt.x = adj;
            ((CBuffWindow*)&CompassStrip1->Rect)->MoveBuffWindowPosition(pt);   // the strip piece's Rect (the rect method's reason: include/CBuffWindow.h)
        }
        pt.x = adj + 0xb4;
        if (CompassStrip2 != 0) {
            ((CBuffWindow*)&CompassStrip2->Rect)->MoveBuffWindowPosition(pt);
        }
    }

    SenseHeadingTime += LastTime - currentTime;
    if (SenseHeadingTime == 0) SenseHeadingTime = 0;
    LastTime = currentTime;
    return CXWnd::OnProcessFrame();
}
