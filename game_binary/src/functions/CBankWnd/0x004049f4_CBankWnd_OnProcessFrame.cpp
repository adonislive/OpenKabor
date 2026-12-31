#include "CQuantityWnd.h"
#include "CInventoryWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CDisplay.h"

// 0x004049f4 CBankWnd::OnProcessFrame (108 bytes)
#include "CEverQuest.h"
#include "CXWnd.h"
#include "CBankWnd.h"
// 0x004049f4 (the real virtual, so the vtable slot reaches it)
int CBankWnd::OnProcessFrame()   // 0x004049f4
{
    CBankWnd* const self = this;
    if (self->Activated) {
        unsigned int* pNext = &self->UpdateTime;
        unsigned int timer = g_pDisplay->GameTimeMs;
        if (timer >= *pNext) {
            *pNext = timer + 500;
            EQPlayer* banker = g_pBanker;
            if (banker) {
                float dist = g_pDisplay->PlayerDistance(banker, g_pSelf, 1.0f);
                if (dist > 20.0f) {   // 0x005e3840
                    g_pEverQuest->LeaveBankMode(1); // 0x00528c88
                }
            }
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490
}
