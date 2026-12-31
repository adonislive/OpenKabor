#include "EQPlayer.h"

// 0x0043a2d4 CTrainWnd_OnProcessFrame
// Mac (__ZN9CTrainWnd14OnProcessFrameEv) and PPC (OnProcessFrame__9CTrainWndFv) name it as our code does; the label
// was ours, ProcessGuildMasterProximityCheck (every 500 ms it leaves the guild master once he is more than 20 away).
// Fix: declaration order to swap EAX/ECX assignment

#include "CDisplay.h"
#include "CTrainWnd.h"   // the real class (includes CXWnd.h)

#include "CEverQuest.h"


int CTrainWnd::OnProcessFrame()   // 0x0043a2d4
{
    if (Activated != 0) {
        CDisplay* display = g_pDisplay;
        unsigned int* pf = &UpdateTime;
        unsigned int timer = display->GameTimeMs;
        if (timer >= *pf) {
            *pf = timer + 500;
            EQPlayer* gmSpawn = g_pGMSpawn;
            if (gmSpawn != 0) {
                float dist = g_pDisplay->PlayerDistance(gmSpawn, g_pSelf, 1.0f); // 0x004b1f80
                if (dist > 20.0f) {   // 0x005e3840
                    g_pEverQuest->LeaveGuildMaster(); // 0x00528b99
                }
            }
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CTrainWnd_pgm::g_0x00573490())
}
