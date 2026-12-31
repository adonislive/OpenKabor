// CContextMenu.h -- shared class header.
// Base CListWnd (the ctor 0x00417785 calls the CListWnd ctor 0x00578a60); `new 0x180` (CChatManager 0x0041179c,
// CContextMenuManager 0x0041837e, CGroupWnd 0x0041f30d, CPlayerWnd 0x0042ef32); vtable 0x005e4a24. Member names: the
// folder labels; signatures: the definitions'. Not declared yet: the ctor / dtor (definers on stand-ins) and the
// override Deactivate 0x00417cdc (CXWnd virtual).
#ifndef CCONTEXTMENU_H
#define CCONTEXTMENU_H

#include "CListWnd.h"
#include "CXStr.h"

class CContextMenu : public CListWnd {   // vtable 0x005e4a24
public:
    CContextMenu(int p1, int p2, CXRect rect);                          // 0x00417785
    virtual ~CContextMenu();                                            // 0x00417905 (scalar deleting dtor 0x004178e9; vtable slot 1)
    int  AddMenuItem(CXStr str, unsigned int param2, char param3);     // 0x00417910
    int  AddSeparator();                                                // 0x00417a41
    void RemoveAllMenuItems();                                          // 0x00417a7f
    void EnableMenuItem(int index, int enable);                         // 0x00417a93
    void CheckMenuItem(int itemIndex, char checked, char radioMode);    // 0x00417ae8
    void Activate(int x, int y, int flipOffset, int zLayer);  // 0x00417bf1

    int SeparatorCount;  // +0x17C  our local name separatorCount; 1 reads, 4 writes: CContextMenu, AddMenuItem

    virtual void Deactivate();                                                // 0x00417cdc (override of CXWnd::Deactivate)
    virtual int OnKillFocus(CXWnd*);                                          // 0x005586f7 (override of CXWnd::OnKillFocus, vtable +0xa8; return 0 -- defined in that file as a fold)
};                                                                      // 0x180 bytes

#endif // CCONTEXTMENU_H
