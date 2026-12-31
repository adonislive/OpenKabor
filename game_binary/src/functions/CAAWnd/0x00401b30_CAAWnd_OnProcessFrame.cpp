#include "CDisplay.h"
#include "CXWnd.h"
#include "CAAWnd.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
// 0x00401b30 CAAWnd_OnProcessFrame
// __thiscall, this=ESI, ECX zero cache (4 uses), EDI reused for g_pAltAdvManager then LEA &lastTimer

#pragma optimize("y", off)



int CAAWnd::OnProcessFrame()   // 0x00401b30
{
    CXWnd::OnProcessFrame();                              // 0x00573490 (was the stand-in ((CAAWnd_opf_v*)this)->g_0x00573490())

    int zero = 0;
    if (Activated != (char)zero) {
        int wsf = SelectedRow;
        if (wsf >= zero) {
            int aId = Abilities[SelectedTab][wsf][0];
            AltAdvManager* mgr = g_pAltAdvManager;
            if (mgr->Abilities[(short)aId]->ReuseTimer > (unsigned int)zero) {
                int p = (int)g_pCharInfo->SpawnInfo;
                p = (int)((EQPlayer*)p)->ActorInfo;
                if (((EQPMInfo*)p)->AltAdvAbilities[aId] > (unsigned char)zero) {
                    unsigned int* tslot = (unsigned int*)&UpdateTime;
                    if (g_pDisplay->GameTimeMs > *tslot + 0x7d0) {
                        UpdateTimer(); // 0x00401a14
                        *tslot = g_pDisplay->GameTimeMs;
                    }
                }
            }
        }
    }
    return 0;
}
