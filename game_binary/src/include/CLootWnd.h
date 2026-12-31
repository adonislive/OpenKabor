// CLootWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004261b9 calls the CSidlScreenWnd ctor); `new 0x2b4`; vtable 0x005e5cac.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CLOOTWND_H
#define CLOOTWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"
class EQ_Item;
class EQ_Note;
class EQ_Container;
class EQ_Equipment;

class CInvSlotWnd;
class CLabel;
class CXWnd;
class CLootWnd : public CSidlScreenWnd {   // vtable 0x005e5cac
public:
    CLootWnd(int* parent);
    void Init();                                                              // 0x004262f9 (MMOBUGS's list's name; ours: DoLoot_Reset)
    void Activate(char, unsigned int, unsigned int, unsigned int, unsigned int);              // 0x00426308 (Mac's, PPC's and MMOBUGS's list's name; ours: DoLoot_handleLootCorpse. Not a base virtual)
    void Deactivate(bool);                                                    // 0x00426559 (Mac's, PPC's, MMOBUGS's list's and Zeal's name; ours: DoorLoading; the overload of Deactivate() 0x0042651f, not virtual)
    void FinalizeLoot();                                                      // 0x00426576 (Mac's, PPC's and MMOBUGS's list's name; ours: fn_releaseloot, Zeal's)
    void AddEquipmentToLootArray(EQ_Equipment*);                             // 0x004267b8
    void AddNoteToLootArray(EQ_Note*);                                        // 0x004268e3 (Mac's, PPC's and MMOBUGS's list's name; ours: processLootNotes)
    void AddContainerToLootArray(EQ_Container*);                             // 0x00426a15 (Mac's, PPC's and MMOBUGS's list's name; ours: ProcessLootContainer)
    void RequestLootSlot(int, bool);                                          // 0x00426b02
    void SlotLooted(int);                                                     // 0x00426c53
    virtual void Deactivate();                                                // 0x0042651f (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00426788 (override of CSidlScreenWnd::WndNotification)
    virtual int PostDraw();                                                   // 0x00426625 (override of CXWnd::PostDraw, vtable slot 4)
    virtual int OnProcessFrame();                                             // 0x00426708 (override of CXWnd::OnProcessFrame, vtable slot 43)

    unsigned char Activated;          // +0x134  our local name m_active; Activate 0x00426308 sets it; the ctor 0x004261b9 and FinalizeLoot 0x00426576 clear it; OnProcessFrame 0x00426708, the loot-array adders 0x004267b8, 0x004268e3, 0x00426a15, CDisplay::NewUIProcessEscape 0x004a7a7c, CEverQuest::Sit 0x00530bd1 and CEverQuest::IsOkToTransact 0x0054825c read it
    unsigned char IsDone;             // +0x135  our local bDone
    char          Unknown136[0x2];    // +0x136  no access found
    int           ItemSlotIndex[30];  // +0x138  Zeal
    unsigned int  Timer;              // +0x1B0  Zeal; OnProcessFrame compares the unsigned frame timer with it
    unsigned char InventoryWasOpen;   // +0x1B4  Activate 0x00426308 stores CInventoryWnd +0x134 here, and opens the inventory if that was 0; FinalizeLoot 0x00426576 tests it, and closes the inventory window (CInventoryWnd::Deactivate 0x00421539) only when it was 0
    char          Unknown1B5[0x3];    // +0x1B5  no access found
    EQ_Item*      Item[30];           // +0x1B8  Zeal; the corpse's items (AddEquipmentToLootArray 0x004267b8, AddNoteToLootArray 0x004268e3 and AddContainerToLootArray 0x00426a15 store them; ItemSlotIndex[i] is each one's slot)
    CXWnd*        LootInvWnd;         // +0x230  GetChildItem("LootInvWnd")
    CInvSlotWnd*  LootSlot[30];       // +0x234  GetChildItem("LW_LootSlot%d"), xml InvSlot
    CLabel*       CorpseName;         // +0x2AC  GetChildItem("LW_CorpseName"), xml Label
    CXWnd*        DoneButton;         // +0x2B0  GetChildItem("DoneButton")

};                                                                // 0x2B4 bytes

#define g_pLootWnd             g_0x0063d65c   // 0x0063d65c  new CLootWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CLootWnd* g_0x0063d65c;   // g_pLootWnd

#endif // CLOOTWND_H
