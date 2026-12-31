#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
// 0x004e3b43 msg_clear_world_con
// PPC's name (msg_clear_world_con__Fv): a free function with no parameters, whose body is this one. With the new UI it
// calls 0x0041687c on the container manager; else it walks g_pEQMain's WorldContainer (10 slots), deleting type 0 items
// and destroying type 2 (EQ_Note) ones. Mac writes the same code inside its HandleWorldMessage (ours 0x004e829f). Ours
// was CContainerMgr::ClearWorldContainerItems, a member that never used this; that name is 0x0041687c's.
// Caller: CEverQuest::HandleWorldMessage 0x004e829f (OP_ClearObject).

extern "C" unsigned char g_0x008092d8;
class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
#include "EQ_Main.h"



namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include "CContainerMgr.h"
#include "EQMisc.h"   // g_bNewUI
void msg_clear_world_con()   // 0x004e3b43
{
    if (g_bNewUI != 0) {
        g_pContainerMgr->ClearWorldContainerItems(); // 0x0063d6b8; 0x0041687c
        return;
    }
    if (g_pEQMain == 0) return;
    if (g_pEQMain->WorldContainer == 0) return;

    int i = 0;
    do {
        int container = (int)g_pEQMain->WorldContainer->items[i];
        if (container != 0) {
            char flag = ((EQ_Item*)container)->Type;
            if (flag == 0) {
                ::operator delete((void*)container);  // 0x005c63b3
                g_pEQMain->WorldContainer->items[i] = 0;
            } else if (flag == 2) {
                if (g_pEQMain->WorldContainer->items[i] != 0) {
                    ((UdpLibrary::UdpManager*)container)->ProcessIcmpErrors();   /* 0x0043777e */
                    ::operator delete((void*)container);  // 0x005c63b3
                }
                g_pEQMain->WorldContainer->items[i] = 0;
            }
        }
        i++;
    } while (i < 10);
}
