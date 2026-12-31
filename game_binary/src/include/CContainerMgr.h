// CContainerMgr.h -- shared class header.
// No ctor found in its folder.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCONTAINERMGR_H
#define CCONTAINERMGR_H

#include "CXStr.h"
#include "CXRect.h"

class EQ_Container;
class EQ_Item;
class CContainerWnd;
class CContainerMgr {   // vtable 0x005e491c (1 slot)
public:
    void CloseContainer(EQ_Container*, bool);                                // 0x004169e5 (Zeal's name and types at this address; Mac, PPC, MMOBUGS's list; ours was closeContainer (int, char))
    CContainerMgr();                                                          // 0x004163e3
    virtual ~CContainerMgr();                                                 // 0x00416427 (scalar deleting dtor 0x0041640b; vtable slot 0)
    CContainerWnd* GetFreeContainerWnd();                                     // 0x00416345 (CContainerWnd*: MMOBUGS's list; ours was void*)
    void Process();                                                           // 0x0041647a
    void OpenWorldContainer(EQ_Container*, int);                                        // 0x00416549
    void SetWorldContainerItem(EQ_Item*, int);                                // 0x0041682c (Mac's, PPC's and MMOBUGS's list's name and types; ours: SetContainerItem, int)
    EQ_Item* GetWorldContainerItem(int);                                      // 0x00416854 (Mac's, PPC's and MMOBUGS's list's name; EQ_Item*: MMOBUGS's list; ours: GetContainerItemByIndex, int)
    void ClearWorldContainerItems();                                          // 0x0041687c (Mac's, PPC's and MMOBUGS's list's name; ours: _EQ_Container)
    void OpenContainer(EQ_Container* container, int param2);                  // 0x004168bd (Zeal's name at this address; Mac, PPC, MMOBUGS's list; ours was openContainer)
    void CloseEQContainer(EQ_Container* container);                           // 0x00416927 (Mac, PPC, MMOBUGS's list; ours was closeEQContainer)
    bool CloseAllContainers();                                                // 0x00416a43 (Zeal's name at this address; Mac, PPC, MMOBUGS's list; ours was closeAllContainers; bool: MMOBUGS's list, ours was char)

    CContainerWnd* pPCContainers[0x11];   // +0x04 the bag windows (the ctor 0x004163e3 clears 17; GetFreeContainerWnd 0x00416345, Process 0x0041647a, CloseContainer 0x004169e5 walk them)
    EQ_Container* WorldContainer;         // +0x48 the open world container: OpenWorldContainer 0x00416549 stores its EQ_Container here, CloseEQContainer 0x00416927 frees it
    int WorldContainerItemId;             // +0x4C OpenWorldContainer's second argument; Process looks the ground item up by it
    unsigned int LastCheckTime;           // +0x50 Process: the display timer when it last measured the distance (every 500 ms); the ctor sets it
};

// The container manager: CDisplay::InitGameUI 0x004a60b5 news it here (Zeal ptr_ContainerMgr; MMOBUGS
// pinstCContainerMgr at the same address). An alias, so the link name stays g_0x0063d6b8.
#define g_pContainerMgr g_0x0063d6b8   // 0x0063d6b8; not declared here: declared here, msg_del_inventory (which holds its placement definition) changes code (measured)

#endif // CCONTAINERMGR_H
