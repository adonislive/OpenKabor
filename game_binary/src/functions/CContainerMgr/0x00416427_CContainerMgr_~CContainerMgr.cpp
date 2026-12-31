// 0x00416427 CContainerMgr_~CContainerMgr - 83B



#include "EQ_Container.h"

#include "CContainerMgr.h"
#include "CContainerWnd.h"   // on the header class


class EQ_Container;
// 0x00416427
CContainerMgr::~CContainerMgr()   // the compiler stores the vtable (0x005e491c)
{
    CContainerWnd** p = &pPCContainers[0];
    int count = 17;
    do {
        CContainerWnd* item = *p;
        if (item != 0) {
            delete item;
            *p = 0;
        }
        p++;
        count--;
    } while (count != 0);

    if (WorldContainer != 0) {
        CloseEQContainer(WorldContainer); // 0x00416927
        EQ_Container* c = WorldContainer;
        if (c != 0) {
            c->~EQ_Container();   // ~EQ_Container 0x004cd789
            operator delete(c); // g_005c63b3
        }
        WorldContainer = 0;
    }
}
