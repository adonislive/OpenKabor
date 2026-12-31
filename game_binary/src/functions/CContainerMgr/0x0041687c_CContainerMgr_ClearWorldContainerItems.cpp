#include "EQ_Container.h"
#include "EQPlayer.h"
#include "CDisplay.h"

// 0x0041687c CContainerMgr_ClearWorldContainerItems
// Mac (__ZN13CContainerMgr24ClearWorldContainerItemsEv, the same body at Mac 0xd77c0), PPC
// (ClearWorldContainerItems__13CContainerMgrFv, called where our msg_clear_world_con 0x004e3b43 calls this) and
// MMOBUGS's list (EQClasses.h:1324). Ours: _EQ_Container, label CContainerMgr_~EQ_Container (not a destructor). It
// deletes each item of the open world container and zeroes its slot. Callers: OpenWorldContainer 0x00416549,
// CloseEQContainer 0x00416927 and msg_clear_world_con 0x004e3b43.
#include "CContainerMgr.h"
void CContainerMgr::ClearWorldContainerItems()   // 0x0041687c
{
    EQ_Container* cont = WorldContainer;
    if (cont != 0) {
        int i = 0;
        if (cont->Capacity > (unsigned char)i) {
            do {
                ::operator delete(cont->items[i]);  // 0x005c63b3
                WorldContainer->items[i] = 0;
                cont = WorldContainer;
                i++;
            } while (i < (int)cont->Capacity);
        }
    }
}
