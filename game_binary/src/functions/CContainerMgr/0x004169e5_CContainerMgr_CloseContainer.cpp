class EQ_Container;

// 0x004169e5 CContainerMgr_CloseContainer
// Zeal's name at this address (game_ui.h:775-776, CloseContainer(container, bool close_window)); Mac
// (__ZN13CContainerMgr14CloseContainerEP12EQ_Containerb), PPC and MMOBUGS's list (EQClasses.h:1325) too. Ours was
// closeContainer, lower case.
// __thiscall(int container, char destroyWindow), RET 0x8
// Loop 17 times finding container with field_138 == container, then call CXWnd_Show, virtual call, AND ptr=0
// Finally call CloseEQContainer(container)

#include "CXWnd.h"
#include "CContainerWnd.h"

#include "CContainerMgr.h"

// Two forms are needed together for the original's code:
//   1) `for (i=0; i<N; i++)` produces `JL back; JMP exit` loop tail
//      while `do {...; i++;} while (i<N)` produces `JGE exit; JMP back` (3 byte diffs)
//   2) `cont->field == param` (mem on LHS) produces CMP m,r (39 form)
//      while `param == cont->field` produces CMP r,m (3b form) (1 byte diff)
//   Both combined yield exact match. Either alone fails.
void CContainerMgr::CloseContainer(EQ_Container* container, bool destroyWindow) {   // 0x004169e5 (EQ_Container*, bool: Zeal, Mac, PPC and MMOBUGS's list; ours was int, char)
    if (destroyWindow) {
        for (int i = 0; i < 17; i++) {
            CContainerWnd* cont = pPCContainers[i];
            if (cont != 0 && cont->pContainerInfo == container) {
                pPCContainers[i]->Show(0, 1); // 0x00572310
                delete pPCContainers[i];
                pPCContainers[i] = 0;
                break;
            }
        }
    }
    CloseEQContainer(container);   // 0x00416927
}
