// CInvSlotMgr.h -- shared class header.
// No base (the ctor 0x00422a29 calls no base ctor); `new 0x714`; vtable 0x005e59e4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CINVSLOTMGR_H
#define CINVSLOTMGR_H

#include "CXStr.h"
#include "CXRect.h"

class CInvSlot;
class CInvSlotMgr {   // vtable 0x005e59e4
public:
    CInvSlotMgr();                                   // ctor 0x00422a29 (definer still on its stand-in)
    virtual ~CInvSlotMgr();                           // slot 0: deleting 0x00422ac2; dtor 0x00422ade
    void* CreateInvSlot(void*);                                               // 0x00422f42
    void* FindInvSlot(int);                                                   // 0x00423010
    void SelectSlot(void*);                                                   // 0x00423054
    void UpdateSlots();                                                       // 0x00423089
    void Process();                                                           // 0x0043777e: empty in this build (eqgame's one shared empty copy); DoPassageOfTime calls it each frame (Mac CInvSlotMgr::Process())
    int MoveItem(unsigned int fromSlot, int toSlot, int param3, int param4);  // 0x00422b1c

    CInvSlot* InvSlots[450];       // +0x004 Zeal; CreateInvSlot fills them, FindInvSlot / UpdateSlots walk them
    int NumInvSlots;               // +0x70C Zeal; the slots in use
    unsigned int LastUpdate;       // +0x710 UpdateSlots runs at most every 100 ms: the display timer when it last ran
};                                                                // 0x714 bytes

// The inventory slot manager: CDisplay::InitGameUI 0x004a60b5 news it here (MMOBUGS pinstCInvSlotMgr
// at the same address). An alias, so the link name stays g_0x0063d6b4.
#define g_pInvSlotMgr g_0x0063d6b4   // 0x0063d6b4

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CInvSlotMgr* g_0x0063d6b4;   // g_pInvSlotMgr

#endif // CINVSLOTMGR_H
