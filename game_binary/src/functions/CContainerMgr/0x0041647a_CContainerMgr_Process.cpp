#include "CDisplay.h"
#include "EQPlayer.h"
extern int g_0x007f949c; // EQ_POINTER_GROUND_SPAWN_INFO
// 0x0041647a CContainerMgr::Process - v1
// Pattern from solved 0x004169e5 CloseContainer (do-while loop, ContWnd at 0x138)



#include "CContainerMgr.h"
#include "CContainerWnd.h"
#include "EQItemList.h"
void CContainerMgr::Process()   // 0x0041647a
{
    if (WorldContainer == 0) return;

    if (g_pDisplay->GameTimeMs > LastCheckTime + 500U) {
        int item = ((EQItemList*)g_pEQItemList)->get_item(WorldContainerItemId); // 0x007f949c; 0x004eeec7
        if (item != 0) {
            float dist = g_pDisplay->TrueDistance( // 0x004b1ed3
                g_pControlledPlayer->Y,
                g_pControlledPlayer->X,
                g_pControlledPlayer->Z,
                *(float*)(item + 0x98),
                *(float*)(item + 0x94),
                *(float*)(item + 0x90),
                1.0f);
            if (dist > 20.0f) {
                CloseContainer(WorldContainer, 1);   // 0x004169e5
            }
        }
        LastCheckTime = g_pDisplay->GameTimeMs;
    }

    CContainerWnd** slot = pPCContainers;
    int remaining = 0x11;
    do {
        CContainerWnd* containerWnd = *slot;
        if (containerWnd != 0 && containerWnd->pContainerInfo == WorldContainer) {
            containerWnd->CheckCloseable(); // 0x0041766e
        }
        slot++;
        remaining--;
    } while (remaining != 0);
}
