#include "EQ_Container.h"
#include "CContainerWnd.h"
#include "CContainerMgr.h"
CContainerWnd* CContainerMgr::GetFreeContainerWnd()   // 0x00416345 (CContainerWnd*: MMOBUGS's list; ours was void*)
{
    CContainerWnd** start = pPCContainers; CContainerWnd** s = start; int n = 0x11;
    do {
        if (*s) {
            EQ_Container* obj = (*s)->pContainerInfo;
            if (obj) { if (obj->IsOpen()) goto skip; }   // IsOpen 0x004cd7dd
            delete *s;
            *s = 0;
        }
skip:   s++; n--;
    } while (n != 0);
    int idx = 0;
    CContainerWnd** p = pPCContainers;
    for (; idx < 0x11; idx++, p++) {
        if (*p == 0) { CContainerWnd* w = new CContainerWnd(0); pPCContainers[idx] = w; return w; }   // 0x00416ae1 (the CContainerWnd ctor)
    }
    return 0;
}
