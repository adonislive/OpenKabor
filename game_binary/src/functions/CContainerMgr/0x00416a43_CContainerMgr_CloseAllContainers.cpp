// 0x00416a43 CContainerMgr::CloseAllContainers - try /Os to get PUSH/POP for 17
// Zeal's name at this address (game_ui.h:780, game_functions.h:74); Mac (__ZN13CContainerMgr18CloseAllContainersEv), PPC
// and MMOBUGS's list (EQClasses.h:1322) too. Ours was closeAllContainers, lower case.

#pragma optimize("s", on)

#include "CXWnd.h"
#include "CContainerWnd.h"

#include "CContainerMgr.h"

class EQ_Container;
bool CContainerMgr::CloseAllContainers() {   // 0x00416a43 (bool: MMOBUGS's list; Zeal has int; ours was char)
    bool rval = 0;
    int count = 17;
    CContainerWnd** p = &pPCContainers[0];
    do {
        CContainerWnd* item = *p;
        if (item != 0) {
            int cid = (int)item->pContainerInfo;
            if (cid != (int)WorldContainer || item->BorderOn != 0) {
                if (cid != 0) {
                    CloseEQContainer((EQ_Container*)cid); // 0x00416927
                    rval = 1;
                }
                (*p)->Show(0, 1); // 0x00572310
                delete *p;
                *p = 0;
            }
        }
        p++;
        count--;
    } while (count != 0);
    return rval;
}
